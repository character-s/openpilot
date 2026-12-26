"""警-6: 黄色から赤に進んだ時だけ音量を黄色の 1.5 倍で止める (soundd.py / escalation_volume.py)。

止めてはいけない赤 (いきなりの赤、よそ見、selfdrived の固まり) が最大まで上がることを同じだけ見る。
soundd の実物を、cereal などを差し替えて読み込み、メインループと同じ順で回す。
"""
import enum
import importlib.util
import itertools
import sys
from pathlib import Path
from types import SimpleNamespace as NS
from unittest import mock

import numpy as np
import pytest

ROOT = Path(__file__).resolve().parents[3]
DT = 0.05

NAMES = ("none", "engage", "disengage", "refuse", "warningSoft", "warningImmediateSystem", "warningImmediateUser",
         "prompt", "promptRepeat", "promptDistracted", "preAlert")
Alert = enum.IntEnum("Alert", NAMES, start=0)


class Quiet:
  def should_play_sound(self, alert):
    return alert != Alert.none


def load(path, name):
  spec = importlib.util.spec_from_file_location(name, ROOT / path)
  module = importlib.util.module_from_spec(spec)
  spec.loader.exec_module(module)
  return module


ESC = load("openpilot/sunnypilot/selfdrive/ui/escalation_volume.py", "gs_escalation_volume")


def load_soundd():
  alerts = NS(AudibleAlert=Alert)
  stubs = {
    "openpilot.cereal": NS(log=NS(SelfdriveState=alerts), messaging=NS(),
                           custom=NS(SelfdriveStateSP=NS(AudibleAlert=NS(promptSingleLow=100, promptSingleHigh=101)))),
    "openpilot.common.basedir": NS(BASEDIR=str(ROOT)),
    "openpilot.common.filter_simple": NS(FirstOrderFilter=lambda *a, **k: NS(x=0.)),
    "openpilot.common.realtime": NS(Ratekeeper=None),
    "openpilot.common.utils": NS(retry=lambda **k: lambda f: f),
    "openpilot.common.swaglog": NS(cloudlog=None),
    "openpilot.system": NS(micd=NS(SAMPLE_RATE=48000, FFT_SAMPLES=4096)),
    "openpilot.common.hardware": NS(HARDWARE=NS(get_device_type=lambda: "mici")),
    "openpilot.sunnypilot.selfdrive.ui.quiet_mode": NS(QuietMode=Quiet),
    "openpilot.sunnypilot.selfdrive.ui.escalation_volume": ESC,
  }
  with mock.patch.dict(sys.modules, {"openpilot": NS(), **stubs}):
    return load("openpilot/selfdrive/ui/soundd.py", "gs_soundd")


M = load_soundd()


class SM(dict):
  """selfdrived が alive の間は毎周期 updated、固まったら updated が止まる"""
  def __init__(self):
    super().__init__(selfdriveState=NS(alertSound=NS(raw=Alert.none), enabled=True), selfdriveStateSP=NS(mads=NS(enabled=True)))
    self.updated = {"selfdriveState": True}
    self.recv_time = {"selfdriveState": 0.}


def play(steps, volume=0.15):
  """steps = [(警告 か None (selfdrived が固まる), 秒)]。各周期の (時刻, 警告, 音量) を返す"""
  with mock.patch.object(M.Soundd, "load_sounds"):
    s = M.Soundd()
  s.loaded_sounds = {a: np.ones(int(48000 * .54), np.float32) for a in Alert}
  s.current_volume = volume
  sm, now, out = SM(), 100., []
  with mock.patch.object(M.time, "monotonic", side_effect=lambda: now):
    for alert, seconds in steps:
      for _ in range(round(seconds / DT)):
        sm.updated["selfdriveState"] = alert is not None
        if alert is not None:
          sm["selfdriveState"].alertSound.raw = alert
          sm.recv_time["selfdriveState"] = now
        s.get_audible_alert(sm)
        ramp(s, now)
        s.get_sound_data(int(48000 * DT))
        out.append((now - 100., s.current_alert, s.current_volume))
        now += DT
  return out


def ramp(s, now):
  """soundd_thread の中の式をソースから取り出して、そのまま実行する (書き写すと本体とずれても気づけない)"""
  source = (ROOT / "openpilot/selfdrive/ui/soundd.py").read_text(encoding="utf-8")
  body = source.split("        # Ramp up immediate warning sounds over 4s\n")[1].split("        rk.keep_time()")[0]
  exec("\n".join(line[8:] for line in body.splitlines()), M.__dict__, {"self": s})


def loudest(out, alert):
  return max(v for _, a, v in out if a == alert)


@pytest.mark.parametrize("volume", [0.07, 0.12, 0.18, 0.5])
def test_soft_to_immediate_stops_at_gain(volume):
  out = play([(Alert.warningSoft, 2.5), (Alert.warningImmediateSystem, 6.)], volume)
  assert loudest(out, Alert.warningSoft) == volume
  assert loudest(out, Alert.warningImmediateSystem) == pytest.approx(volume * 1.5)


def test_red_is_still_louder_than_yellow_within_the_real_window():
  out = play([(Alert.warningSoft, 2.5), (Alert.warningImmediateSystem, 1.5)], 0.18)  # 1c5 seg25 と同じ長さ
  assert loudest(out, Alert.warningImmediateSystem) == pytest.approx(0.18 * 1.5)


def test_never_above_max():
  assert loudest(play([(Alert.warningSoft, 2.5), (Alert.warningImmediateSystem, 6.)], 0.9), Alert.warningImmediateSystem) == M.MAX_VOLUME


@pytest.mark.parametrize("first", [Alert.none, Alert.engage, Alert.prompt, Alert.promptDistracted])
def test_direct_red_goes_to_max(first):
  assert loudest(play([(first, 1.), (Alert.warningImmediateSystem, 5.)]), Alert.warningImmediateSystem) == M.MAX_VOLUME


@pytest.mark.parametrize("first", [Alert.none, Alert.promptDistracted, Alert.warningSoft])
def test_driver_monitoring_goes_to_max(first):
  assert loudest(play([(first, 2.), (Alert.warningImmediateUser, 5.)]), Alert.warningImmediateUser) == M.MAX_VOLUME


def test_ceiling_does_not_stick():
  out = play([(Alert.warningSoft, 2.5), (Alert.warningImmediateSystem, 1.5), (Alert.none, 3.), (Alert.warningImmediateSystem, 5.)])
  assert out[-1][2] == M.MAX_VOLUME
  out = play([(Alert.warningSoft, 2.5), (Alert.warningImmediateSystem, 1.5), (Alert.warningImmediateUser, 5.)])
  assert out[-1][2] == M.MAX_VOLUME


@pytest.mark.parametrize("before", [[(Alert.none, 1.)], [(Alert.warningSoft, 1.)], [(Alert.warningSoft, 2.5), (Alert.warningImmediateSystem, 1.)]])
def test_selfdrived_gone_goes_to_max(before):
  out = play(before + [(None, 12.)])
  assert max(v for _, _, v in out) == M.MAX_VOLUME


def test_never_quieter_than_yellow():
  out = play([(Alert.warningSoft, 2.5), (Alert.warningImmediateSystem, 4.)], 0.2)
  red = [v for _, a, v in out if a == Alert.warningImmediateSystem]
  assert min(red) >= 0.2 and all(b >= a for a, b in itertools.pairwise(red))
