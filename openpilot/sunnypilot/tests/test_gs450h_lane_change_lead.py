"""PLN-18: 右への車線変更 (追い越し) 中に、元の車線に残る遅い前車のためには減速しない (lane_change_lead.py)。

外してよい場面より「外してはいけない場面」を多く見る。値は 12-24 route 1c1 seg10 (115km/h で右へ移る最中に 103m 先・66km/h の車を拾い、
-2.07 まで減速して運転者がアクセルを踏んだ場面) を基準にしている。
"""
import ast
import importlib.util
import sys
from pathlib import Path
from types import SimpleNamespace as NS
from unittest import mock

import numpy as np
import pytest

LIB = Path(__file__).resolve().parents[2] / "selfdrive" / "controls" / "lib"
KPH = 1 / 3.6
STATE = NS(off=0, preLaneChange=1, laneChangeStarting=2)
DIRECTION = NS(none=0, left=1, right=2)


def load():
  cereal = NS(log=NS(LaneChangeState=STATE, LaneChangeDirection=DIRECTION))
  with mock.patch.dict(sys.modules, {"openpilot": NS(cereal=cereal), "openpilot.cereal": cereal}):
    spec = importlib.util.spec_from_file_location("gs_lane_change_lead", LIB / "lane_change_lead.py")
    module = importlib.util.module_from_spec(spec)
    spec.loader.exec_module(module)
  return module


M = load()


def lead(d=103., left=1.2, v=66., a=-0.3, present=True):
  return NS(present=present, dRel=d, yRel=left, vLead=v * KPH, aLeadK=a, modelProb=0.6)


NONE = lead(present=False)


def check(one=None, two=NONE, v=115., path_right=1.4, plan_v=None, state=STATE.laneChangeStarting, direction=DIRECTION.right):
  """path_right = 前車のあたりで、モデルの線が右へ何 m 行っているか (modelV2 の y は右が正)"""
  x = np.linspace(0, v * KPH * 10, 33)
  plan = v if plan_v is None else plan_v
  model = NS(meta=NS(laneChangeState=state, laneChangeDirection=direction), position=NS(x=x, y=np.interp(x, [0, 60], [0, path_right])),
             velocity=NS(x=np.linspace(v, plan, 33) * KPH))
  return M.passing_slower_lead(model, NS(leadOne=one or lead(), leadTwo=two), v * KPH)


def test_slower_lead_left_behind_is_passed():
  assert check()
  assert check(two=lead())                    # 2 台とも同じ車 (radard は同じ車を両方に入れることが多い)
  assert check(one=NONE, two=lead())          # leadTwo だけに入ることもある


def test_offset_is_measured_from_the_planned_path():
  """前車の yRel は左が正、モデルの線は右が正。符号を取り違えると、移る先の車を外してしまう。"""
  assert not check(path_right=0.)             # 変更をやめて元の車線へ戻る線 = 前車は自分の前
  assert not check(path_right=-1.4)
  assert check(one=lead(left=-8.), path_right=11.)      # 右カーブ: 前車は右に見えるが、線はもっと右
  assert not check(one=lead(left=8.), path_right=-8.)   # 左カーブ: 前車は左に見えるが、線の上にいる


def test_lead_in_the_target_lane_still_brakes():
  assert not check(one=lead(left=-2.6))
  assert not check(two=lead(d=101., left=-2.6, v=102.))
  assert not check(one=lead(d=101., left=-2.6, v=102.), two=lead())


@pytest.mark.parametrize("change", [
  {"state": STATE.off}, {"state": STATE.preLaneChange}, {"direction": DIRECTION.left}, {"direction": DIRECTION.none},
  {"one": NONE},                             # 前車なし = 外す物が無い
  {"one": lead(v=105.)},                     # ほぼ同じ速さ。横位置の取り違えが残っていたのはこの種類だけ
  {"one": lead(d=25., v=97.)},               # 速度差は小さいが近い (追いつくまで 5 秒)
  {"one": lead(d=125., v=45.)},              # 追いつくまで 6 秒あっても、速度差が大きく強いブレーキが要る
  {"one": lead(d=195., v=0.)},               # 止まっている車・列の最後尾は、遠くても外さない
  {"one": lead(a=-1.5)},                     # 前車が強く減速している
  {"plan_v": 95.},                           # モデルの計画が落ちている = 料金所・渋滞 (1c1 seg3)
  {"v": 55., "one": lead(d=60., v=30.)},        # 市街地の右折車線への変更
], ids=lambda c: ",".join(c))
def test_braking_is_kept(change):
  assert not check(**change)


@pytest.mark.parametrize("field", ["dRel", "yRel", "vLead", "aLeadK"])
def test_nan_lead_is_never_passed(field):
  bad = lead()
  setattr(bad, field, float("nan"))
  assert not check(one=bad)


def test_nan_or_empty_plan_is_never_passed():
  assert not check(plan_v=float("nan"))
  model = NS(meta=NS(laneChangeState=STATE.laneChangeStarting, laneChangeDirection=DIRECTION.right), position=NS(x=[], y=[]), velocity=NS(x=[]))
  assert not M.passing_slower_lead(model, NS(leadOne=lead(), leadTwo=NONE), 30.)


def test_no_leads_has_what_the_mpc_reads():
  for one in (M.NO_LEADS.leadOne, M.NO_LEADS.leadTwo):
    assert not one.present and one.modelProb == 0.0


def test_planner_hides_the_lead_from_the_mpc():
  """⚠ 前車を渡したまま結果だけ浅くすると、MPC の a_prev に減速が溜まり、条件が外れた瞬間に前より深く踏む (閉ループ再生で -1.96 -> -3.25)。"""
  source = (LIB / "longitudinal_planner.py").read_text(encoding="utf-8")
  update = next(n for n in ast.walk(ast.parse(source)) if isinstance(n, ast.FunctionDef) and n.name == "update")
  text = ast.unparse(update)
  judge = "passing_lead = passing_slower_lead(sm['modelV2'], sm['radarState'], v_ego)"
  hide = "self.mpc.update(sm['modelV2'], NO_LEADS if passing_lead else sm['radarState'], personality=personality)"
  cap = "output_a_target_mpc = min(output_a_target_mpc, output_a_target_e2e)"
  candidates = "candidates = [(output_a_target_mpc"
  assert [text.count(s) for s in (judge, hide, cap, candidates)] == [1, 1, 1, 1]
  order = [text.index(s) for s in (judge, hide, cap, candidates)]
  assert order == sorted(order)
  # モデルの加減速で頭打ち = ブースト (accel_boost) が乗る前の値を使う
  assert text.index(cap) < text.index("self.accel_boost.update(")
