"""PLN-19: 下り坂の強めの減速を平地より少し深くし、それでも足りない分だけ早く足す (opendbc/sunnypilot/car/toyota/downhill_brake.py)。

足してよい場面より「足してはいけない場面」を多く見る。値は 12-26 route 1c8 seg114 (4% の下り、要求 -2.0 に対し実際は -1.4 が 4 秒続き、
運転者が踏んだ場面) を基準にしている。
"""
import importlib.util
import math
import sys
from pathlib import Path
from types import SimpleNamespace as NS
from unittest import mock

import numpy as np  # 先に読む (load() の中で初めて読むと、sys.modules を戻すときに消えて 2 度目の import が落ちる)
import pytest

OPENDBC = Path(__file__).resolve().parents[3] / "opendbc_repo" / "opendbc"
G = 9.81
DT = 0.03


def load():
  with mock.patch.dict(sys.modules, {"opendbc": NS(), "opendbc.car": NS(ACCELERATION_DUE_TO_GRAVITY=G)}):
    spec = importlib.util.spec_from_file_location("gs_downhill_brake", OPENDBC / "sunnypilot/car/toyota/downhill_brake.py")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
  return module


M = load()


def run(seconds=3., grade=-0.04, request=-2.0, a_ego=-1.4, v=10., active=True, brake=None):
  """一定の場面を続けて、各周期の (目標, 足した値) を返す。grade / request / a_ego は時刻の関数でもよい"""
  brake = brake or M.DownhillBrake(DT)
  out = []
  for i in range(round(seconds / DT)):
    now = [x(i * DT) if callable(x) else x for x in (request, grade, a_ego)]
    target = brake.target(now[0], math.atan(now[1]), v)
    out.append((target, brake.update(target, now[2], active)))
  return np.array(out)


def gravity(grade):
  return G * math.sin(math.atan(-grade))


def test_adds_braking_when_short_on_a_downhill():
  added = run()[:, 1]
  assert added.min() < -0.3, '4% の下りで 0.6 足りないのに足していない'
  assert added[round(1.2 / DT)] < -0.2, '足すのが遅い (PID の積分任せと変わらない)'


@pytest.mark.parametrize('grade', [-0.02, -0.04, -0.08])
def test_margin_and_limit_follow_the_grade(grade):
  target, added = run(seconds=10., grade=grade, request=-3.0, a_ego=-1.0)[-1]
  assert target == pytest.approx(-3.0 - 0.5 * gravity(grade)), '下り坂の余裕が傾きに比例していない'
  assert added == pytest.approx(-gravity(grade)), '足す上限が傾きに比例していない'


@pytest.mark.parametrize('case', [
  {'grade': 0.0}, {'grade': 0.05},              # 平ら・上り
  {'request': -0.7, 'a_ego': 0.0},              # 浅い減速 (PLN-12 の床と制動灯の領分)
  {'request': 0.5, 'a_ego': 1.5},               # 加速
  {'v': 0.8},                                   # 止まる間際
])
def test_does_nothing(case):
  out = run(**case)
  assert (out[:, 0] == case.get('request', -2.0)).all() and (out[:, 1] == 0.0).all()


@pytest.mark.parametrize('a_ego', [-2.17, -2.2, -2.8])
def test_adds_nothing_when_the_target_is_met(a_ego):
  assert (run(a_ego=a_ego)[:, 1] == 0.0).all()


def test_ramping_request_is_not_a_shortfall():
  """減速を深めている途中の反応の遅れ (0.35 秒) を不足と数えない"""
  def request(t):
    return max(-1.3 - 1.0 * t, -2.5)
  out = run(request=request, a_ego=lambda t: request(max(t - 0.35, 0.)) - 0.5 * gravity(-0.04))
  assert (out[:, 1] == 0.0).all()


@pytest.mark.parametrize('after', [0.0, 0.04])
def test_lets_go_when_the_grade_ends(after):
  """途中で平ら・上りに変わったら、余裕も足した分も残さない"""
  out = run(seconds=6., grade=lambda t: -0.06 if t < 3. else after)
  assert out[round(2.9 / DT), 1] < -0.5
  assert (out[round(3.1 / DT):] == (-2.0, 0.0)).all()


def test_follows_a_steepening_grade():
  out = run(seconds=6., grade=lambda t: -0.03 if t < 3. else -0.08, a_ego=-1.2)
  assert out[round(2.9 / DT), 1] == pytest.approx(-gravity(-0.03)) and out[-1, 1] == pytest.approx(-gravity(-0.08))
  assert np.abs(np.diff(out[:, 1])).max() < 0.12, 'きつくなった瞬間に指令が跳ぶ'


def test_lets_go_when_the_request_eases():
  brake = M.DownhillBrake(DT)
  assert run(brake=brake)[-1, 1] < -0.3
  assert (run(seconds=DT, brake=brake, request=-0.8) == (-0.8, 0.0)).all(), '要求が浅くなったのに足した分が残っている'


def test_never_softens_and_never_jumps():
  brake = M.DownhillBrake(DT)
  out = np.concatenate([run(brake=brake), run(brake=brake, a_ego=-2.4)])
  assert out[:, 1].max() <= 0.0 and out[:, 0].max() <= -2.0, '要求より減速を弱めている'
  assert np.abs(np.diff(out[:, 1])).max() < 0.08, '1 周期で指令が跳ぶ (carcontroller の変化の上限は 0.12)'


@pytest.mark.parametrize('stop', [{'active': False}, {'request': math.nan}, {'a_ego': math.nan}])
def test_resets_and_survives_nan(stop):
  brake = M.DownhillBrake(DT)
  run(brake=brake)
  assert run(seconds=DT, brake=brake, **stop)[0, 1] == 0.0
  assert run(seconds=0.3, brake=brake)[-1, 1] == 0.0, '作動し直した直後に、遅れを不足と数えている'
  assert run(brake=brake)[:, 1].min() < -0.3, 'NaN の後に固着している'


def test_nan_pitch_leaves_the_request_alone():
  brake = M.DownhillBrake(DT)
  assert brake.target(-2.0, math.nan, 10.) == -2.0 and brake.update(-2.0, -1.0, True) == 0.0


def test_carcontroller_calls_it_for_gs_only_and_in_order():
  src = (OPENDBC / 'car/toyota/carcontroller.py').read_text(encoding='utf-8')
  assert 'gs_downhill = self.CP.carFingerprint == CAR.LEXUS_GS_F and not stopping' in src, 'GS 以外か停止中にも効いている'
  # 余裕は PID の前 (後ろだと PID が打ち消す)、不足は PID の後、浅い減速の床 PLN-12 と -3.5 の頭打ちの前
  order = ['self.prev_accel = pcm_accel_cmd', 'pcm_accel_cmd = self.downhill_brake.target(pcm_accel_cmd, self.pitch.x, CS.out.vEgo)',
           'downhill_target = pcm_accel_cmd', 'error_future = pcm_accel_cmd', 'pcm_accel_cmd = self.long_pid.update(',
           'pcm_accel_cmd += self.downhill_brake.update(downhill_target, a_ego_blended, gs_downhill)',
           'pcm_accel_cmd = GS_SHALLOW_DECEL_FLOOR', 'np.clip(pcm_accel_cmd, self.params.ACCEL_MIN']
  assert all(src.count(s) == 1 for s in order)
  assert [src.index(s) for s in order] == sorted(src.index(s) for s in order)
  assert 'self.downhill_brake.reset()' in src and 'DownhillBrake(DT_CTRL * 3)' in src
