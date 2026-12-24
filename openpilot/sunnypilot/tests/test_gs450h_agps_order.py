"""AssistNow の軌道データを、受信機が捨てない順番 (時刻が先) で渡しているか。

2026-12-24: 起動時は本体の時計がまだ有効でないので init() は時刻を渡さず、約 22 秒後に「軌道 → 時刻」の順で
渡していた。受信機は時刻を知らない間の軌道を捨てる (MGA-ACK type 0 / infoCode 1) ので、c4 の実物で 56 個が
全部捨てられていた。ログは「AssistNow messages sent」になるので、気づけない。

CI は pytest しか入れないので、pigeond.py を偽の依存の上で動かす。受信機のまねは実物の返事のとおり。
"""
import importlib.util
import sys
import types
from pathlib import Path
from unittest import mock

PIGEOND = Path(__file__).resolve().parents[2] / "system" / "ubloxd" / "pigeond.py"
TIME_UTC, POS_LLH = 0x10, 0x01
EPHEMERIS, ALMANAC = 0x01, 0x02


class FakeReceiver:
  """時刻をもらうまで軌道を捨てる受信機。概略軌道は時刻が無くても受け取る。"""
  def __init__(self):
    self.time_known, self.position_known = False, False
    self.accepted, self.rejected = [], []
    self.rx = b""

  def send(self, dat):
    assert dat[:3] == b"\xb5\x62\x13"
    msg_id, payload = dat[3], dat[6:-2]
    ok = True
    if msg_id == 0x40:
      self.time_known |= payload[0] == TIME_UTC
      self.position_known |= payload[0] == POS_LLH
    else:
      ok = self.time_known or payload[0] == ALMANAC
      (self.accepted if ok else self.rejected).append((msg_id, payload[0]))
    self.rx += b"\xb5\x62\x13\x60\x08\x00" + bytes([ok, 0, 0 if ok else 1, msg_id]) + payload[:4] + b"\x00\x00"

  def receive(self):
    dat, self.rx = self.rx, b""
    return dat


def load_pigeond():
  names = ("requests", "openpilot.cereal", "openpilot.common.api", "openpilot.common.time_helpers", "openpilot.common.params",
           "openpilot.common.serial", "openpilot.common.swaglog", "openpilot.common.hardware", "openpilot.common.gpio",
           "openpilot.common.hardware.comma", "openpilot.common.hardware.comma.pins")
  stubs = {n: mock.MagicMock(name=n) for n in names}
  with mock.patch.dict(sys.modules, stubs):
    spec = importlib.util.spec_from_file_location("pigeond_under_test", PIGEOND)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
  assert isinstance(module, types.ModuleType)
  return module


def run(system_time_valid_at_init):
  P = load_pigeond()
  receiver = type("Receiver", (FakeReceiver, P.TTYPigeon), {})()   # 返事の待ち方 (send_with_ack) は本物を使う
  valid = [system_time_valid_at_init]
  P.system_time_valid = lambda: valid[0]
  P.TTYPigeon = lambda: receiver
  P.set_power = P.init_baudrate = P.init_pigeon = mock.Mock()

  def assist_messages():
    return [P.add_ubx_checksum(b"\xb5\x62\x13" + bytes([gnss]) + b"\x08\x00" + bytes([kind, 0, sv, 0, 0, 0, 0, 0]))
            for gnss in (0x00, 0x06) for sv in (1, 2, 3) for kind in (EPHEMERIS, ALMANAC)]
  P.get_assistnow_messages = assist_messages

  # LastGPSPosition: 1 分前に東京で取れた位置
  gps = types.SimpleNamespace(unixTimestampMillis=(P.time.time() - 60) * 1000, latitude=35.68, longitude=139.77, altitude=40.)
  P.log.Event.from_bytes.return_value.__enter__.return_value = types.SimpleNamespace(gpsLocationExternal=gps)

  real_init = P.init
  def init(pigeon):
    with mock.patch.object(P.time, "sleep"):
      real_init(pigeon)
    valid[0] = True   # ネットにつながって時計が合う
  P.init = init
  P.signal = mock.Mock()
  P.run_receiving(duration=1)
  return receiver


def test_ephemerides_are_accepted_when_clock_was_invalid_at_boot():
  receiver = run(system_time_valid_at_init=False)
  assert receiver.rejected == []
  assert len([k for _, k in receiver.accepted if k == EPHEMERIS]) == 6
  assert len([k for _, k in receiver.accepted if k == ALMANAC]) == 6


def test_last_position_is_sent_when_clock_was_invalid_at_boot():
  assert run(system_time_valid_at_init=False).position_known


def test_ephemerides_are_accepted_when_clock_was_valid_at_boot():
  receiver = run(system_time_valid_at_init=True)
  assert receiver.rejected == []
  assert len(receiver.accepted) == 12
