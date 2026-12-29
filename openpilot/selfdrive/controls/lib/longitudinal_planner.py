#!/usr/bin/env python3
import numpy as np

import openpilot.cereal.messaging as messaging
from openpilot.cereal import log
from opendbc.car.interfaces import ACCEL_MIN, ACCEL_MAX
from openpilot.common.constants import CV
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.common.realtime import DT_MDL
from openpilot.selfdrive.modeld.constants import ModelConstants
from openpilot.selfdrive.controls.lib.accel_boost import AccelBoost
from openpilot.selfdrive.controls.lib.curve_speed import CurveSpeed
from openpilot.selfdrive.controls.lib.highway_accel import HighwayAccel  # GS450h PLN-20
from openpilot.selfdrive.controls.lib.lane_change_lead import NO_LEADS, passing_slower_lead  # GS450h PLN-18
from openpilot.selfdrive.controls.lib.lead_creep import LeadCreep  # GS450h PLN-17
from openpilot.selfdrive.controls.lib.longcontrol import LongCtrlState
from openpilot.selfdrive.controls.lib.longitudinal_mpc_lib.long_mpc import LongitudinalMpc, LongitudinalPlanSource
from openpilot.selfdrive.controls.lib.longitudinal_mpc_lib.long_mpc import T_IDXS as T_IDXS_MPC
from openpilot.selfdrive.controls.lib.drive_helpers import CONTROL_N, get_accel_from_plan, should_stop
from openpilot.selfdrive.car.cruise import V_CRUISE_MAX, V_CRUISE_UNSET
from openpilot.common.swaglog import cloudlog

from openpilot.sunnypilot.selfdrive.controls.lib.longitudinal_planner import LongitudinalPlannerSP

J_CRUISE_VALS = [1.6, 1.2, 0.8, 0.6]
J_CRUISE_BP = [0., 10.0, 25., 40.]
# GS450h PLN-5 / PLN-12 (09-06 に -0.5、10-20 user 判断「-0.3」): 巡航の減速要求は制動灯側に入りにくい深さまで (上流は -0.5)。
# a_cruise = clip(v_cruise - v, A_CRUISE_MIN, max_accel) は設定速度との差をそのまま加速度にするので、深いと設定を下げただけで
# 摩擦ブレーキが入る。車に送った指令で測ると ACC_BRAKING は -0.25..-0.3 で 23%・-0.4 前後で 50%・-0.5..-0.6 で 94% 立つ
# (archive/probes/_acc_brake_threshold.py。目標 aTarget で測ると浅く見える = carcontroller が目標と実測の差を足すため)。
# carcontroller の GS_SHALLOW_DECEL_FLOOR と同じ値にしておく (浅い要求を補正でこれより深くしない)。
# ⚠ 前車追従 (MPC 候補) と e2e 候補はこの定数を通らない。下り坂の速度超過はここに含まれる (user 判断で浅いまま)
A_CRUISE_MIN = -0.3
# 上流 #39574 (12-05) は、ドライバーが反応しない / 警告で op が降りる途中 (controlsState.forceDecel) の巡航の下限だけ -1.2 に戻した。
# GS は入れない (user 12-08「まえのまま」): その減速も 09-06 からと同じ A_CRUISE_MIN まで。
# ⚠ ドライバーモニタの無反応で止めに行く減速も浅いまま (上流の実測: 下限 -0.5 で 13 m/s からの停止距離が 77m -> 171m)。
#   居眠りのときだけ深くするなら、forceDecel のうち sm['selfdriveState'].state が softDisabling でないものを見分けて -1.2 を渡す
#   (システムエラーは softDisabling、ドライバーモニタの無反応は noResponseForceDecel で立つ)。
#   下限を通す形 (a_cruise_min / a_min) は上流と同じにしてあるので、上流どおりにするならこの値を -1.2 にするだけ
A_FORCE_DECEL_MIN = A_CRUISE_MIN
CONTROL_N_T_IDX = ModelConstants.T_IDXS[:CONTROL_N]
# GS450h PLN-1_8 (08-29): e2e の action ヘッドは -2.7 付近で飽和する。同じモデルの経路 (modelV2.acceleration) が -3.3 を描いても
# action は -2.67 止まりで、信号で止まりきれずドライバーが踏んだ。同じモデルの経路を持ってきて min() を取り、床で深さを決める。
# 12-07: FTMV1.1 でも生の指令は -2.0 付近で頭打ちで、外すと強いブレーキの 7 場面で指令が浅くなる (最大 -2.73 -> -2.05) = 残す。
# ⚠ 定数オフセットやスケールでは代用できない (壁に当たっていない route でも誤発火し、床を付けても減らない)。
#   床は「どこまで深くするか」だけで「いつ発火するか」には関与しない。門は min() のほうで、経路が action より浅ければ何も起きない。
# ⚠ modeld ではなく planner に置く。modeld で潰すと modelV2.action の記録が補正後になり、壁の位置をログから測れなくなる
#   (計測 = archive/probes/_e2e_accel_ceiling.py)。
# 12-25 (user 判断で線形に): 旧版は -2.0 を割った瞬間に丸ごと切り替え、段が付いた (12-24 1c1 seg47: モデル -1.79 -> -2.01 で
#   指令 -1.79 -> -2.71)。BP の間で 0 -> 全量へ混ぜる。Springbock の 9 走行・OP の縦 109 分の再生で、段は最大 0.74 -> 0.34
#   (0.2 秒あたり)、止まる位置の差は -0.9〜+0.5m。⚠ -2.5 まで広げると段は 0.25 まで減るが、止まる位置が最大 2.2m 延びる。
#   -1.0 から始めると普段の減速まで深くなる (比べた道具 = openpilot repo archive/probes/_planner_ab_replay.py)。
E2E_ACCEL_PATH_BP = [-2.25, -1.5]  # [m/s^2] モデルの要求がこの区間で、経路の効きを 全量 -> 0
E2E_ACCEL_PATH_FLOOR = -3.0  # ここより深くはしない (ACCEL_MIN -3.5 に 0.5 残す)
E2E_ACCEL_PATH_N = 9         # 経路の先頭 0.6s (ModelConstants.T_IDXS[8] = 0.625)
E2E_ACCEL_PATH_RC = 0.15     # 経路 min の平滑 (modeld の LONG_SMOOTH_SECONDS と同じ桁)


# GS450h 巡航候補: 旧版 (追従前) の速度別の加速上限テーブル + ジャーク制限 (上流は上限 ACCEL_MAX = 2.0 で、加速はモデルが決める)。
# ⚠ 12-19: PLN-9 (10-19〜。e2e は減速したいときだけ min の候補にし、加速は巡航候補で決める) を外した = 上流どおり e2e は常に候補
#   (op1.0 の Autospeed の形。user 12-19「9だけを外すのはあり」、市街地で設定速度まで無駄に加速するのを嫌って)。
#   再生 (Springbock の 1b6〜1b9) で、減速・止まれ・前車ありの発進は差 0、前車なしの加速の中央値は 20-40km/h 1.31 -> 1.08 /
#   40-60km/h 1.21 -> 0.59。戻すなら 12-19 のコミットを revert。モデルを替えたら同じ再生 (_planner_ab_replay.py) で見直す。
A_CRUISE_MAX_VALS = [1.6, 1.2, 0.8, 0.6]   # 旧版 (追従前) の巡航加速上限
A_CRUISE_MAX_BP = [0., 10.0, 25., 40.]
# more aggressive だけの上乗せ (10-10 は全速度で 1.25 倍、ACCEL_MAX で頭打ち)。
# 12-04 user 判断「高速なほど今の上限に近づけるが少し下げ、低速は stock に近づける」: 停止では上の表のまま (1.0 倍)、108km/h 以上は
# 1.2 倍、間は直線。旧 1.25 倍との比 = 0km/h -20% (2.0 -> 1.6) / 36km/h -15% (1.5 -> 1.28) / 72km/h -9% (1.17 -> 1.06) /
# 108km/h 以上 -4% (0.92 -> 0.88)。⚠ 表そのもの (ほかの personality) は変えていない
MORE_AGGRESSIVE_ACCEL_SCALE_BP = [0., 30.]
MORE_AGGRESSIVE_ACCEL_SCALE_V = [1.0, 1.2]
_A_TOTAL_MAX_V = [1.7, 3.2]                # カーブ中は横加速度と合わせた総加速度で抑える (旧版)
_A_TOTAL_MAX_BP = [20., 40.]

# GS450h PLN-10 (10-19, user 判断「L2 なので有効でよい」「偽陽性は許容する」): lead なしの停止から自動で出ない = 青でも action
# ヘッドが止まれのまま (big の lead なし停止 81 回中 34 回がドライバー発進)。同じモデルの計画速度が動いたら e2e の止まれを外す。
# 持続の確認は PLN-3 (resume_gate.py。止まれが 1.0s 下り続けたら発進。12-09 に 1.5s から) に任せる。
# 0.1 m/s は救える回数が最大の値: 81 停止で早く出られる 57 / ⚠ 赤で許可 2 (fcam で赤を確認) / 救えない 22
# (_launch_accel_probe.py --go-rules)。計画の最遠点位置で判定する案は 48 / 4 / 29 で劣る
PLAN_GO_V = 0.1              # [m/s] modelV2.velocity の T_IDXS[15] (~2.2s 先) がこれを超えたら
PLAN_GO_IDX = 15             # ⚠ 1 点は 20Hz で揺れ (route ed は 0.08-0.38)、1 フレーム割ると PLN-3 の窓 (1.0s) がリセットされる
                             #   = ed は救えない。区間の最大 (1.0-3.9s 先) で見ると揺れは消えるが、赤のうちに遠い側が上がって
                             #   赤の候補が 17-29 回に増える (20Hz 評価) ので不採用
PLAN_GO_MAX_V = 3.0          # [m/s] ~11km/h 未満 (停止・発進直後) だけ
PLAN_GO_ACCEL = 0.5          # [m/s^2] 発進の加速度の下限 (穏やかに)

# GS450h PLN-14 (11-13, user 判断「実装する」): 停止車間のばらつきを減らす。上流は MPC を「計画上の速度」(v_desired_filter = 実速度へ
# 2.0s で寄せつつ自分の目標加速度を積分した値) から解く。GS は低速の減速で車の減速が指令より浅く、計画速度が実速度より 0.24 m/s
# 低いまま止まりに行くので、その停止での車の効き具合と接近速度で止まる位置が動く。減速を計画している間の低速だけ実速度へ速く寄せる。
# 閉ループ sim (archive/probes/_stop_sim.py、実走 105 停止を再現): 停止車間 p10-p90 の幅 1.27 -> 1.06m、坂 1° あたり 7.1 -> 3.8cm。
# carcontroller の補正を強める案は止まる位置が遠くなるだけで幅は減らない。
# ⚠ これだけだと止まる位置が 0.75m 遠くなる。long_mpc の EXTRA_STOP_DISTANCE を 2.0 -> 1.0 にして合わせてある。片方だけ戻さないこと。
# ⚠ 加速・発進 (前回の目標 >= 0) と 29km/h 以上は上流のまま。sim で確かめたのは停止だけで、速度の計測ノイズは入れていない。
V_DESIRED_RC = 2.0                    # [s] 上流の値
V_DESIRED_RC_DECEL = 0.2              # [s] 減速を計画している間、V_DESIRED_RC_DECEL_BP[0] 以下で
V_DESIRED_RC_DECEL_BP = [5.0, 8.0]    # [m/s] この区間で V_DESIRED_RC_DECEL -> V_DESIRED_RC


def get_max_accel(v_ego, personality=log.LongitudinalPersonality.standard):
  max_accel = float(np.interp(v_ego, A_CRUISE_MAX_BP, A_CRUISE_MAX_VALS))
  if personality == log.LongitudinalPersonality.moreAggressive:
    scale = float(np.interp(v_ego, MORE_AGGRESSIVE_ACCEL_SCALE_BP, MORE_AGGRESSIVE_ACCEL_SCALE_V))
    max_accel = min(max_accel * scale, ACCEL_MAX)
  return max_accel


def get_cruise_target(v_cruise, v_ego, personality=log.LongitudinalPersonality.standard, curvature=0.0, a_min=A_CRUISE_MIN):
  """巡航候補の目標 (ジャーク制限の前)。a_min は上流 #39574 の形 (forceDecel のとき A_FORCE_DECEL_MIN。GS では A_CRUISE_MIN と同じ値)"""
  max_accel = get_max_accel(v_ego, personality)
  # カーブ中は総加速度 (前後 + 横) で抑える。横加速度は controlsState.curvature (舵角からオフセット補正済み) から
  a_total_max = np.interp(v_ego, _A_TOTAL_MAX_BP, _A_TOTAL_MAX_V)
  a_y = v_ego ** 2 * abs(curvature)
  max_accel = min(max_accel, float(np.sqrt(max(a_total_max ** 2 - a_y ** 2, 0.))))
  return float(np.clip(v_cruise - v_ego, a_min, max_accel))


def get_cruise_accel(v_cruise, v_ego, a_cruise_prev, a_target_prev, dt, personality=log.LongitudinalPersonality.standard, curvature=0.0,
                     a_min=A_CRUISE_MIN):
  # GS の巡航候補は旧版テーブル + ジャーク制限。上流 #39266 の 1 秒フィルタ (smooth_value) は GS では入れず、上流も #39589 (12-05) で外した。
  # 下限の a_target_prev (上流 #39127 = 設定速度を下げたときの遅れ取り) は上流どおり。GS は呼び出し側で a_cruise_prev を今の指令に
  # 寄せている (下の「巡航候補は前回 min を取っていなかったなら」) ので、SCC / SLA が指令を書き換えない限り値は今までと変わらない
  target_accel = get_cruise_target(v_cruise, v_ego, personality, curvature, a_min)
  j_cruise = np.interp(v_ego, J_CRUISE_BP, J_CRUISE_VALS)
  target_accel = float(np.clip(target_accel, min(a_cruise_prev, a_target_prev) - j_cruise * dt, a_cruise_prev + j_cruise * dt))

  return target_accel


def get_v_desired_rc(v_ego, a_target_prev):
  """PLN-14: 計画速度 (MPC の初期速度) を実速度へ寄せる時定数 [s]。"""
  if a_target_prev >= 0.0:
    return V_DESIRED_RC
  return float(np.interp(v_ego, V_DESIRED_RC_DECEL_BP, [V_DESIRED_RC_DECEL, V_DESIRED_RC]))


class LongitudinalPlanner(LongitudinalPlannerSP):
  def __init__(self, CP, CP_SP, init_v=0.0, init_a=0.0, dt=DT_MDL):
    self.CP = CP
    self.mpc = LongitudinalMpc(dt=dt)
    LongitudinalPlannerSP.__init__(self, self.CP, CP_SP, self.mpc)
    self.fcw = False
    self.dt = dt
    self.accel_boost = AccelBoost()
    self.curve_speed = CurveSpeed(dt)
    self.lead_creep = LeadCreep(dt)  # GS450h PLN-17
    self.highway_accel = HighwayAccel(dt)  # GS450h PLN-20

    self.v_desired_filter = FirstOrderFilter(init_v, V_DESIRED_RC, self.dt)
    self.e2e_path_accel = FirstOrderFilter(0.0, E2E_ACCEL_PATH_RC, self.dt)  # PLN-1_8
    self.last_plan_source = LongitudinalPlanSource.cruise  # 前回 min を取った候補 (巡航候補の立ち上げ直しに使う)
    self.plan_go_armed = False  # PLN-10: 停止してから PLAN_GO_MAX_V を超えるまで True
    self.a_cruise = init_a
    self.output_a_target = init_a
    self.output_should_stop = False

    self.v_desired_trajectory = np.zeros(CONTROL_N)
    self.a_desired_trajectory = np.zeros(CONTROL_N)
    self.j_desired_trajectory = np.zeros(CONTROL_N)

  def update(self, sm):
    LongitudinalPlannerSP.update(self, sm)

    v_ego = sm['carState'].vEgo
    personality = sm['selfdriveState'].personality
    v_cruise_kph = min(sm['carState'].vCruise, V_CRUISE_MAX)
    v_cruise = v_cruise_kph * CV.KPH_TO_MS
    a_cruise_min = A_CRUISE_MIN
    if sm['controlsState'].forceDecel:
      v_cruise = 0.0
      a_cruise_min = A_FORCE_DECEL_MIN

    long_control_off = sm['controlsState'].longControlState == LongCtrlState.off

    # Reset current state when not engaged, or user is controlling the speed
    reset_state = long_control_off if self.CP.openpilotLongitudinalControl else not sm['selfdriveState'].enabled
    # PCM cruise speed may be updated a few cycles later, check if initialized
    v_cruise_initialized = sm['carState'].vCruise != V_CRUISE_UNSET
    reset_state = reset_state or not v_cruise_initialized

    if reset_state:
      self.v_desired_filter.x = v_ego
      self.output_a_target = np.clip(sm['carState'].aEgo, ACCEL_MIN, ACCEL_MAX)
      self.a_cruise = self.output_a_target
      self.accel_boost.reset()
      self.curve_speed.reset()
      self.lead_creep.reset()
      self.highway_accel.reset()

    # Prevent divergence, smooth in current v_ego
    # PLN-14: 減速を計画している間の低速は実速度へ速く寄せる (self.output_a_target はここでは前回の目標)
    self.v_desired_filter.update_alpha(get_v_desired_rc(v_ego, self.output_a_target))
    self.v_desired_filter.x = max(0.0, self.v_desired_filter.update(v_ego))

    # No change cost when user is controlling the speed, or when standstill
    prev_accel_constraint = not (reset_state or sm['carState'].standstill)

    # Get new v_cruise and a_target from Smart Cruise Control and Speed Limit Assist
    prev_output_a_target = self.output_a_target  # the cruise law's lower bound, before update_targets reseeds it
    v_cruise, self.output_a_target = LongitudinalPlannerSP.update_targets(self, sm, self.v_desired_filter.x, self.output_a_target, v_cruise)

    # PLN-18: 右への車線変更中、元の車線に残る遅い前車は MPC に渡さない (判定・経緯・検証は lane_change_lead.py)
    # ⚠ 渡したまま結果だけ浅くすると、MPC の a_prev に減速の計画が溜まり、条件が外れた瞬間に前より深く踏む (12-24 の閉ループ再生で -1.96 -> -3.25)
    passing_lead = passing_slower_lead(sm['modelV2'], sm['radarState'], v_ego)

    self.mpc.set_weights(prev_accel_constraint, personality=personality)
    if self.CP.openpilotLongitudinalControl:
      self.mpc.set_cur_state(self.v_desired_filter.x, self.output_a_target)
      self.mpc.update(sm['modelV2'], NO_LEADS if passing_lead else sm['radarState'], personality=personality)
    else:
      self.mpc.set_cur_state(v_ego, sm['carState'].aEgo)
      self.mpc.update(None, sm['radarState'], personality=personality)

    self.v_desired_trajectory = np.interp(CONTROL_N_T_IDX, T_IDXS_MPC, self.mpc.v_solution)
    self.a_desired_trajectory = np.interp(CONTROL_N_T_IDX, T_IDXS_MPC, self.mpc.a_solution)
    self.j_desired_trajectory = np.interp(CONTROL_N_T_IDX, T_IDXS_MPC[:-1], self.mpc.j_solution)

    # TODO counter is only needed because radar is glitchy, remove once radar is gone
    self.fcw = self.mpc.crash_cnt > 2 and not sm['carState'].standstill
    if self.fcw:
      cloudlog.info("FCW triggered")

    # Save starting point for next iteration
    a_prev = self.output_a_target

    action_t =  self.CP.longitudinalActuatorDelay + DT_MDL
    output_a_target_mpc = get_accel_from_plan(self.v_desired_trajectory, self.a_desired_trajectory, CONTROL_N_T_IDX,
                                              action_t=action_t)
    output_should_stop_mpc = should_stop(v_ego, output_a_target_mpc)
    # 上流 #39307 のカーブ減速 (6 秒先までに横 2.8 m/s^2 を超える予測で最大 -0.5、0.5 m/s^3 で出入り)。上流どおり e2e 候補に足す。
    # ⚠ 12-24: PLN-16 (12-04〜。巡航候補の目標に乗せて -0.3 で止める) を外した (user「カーブだけ」)。当時 e2e に足せなかった理由
    #   (PLN-9 の門と PLN-11c の床との噛み合わせ) は 12-19 に両方外して無くなった。1ba〜1c2 の再生で差が出たのは本物のカーブ 9 か所
    #   だけで、うち 6 か所は運転者が手でハンドルを足していた (要る横 G 2.9〜3.5 に GS の上限が届かない) = 速度を落とす側が正しい。
    # ⚠ SCC Vision が ON の間は LongitudinalPlannerSP._update_curve_speed が NoCurveSpeed に差し替えるので 0 のまま (カーブは SCC Vision
    #   が受け持つ。12-06 から GS 調整なしの上流そのまま。GS 調整が要るなら 6748ed8653 の vision_controller.py から戻す)
    curve_offset = self.curve_speed.update(sm['modelV2'], sm['vehicleParameters'].roll)
    output_a_target_e2e = sm['modelV2'].action.desiredAcceleration
    output_should_stop_e2e = sm['modelV2'].action.shouldStop

    # PLN-1_8: action ヘッドの飽和を、同じモデルの経路で補う。⚠ 効いていない間もフィルタは
    # 回す (効き始めに古い値を出さないため)。shouldStop はモデルの判断のまま触らない。
    # ⚠ capnp のリストは直接スライスしない。この repo の作法は np.array() 経由
    #   (sunnypilot/.../vision_controller.py と同じ)。
    # ⚠ 10-19 追従: accel_boost より前に置く (boost は補正後の e2e 候補に乗る)。
    accel_path = sm['modelV2'].acceleration.x
    if len(accel_path) >= E2E_ACCEL_PATH_N:
      path_accel = float(np.min(np.array(accel_path)[:E2E_ACCEL_PATH_N]))
      self.e2e_path_accel.update(float(np.clip(path_accel, ACCEL_MIN, ACCEL_MAX)))
      deeper = min(output_a_target_e2e, max(self.e2e_path_accel.x, E2E_ACCEL_PATH_FLOOR))  # 要求より浅くはしない
      output_a_target_e2e += float(np.interp(output_a_target_e2e, E2E_ACCEL_PATH_BP, [1.0, 0.0])) * (deeper - output_a_target_e2e)
    # ⚠ PLN-1_8 の後に足す。前に足すと、カーブの -0.5 だけで E2E_ACCEL_PATH_BP に入って経路の補いまで発火する
    output_a_target_e2e += curve_offset

    # PLN-10: lead なしの停止で、計画は動いたのに action が止まれのまま → e2e の止まれを外して穏やかに出す
    # ⚠ 停止から始まった低速区間だけ (11-21 Fable review)。v < PLAN_GO_MAX_V だけだと、止まりに行く途中 (減速して 11km/h を
    #   割ったところ) でも計画速度が 0.1 を超えていれば止まれを外してしまう。一度止まったら PLAN_GO_MAX_V を超えるまで有効
    #   (発進直後に計画速度が 1 フレーム揺れても切れないように、揺れでは解除しない)
    if sm['carState'].standstill:
      self.plan_go_armed = True
    elif v_ego >= PLAN_GO_MAX_V:
      self.plan_go_armed = False
    plan_v = sm['modelV2'].velocity.x
    if (self.plan_go_armed and v_ego < PLAN_GO_MAX_V and not sm['radarState'].leadOne.present and sm['modelV2'].big
            and len(plan_v) > PLAN_GO_IDX and plan_v[PLAN_GO_IDX] > PLAN_GO_V):
      output_should_stop_e2e = False
      output_a_target_e2e = max(output_a_target_e2e, PLAN_GO_ACCEL)

    # PLN-17: 止まった列で前車が前へ進んだのにモデルの止まれが下りない → 止まれを外し、加速は MPC (車間) に任せる。
    # 外してよいかの判定は lead_creep.py (経緯と検証もそこ)。PLN-10 の lead あり版にあたる
    if self.lead_creep.update(sm['radarState'].leadOne, sm['carState'], v_ego, sm['modelV2'].big, output_should_stop_e2e, output_should_stop_mpc):
      output_should_stop_e2e = False
      output_a_target_e2e = max(output_a_target_e2e, output_a_target_mpc)

    # PLN-18: 前車を外して解いた MPC は「前が空いている」加速を返すので、モデルの加速まで (減速をやめるだけで、ブーストで前車へ寄せない)
    if passing_lead:
      output_a_target_mpc = min(output_a_target_mpc, output_a_target_e2e)

    # ⚠ 12-19: PLN-11c (10-20〜。lead なしで止まるつもりのない e2e 減速を A_CRUISE_MIN = -0.3 で止める床) を外した = モデルの減速は
    #   上流どおりそのまま (user 12-19「取っ払う」)。1b6〜1b9 で床が効いた 15 区間を画像つきで見ると、全部に減速の理由
    #   (先の赤・交差点・radar が拾っていない前車) があり、運転者がブレーキを踏んだ 2 回は床がモデルの -1.68 / -0.52 を -0.3 に
    #   丸めていた。代わりに「緩めかけてやめた」場面で最大 -0.36〜-0.66 の短い減速が増える。戻すならこのコミットを revert。
    #   車側の床 (carcontroller の GS_SHALLOW_DECEL_FLOOR、補正で浅い要求を深くしない) は別物なので残す。

    # 巡航候補は前回 min を取っていなかったなら今の指令から立ち上げる (e2e -> 巡航の切替で指令が跳ねないように)。
    # ⚠ self.mpc.source は上の mpc.update() で上書きされるので、前回の選択は self.last_plan_source で持つ
    a_cruise_prev = self.a_cruise if self.last_plan_source == LongitudinalPlanSource.cruise else min(self.a_cruise, a_prev)
    # 上流 #39589 (12-05、user 12-09「入れて配る」): 巡航候補は実速度でなく計画速度 (v_desired_filter.x) から計算する。
    # 上流の説明は「設定速度付近の行き過ぎと振動を直す、ハイブリッドのトヨタの回転数は普通のまま」。
    # GS は加速上限のテーブルとカーブの総加速度制限も同じ速度で引く。止まれの判定 (下の PLN-11a) は実速度のまま
    self.a_cruise = get_cruise_accel(v_cruise, self.v_desired_filter.x, a_cruise_prev, prev_output_a_target, self.dt,
                                     personality, sm['controlsState'].curvature, a_cruise_min)
    # PLN-11a: 止まれは立ち上げ前の目標で判定する。停止中は指令 (e2e の止まれ) から立ち上げるので self.a_cruise も
    # 0.1 未満にいて、PLN-10 が止まれを外しても巡航候補が止まれを出し続け、PLN-3 の窓 (当時 1.5s) の始まりが遅れていた
    # (user 10-20「lead なし発車の反応が前より遅い」)。上流の巡航候補は停止中も上限にいるので止まれを出さない。
    # forceDecel (v_cruise = 0) では目標が ~0 になり、今までどおり止まれを出す
    cruise_should_stop = should_stop(v_ego, get_cruise_target(v_cruise, v_ego, personality, sm['controlsState'].curvature))

    # 上流の加速ブースト (personality 別。計画が今の速度より先へ行くほど最大 +0.3 と加速の 2 割増し) は e2e 候補に乗る。
    # 12-19 に PLN-9 を外したので、上流どおり常に効く (それまでは減速・停止と 18km/h 未満だけ)。
    # ⚠ モデルが止まれ (action.shouldStop) と言っている間は乗せない。PLN-10 がモデルの止まれを外して出るとき、e2e 候補は
    #   PLAN_GO_ACCEL (穏やかに 0.5) のままになる (赤での誤発進を承知で入れた機能なので、出だしの強さは決めた値にしておく)。
    #   0.5 で走り続けるわけではない: PLN-10 が効くのは PLAN_GO_MAX_V 未満だけで、その先はモデルの加速 (+ ブースト) が e2e 候補になる。
    #   止まれが下りている発進は止まっていても乗るので最大 0.9 で出る。モデルが止まれに転じると 1 フレームでブースト分 (最大 0.4) が抜ける
    # ⚠ 非有限は捨てて作り直す。modelV2.position が NaN / inf のフレームを 1 枚食うと上流のフィルタは固着する (NaN なら以後 e2e 候補が
    #   min から黙って外れ、+inf なら戻り値は有限のままブースト最大が乗り続ける) ⇒ 戻り値だけでなくフィルタの中身も見る
    # カーブ減速の間は上流どおりブーストを切る (curve_offset を渡す)
    boosted_a_target_e2e = self.accel_boost.update(sm, output_a_target_e2e, curve_offset)
    if not np.all(np.isfinite([boosted_a_target_e2e, self.accel_boost.plan_ahead_filter.x, self.accel_boost.bias_filter.x])):
      self.accel_boost.reset()
    elif not sm['modelV2'].action.shouldStop:
      output_a_target_e2e = boosted_a_target_e2e

    # PLN-20: 高速道路では、モデルが減速したがっていない限り e2e 候補を巡航の目標まで持ち上げる (判定・経緯・検証は highway_accel.py)
    # ⚠ 渡すのはジャーク制限の前の目標。self.a_cruise は e2e が min を取るたびに今の指令から立ち上げ直すので、重みが途中のとき進まなくなる
    highway_target = get_cruise_target(v_cruise, self.v_desired_filter.x, personality, sm['controlsState'].curvature, a_cruise_min)
    output_a_target_e2e = self.highway_accel.update(v_ego, sm['modelV2'], output_a_target_e2e, output_should_stop_e2e, curve_offset, highway_target)

    candidates = [(output_a_target_mpc, self.mpc.source, output_should_stop_mpc),
                  (self.a_cruise, LongitudinalPlanSource.cruise, cruise_should_stop),
                  (output_a_target_e2e, LongitudinalPlanSource.e2e, output_should_stop_e2e)]

    output_a_target, self.mpc.source, _ = min(candidates, key=lambda c: c[0])
    self.last_plan_source = self.mpc.source
    self.output_should_stop = any(should_stop for _, _, should_stop in candidates)
    self.output_a_target = np.clip(output_a_target, ACCEL_MIN, ACCEL_MAX)

    self.v_desired_filter.x = self.v_desired_filter.x + self.dt * (self.output_a_target + a_prev) / 2.0

  def publish(self, sm, pm):
    plan_send = messaging.new_message('longitudinalPlan')

    plan_send.valid = sm.all_checks()

    longitudinalPlan = plan_send.longitudinalPlan
    longitudinalPlan.modelMonoTime = sm.logMonoTime['modelV2']
    longitudinalPlan.processingDelay = (plan_send.logMonoTime - sm.logMonoTime['modelV2']) / 1e9
    longitudinalPlan.solverExecutionTime = self.mpc.solve_time

    longitudinalPlan.speeds = self.v_desired_trajectory.tolist()
    longitudinalPlan.accels = self.a_desired_trajectory.tolist()
    longitudinalPlan.jerks = self.j_desired_trajectory.tolist()

    longitudinalPlan.hasLead = sm['radarState'].leadOne.present or sm['radarState'].leadTwo.present
    longitudinalPlan.longitudinalPlanSource = self.mpc.source
    longitudinalPlan.fcw = self.fcw

    longitudinalPlan.aTarget = float(self.output_a_target)
    longitudinalPlan.shouldStop = bool(self.output_should_stop)
    longitudinalPlan.allowBrake = True

    pm.send('longitudinalPlan', plan_send)

    self.publish_longitudinal_plan_sp(sm, pm)
