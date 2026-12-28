"""bsm_wall_filter.py (塀に反応した死角を画面と警告文から外す) の単体テスト。CI は pytest と numpy だけで回る。"""
import ast
from pathlib import Path
from types import SimpleNamespace as NS

import pytest

from openpilot.sunnypilot.selfdrive.controls.lib.bsm_wall_filter import CAR_HALF_WIDTH, BsmWallFilter

ROOT = Path(__file__).resolve().parents[2]
WALL, LANE = 1.5, 5.0  # 車の横から道路の端までの余裕 m


class SM(dict):
  def __init__(self):
    super().__init__()
    self.alive = {'modelV2': True}
    self.logMonoTime = {'modelV2': 0}


def model(left=WALL, right=LANE, stds=(0.3, 0.3), probs=(0.05, 0.9, 0.9, 0.05)):
  return NS(roadEdges=[NS(y=[-(left + CAR_HALF_WIDTH)]), NS(y=[right + CAR_HALF_WIDTH])], roadEdgeStds=list(stds), laneLineProbs=list(probs))


def drive(f, sm, m, seconds, kph=40, left=True, right=True, calls=1):
  out = None
  for _ in range(round(seconds * 20)):
    sm['modelV2'] = m
    sm.logMonoTime['modelV2'] += 50_000_000
    for _ in range(calls):
      out = f.update(sm, NS(vEgo=kph / 3.6, leftBlindspot=left, rightBlindspot=right))
  return out


@pytest.fixture
def setup():
  return BsmWallFilter(), SM()


def test_wall_side_is_dropped_and_other_side_kept(setup):
  assert drive(*setup, model(), 1.0) == (False, True)
  assert drive(BsmWallFilter(), SM(), model(left=LANE, right=WALL), 1.0) == (True, False)


def test_no_detection_stays_no_detection(setup):
  assert drive(*setup, model(), 1.0, left=False, right=False) == (False, False)


@pytest.mark.parametrize('m', [
  model(left=LANE),                          # 隣に車線がある
  model(left=2.1),                           # 境目より少し広い
  model(stds=(0.8, 0.3)),                    # 端がはっきりしない
  model(probs=(0.6, 0.9, 0.9, 0.05)),        # 隣の車線の外側の線が見えている
])
def test_doubtful_scenes_keep_the_detection(setup, m):
  assert drive(*setup, m, 3.0) == (True, True)


def test_slow_speed_keeps_the_detection_for_bikes(setup):
  assert drive(*setup, model(), 3.0, kph=19) == (True, True)
  f, sm = setup
  assert drive(f, sm, model(), 1.0, kph=40) == (False, True)
  assert drive(f, sm, model(), 0.05, kph=19) == (True, True)  # 落ちたらすぐ戻す


def test_needs_half_a_second_and_recovers_quickly(setup):
  f, sm = setup
  assert drive(f, sm, model(), 0.4) == (True, True)
  assert drive(f, sm, model(), 0.3) == (False, True)
  assert drive(f, sm, model(left=LANE), 0.4) == (True, True)


def test_call_rate_does_not_change_the_timing(setup):
  # selfdrived は 100Hz、画面は 60Hz で呼ぶ。数えるのは modelV2 の 20Hz だけ
  assert drive(*setup, model(), 0.4, calls=5) == (True, True)


def test_dead_or_broken_model_keeps_the_detection(setup):
  f, sm = setup
  assert drive(f, sm, model(), 1.0) == (False, True)
  sm.alive['modelV2'] = False
  assert f.update(sm, NS(vEgo=11., leftBlindspot=True, rightBlindspot=True)) == (True, True)
  sm.alive['modelV2'] = True
  empty = NS(roadEdges=[], roadEdgeStds=[], laneLineProbs=[])
  assert drive(f, sm, empty, 1.0) == (True, True)


def test_long_gap_in_model_does_not_count_as_wall_time(setup):
  f, sm = setup
  sm.logMonoTime['modelV2'] = 10**12  # 起動直後の最初の 1 枚
  assert drive(f, sm, model(), 0.05) == (True, True)


def test_wired_into_display_and_alert_only():
  sd = (ROOT / 'selfdrive/selfdrived/selfdrived.py').read_text(encoding='utf-8')
  ui = (ROOT / 'selfdrive/ui/sunnypilot/onroad/blind_spot_indicators.py').read_text(encoding='utf-8')
  assert 'self.bsm_wall_filter.update(self.sm, CS)' in sd
  # 車線変更が道路の端で止まっていない時は、生の検知で「死角に車」を出す (modeld も生の検知で止めている)
  assert 'left_blindspot |= CS.leftBlindspot and not mdv2sp.leftLaneChangeEdgeBlock' in sd
  assert 'right_blindspot |= CS.rightBlindspot and not mdv2sp.rightLaneChangeEdgeBlock' in sd
  assert 'self._bsm_wall_filter.update(sm, CS)' in ui
  for name in ('selfdrive/controls/lib/desire_helper.py', 'sunnypilot/selfdrive/controls/lib/lane_turn_desire.py',
               'sunnypilot/selfdrive/controls/lib/auto_lane_change.py', 'sunnypilot/modeld_v2/modeld.py'):
    src = (ROOT / name).read_text(encoding='utf-8')
    ast.parse(src)
    assert 'bsm_wall_filter' not in src, f'{name}: 操舵の判定は生の検知のまま'
