"""GS450h PLN-18: 右への車線変更 (追い越し) の最中に、元の車線に残る遅い前車のためには減速しない。

radard は車線変更中かどうかを見ない。100m 以上先の遅い車はモデルの前車の確信が 0.5 をまたぐので、移っている最中に一瞬だけ前車になり、
MPC が速度差 (40〜50km/h) に合わせて最大 -2.0 まで減速する (12-24 route 1c1 seg10 = 115km/h、107m 先 67km/h で -2.07、運転者がアクセル)。
80km/h 以上の右への変更 169 回のうち 25 回 (15%) で起き、その 68% で運転者がアクセルを踏んでいた (ほかの右への変更では 6%)。

ここは「いまの前車は、これから通る線の左に残る車か」だけを決める。True の間、planner はその前車を MPC (車間) に渡さず (NO_LEADS)、
MPC の候補をモデルの加減速で頭打ちにする。モデル自身が減速したい場面 (移る先が詰まっている、料金所) はモデルの減速がそのまま残る。
条件が外れたら、前車がいま現れたのと同じに減速を始める。

見分け方 = 前車の横位置と、モデルがこれから通る線 (modelV2.position) の、前車の距離での横のずれ。
  変更が終わった 0.5〜5 秒後の位置を radar の生の点で追って答え合わせした割合 (過去の右への変更 200 回):
    ずれ +2.5m 以上 = 元の車線 100%、+1.8〜2.5 = 90%、+1.2〜1.8 = 70%、+0.6 未満 = 自分の前が 91% 以上。
  +1.5m だけだと、速度差がほとんど無い車の取り違えが残る。追い越す相手は遅いので PASS_CLOSING を足すと取り違えは 0 になる。
検証 (12-24、このファイルと planner・long_mpc の実物を PC で閉ループに回した。過去の右への変更 198 回、道具は openpilot repo の
  archive/probes/_lane_change_sim.py):
  条件が成り立たない 154 回は指令がまったく同じ。成り立った 44 回で、変更中の指令が -1.0 より深いのが全体で 14 -> 7 回、
  モデルは減速していない (-0.5 より浅い) のにそうなるのは 9 -> 3 回。1c1 seg10 は -2.11 -> -0.03。
  残るのは、横ずれが +1.5m 前後で決めきれない場面 (127 seg109)、映像だけの前車が重なって条件が切れる場面 (18a seg40、-1.75 -> -1.96)。
  変更の途中でやめて遅い車が自分の前に残る想定 (モデルは助けない): 最小の車間は前後とも 27m、最も深い指令は -2.42 -> -2.80。
⚠ 前車が 2 台見えていたら、両方が条件を満たすときだけ。移る先の車線の車が 1 台でも前車になっていれば今までどおり減速する。
⚠ 変更をやめて戻るときは、モデルの線が元の車線へ戻るのでずれが消え、その場で今までどおりに戻る (状態は持たない)。
  PASS_TTC / PASS_MAX_BRAKE は、そこから減速を始めても普通のブレーキで間に合う距離だけに限るため。
⚠ 計画速度の条件 (PASS_PLAN_DROP) は料金所用。12-24 route 1c1 seg3 は、変更の途中でモデルの 10 秒後の計画が 115 -> 54km/h に落ちた。
⚠ 右だけ (日本の追い越し車線)。左への変更は 238 回で 4 回しか起きず、左は遅い車の列へ戻る変更なので外さない。
"""
from types import SimpleNamespace

import numpy as np

from openpilot.cereal import log

LaneChangeState = log.LaneChangeState
LaneChangeDirection = log.LaneChangeDirection

PASS_MIN_V = 60 / 3.6     # [m/s] 自車がこれより速いときだけ (市街地の右折車線への変更では外さない)
PASS_OFFSET = 1.5         # [m] 前車が、これから通る線よりこれだけ左にいる
PASS_CLOSING = 4.0        # [m/s] 前車がこれだけ自車より遅い
PASS_TTC = 6.0            # [s] 今の速度差で追いつくまで、これより長い
PASS_MAX_BRAKE = 1.5      # [m/s^2] PASS_GAP 手前で前車と同じ速度になるのに要る減速が、これより小さい
PASS_GAP = 10.0           # [m]
PASS_LEAD_DECEL = -1.0    # [m/s^2] 前車がこれより強く減速していない
PASS_PLAN_DROP = 3.5      # [m/s] モデルの 10 秒後の計画速度が、今よりこれ以上は落ちていない


_NO_LEAD = SimpleNamespace(present=False, modelProb=0.0)
NO_LEADS = SimpleNamespace(leadOne=_NO_LEAD, leadTwo=_NO_LEAD)   # MPC に渡す「前車なし」の radarState

def _left_behind(lead, path_x, path_y, v_ego):
  # yRel は左が正、modelV2 の y は右が正なので、足すと「これから通る線から左へ何 m か」になる
  # (dRel は車の前端から、path_x はカメラからで約 1.5m 違うが、数十 m 先の横位置には効かない)
  offset = lead.yRel + np.interp(lead.dRel, path_x, path_y)
  closing = v_ego - lead.vLead
  if not (offset > PASS_OFFSET and closing > PASS_CLOSING):   # NaN はここで False になる
    return False
  brake = closing**2 / (2 * max(lead.dRel - PASS_GAP, 1.0))
  return lead.dRel > PASS_TTC * closing and brake < PASS_MAX_BRAKE and lead.aLeadK > PASS_LEAD_DECEL


def passing_slower_lead(model, radar_state, v_ego):
  """右への車線変更中で、見えている前車が全部、元の車線に残る遅い車なら True。"""
  if v_ego < PASS_MIN_V or model.meta.laneChangeState != LaneChangeState.laneChangeStarting \
     or model.meta.laneChangeDirection != LaneChangeDirection.right:
    return False

  leads = [lead for lead in (radar_state.leadOne, radar_state.leadTwo) if lead.present]
  path_x, path_y, plan_v = (np.array(a) for a in (model.position.x, model.position.y, model.velocity.x))
  if not leads or len(path_x) == 0 or len(path_x) != len(path_y) or len(plan_v) == 0 or not plan_v[-1] > v_ego - PASS_PLAN_DROP:
    return False
  return all(_left_behind(lead, path_x, path_y, v_ego) for lead in leads)
