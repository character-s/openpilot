"""PLN-20: 高速道路では、モデルの弱い加速で頭打ちにせず設定速度へ向けて加速する (highway_accel.py)。

「持ち上げてはいけない場面」を多く見る。値は 12-29 の route 1d5 (設定 115km/h・モデルの加速 0.0 前後で 85km/h のまま) と、
12-24 の 1c1 seg19 (対面通行の一般道を設定 115km/h のまま 85km/h) を基準にしている。
"""
import importlib.util
import sys
from pathlib import Path
from types import SimpleNamespace as NS
from unittest import mock

import numpy as np
import pytest

ROOT = Path(__file__).resolve().parents[2]
LIB = ROOT / "selfdrive" / "controls" / "lib"
PLANNER = LIB / "longitudinal_planner.py"
KPH = 1 / 3.6
DT = 0.05
TARGET = 0.95     # 90km/h・more aggressive の表の値のあたり


def _load(name, path, modules=None):
  with mock.patch.dict(sys.modules, modules or {}):
    spec = importlib.util.spec_from_file_location(name, path)
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
  return module


FILTER = _load("gs_filter_simple", ROOT / "common" / "filter_simple.py")
M = _load("gs_highway_accel", LIB / "highway_accel.py",
          {"openpilot": NS(), "openpilot.common": NS(), "openpilot.common.filter_simple": FILTER})


def model(v, accel=0.0, plan_end=None):
  """plan_end [km/h] = 約 4 秒先の計画速度 (その先も同じ傾き)"""
  end = v if plan_end is None else plan_end
  t = np.array([10 * (i / 32) ** 2 for i in range(33)])
  return NS(action=NS(desiredAcceleration=accel), velocity=NS(x=list((v + (end - v) * t / 3.9) * KPH)))


def run(h, seconds, v=90., a_e2e=0.14, stop=False, curve=0.0, target=TARGET, **kw):
  out = a_e2e
  for _ in range(round(seconds / DT)):
    out = h.update(v * KPH, model(v, **kw), a_e2e, stop, curve, target)
  return out


@pytest.fixture
def highway():
  h = M.HighwayAccel(DT)
  run(h, 30)
  assert h.on_highway
  return h


def test_highway_reaches_the_cruise_target(highway):
  assert run(highway, 5) == pytest.approx(TARGET, abs=0.02)


def test_needs_twenty_seconds_of_speed():
  h = M.HighwayAccel(DT)
  assert run(h, 19.5) == 0.14 and not h.on_highway
  run(h, 1.0)
  assert h.on_highway


def test_ordinary_road_is_untouched():
  """一般道: 85km/h まで出ても短ければ入らない。70km/h で流れているだけでは何分でも入らない。信号で止まれば数え直し。"""
  h = M.HighwayAccel(DT)
  for _ in range(5):
    assert run(h, 15, v=85.) == 0.14
    assert run(h, 5, v=55.) == 0.14
  assert run(h, 300, v=70.) == 0.14
  assert not h.on_highway


def test_leaves_below_sixty(highway):
  run(highway, 60, v=65.)
  assert highway.on_highway                     # 高速の流れが遅くなっただけでは出ない
  assert run(highway, DT, v=59.) == 0.14 and not highway.on_highway
  assert run(highway, 10, v=90.) == 0.14        # 60km/h を切ったら 20 秒の数え直し


@pytest.mark.parametrize("kw", [
  {"stop": True},                               # モデルの止まれ
  {"accel": -0.3},                              # 減速したい
  {"accel": -1.5},
  {"plan_end": 75.},                            # 4 秒先までに 15% 以上落ちる計画 (料金所・渋滞の最後尾)
  {"curve": -0.5},                              # 上流のカーブ減速
])
def test_model_slowdown_wins(highway, kw):
  run(highway, 5)
  a_e2e = min(kw.get("accel", 0.14), 0.14)
  assert run(highway, DT, a_e2e=a_e2e, **kw) == a_e2e     # 抜けるのは即 (1 フレーム)
  assert run(highway, 5, a_e2e=a_e2e, **kw) == a_e2e


def test_weights_have_no_step(highway):
  """モデルの加速・計画速度・カーブ減速・車速が少しずつ変わるあいだ、指令も少しずつしか変わらない (スイッチにしない)。"""
  for key, xs in (("accel", np.linspace(0.0, -0.35, 60)), ("plan_end", np.linspace(90., 70., 60)), ("curve", np.linspace(0.0, -0.5, 60))):
    run(highway, 5)
    ys = [run(highway, DT, **{key: x}) for x in xs]
    assert np.abs(np.diff(ys)).max() < 0.06, key
    assert ys[-1] == pytest.approx(0.14, abs=1e-6)
  run(highway, 5)
  ys = [run(highway, DT, v=v) for v in np.linspace(75., 60., 60)]
  assert np.abs(np.diff(ys)).max() < 0.06


def test_rises_slowly_after_a_slowdown(highway):
  run(highway, 5, accel=-0.5, a_e2e=-0.5)
  assert run(highway, 0.2) < 0.14 + 0.25 * (TARGET - 0.14)
  assert run(highway, 4) > 0.9


def test_never_lowers_the_candidate(highway):
  run(highway, 5)
  assert run(highway, 1, a_e2e=0.5, target=0.1) == 0.5       # 設定速度に届いた。抑えるのは min に残っている巡航候補
  assert run(highway, 1, a_e2e=0.14, target=-0.3) == 0.14


def test_reset_drops_the_weight_but_keeps_the_road(highway):
  """縦を切って手動で走っても高速道路のまま。入れ直した直後はゆっくり立ち上げる。"""
  run(highway, 5)
  highway.reset()
  assert highway.on_highway
  assert run(highway, DT) < 0.2


@pytest.mark.parametrize("bad", [np.nan, np.inf, -np.inf])
def test_non_finite_model_does_not_stick(highway, bad):
  run(highway, 5)
  with np.errstate(invalid="ignore"):
    assert run(highway, DT, plan_end=bad) == 0.14
  run(highway, DT, accel=bad)
  assert np.isfinite(highway.weight.x)
  assert run(highway, 6) == pytest.approx(TARGET, abs=0.02)   # 次のまともなフレームから元に戻る


def test_short_plan_is_ignored(highway):
  highway.weight.x = 1.0
  empty = NS(action=NS(desiredAcceleration=0.0), velocity=NS(x=[]))
  assert highway.update(90 * KPH, empty, 0.14, False, 0.0, TARGET) == 0.14


def test_planner_wiring():
  src = PLANNER.read_text(encoding="utf-8")
  call = "self.highway_accel.update(v_ego, sm['modelV2'], output_a_target_e2e, output_should_stop_e2e, curve_offset, highway_target)"
  assert src.count("output_a_target_e2e = " + call) == 1 and src.count("self.highway_accel.reset()") == 1
  # ブーストと頭打ちの手当て (PLN-1_8・10・17) が済んだ e2e 候補に掛け、min を取る前に置く
  order = [src.index("output_a_target_e2e = boosted_a_target_e2e\n"), src.index("highway_target = get_cruise_target(v_cruise, "),
           src.index(call), src.index("candidates = [(output_a_target_mpc")]
  assert order == sorted(order)
  # ジャーク制限の前の目標を渡す: self.a_cruise を渡すと、重みが途中のとき加速が進まない
  assert "highway_target = get_cruise_target(v_cruise, self.v_desired_filter.x, personality, sm['controlsState'].curvature, a_cruise_min)" in src
  # PLN-18 の頭打ちはモデルの加速のまま (持ち上げた値を渡すと、外した前車へ向けて加速する)
  assert src.index("output_a_target_mpc = min(output_a_target_mpc, output_a_target_e2e)") < src.index(call)
