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
# PLN-5 (2026-09-06): 巡航の減速要求は摩擦ブレーキに入らない深さまでにする (user 判断)。
# a_cruise = clip(v_cruise - v_ego, A_CRUISE_MIN, max_accel) は設定速度との差 (m/s) をそのまま
# 加速度 (m/s^2) にするので、-1.2 だと設定を 10km/h 下げただけで即 -1.2 が立つ。GS 450h の回生では出ない
# 深さなので摩擦ブレーキが入り、後続から見てブレーキランプが点く。
# 実測 (09-05 route 045 の 9 seg、archive/probes/_acc_brake_threshold.py):
#   PCM_CRUISE(466) の ACC_BRAKING は aTarget が -0.5 より深い全帯で点灯率 1.000、-0.3 より浅いと
#   0.03 以下。UN R13-H は 0.7 m/s^2 以下での制動灯点灯を禁止しているので -0.5 なら灯火には
#   出ない見込み (⚠ 実車での目視確認は未実施。点いていたら -0.3 に落とす)。
# ⚠ 本当に制動が要る場面 = 前車追従 (MPC 候補) と e2e 候補はこの定数を通らないので影響しない。
#   下り坂の速度超過もここに含まれるが、user 判断で「ブレーキを踏むほどではない」= -0.5 のまま。
# (10-19 追従: upstream も #39060 で同じ -0.5 にした)
# ★ PLN-12 (10-20) で -0.3 に下げた (user 判断「-0.3」): 車に送った指令 (carOutput) で測り直すと ACC_BRAKING は
#   -0.25..-0.3 で 23%・-0.4 前後で 50%・-0.5..-0.6 で 94% 立つ (0f6-0f9、_acc_brake_threshold.py)。上の「-0.5 なら点かない」は
#   目標 aTarget で測っていたための誤り (GS の carcontroller は目標と実測の差を PID で足すので、指令は目標より深くなる)。
#   carcontroller 側の GS_SHALLOW_DECEL_FLOOR と同じ値にしておく (浅い要求を補正でこれより深くしない)
A_CRUISE_MIN = -0.3
# 上流 #39574 (12-05) は、ドライバーが反応しない / 警告で op が降りる途中 (controlsState.forceDecel) の巡航の下限だけ -1.2 に戻した。
# GS は入れない (user 12-08「まえのまま」): その減速も 09-06 からと同じ A_CRUISE_MIN まで。
# ⚠ ドライバーモニタの無反応で止めに行く減速も浅いまま (上流の実測: 下限 -0.5 で 13 m/s からの停止距離が 77m -> 171m)。
#   居眠りのときだけ深くするなら、forceDecel のうち sm['selfdriveState'].state が softDisabling でないものを見分けて -1.2 を渡す
#   (システムエラーは softDisabling、ドライバーモニタの無反応は noResponseForceDecel で立つ)。
#   下限を通す形 (a_cruise_min / a_min) は上流と同じにしてあるので、上流どおりにするならこの値を -1.2 にするだけ
A_FORCE_DECEL_MIN = A_CRUISE_MIN
CONTROL_N_T_IDX = ModelConstants.T_IDXS[:CONTROL_N]
# PLN-1_8 (2026-08-29): e2e の action ヘッドは -2.7 付近で飽和する。route 016 の信号停止では
# 同じモデルの経路 (modelV2.acceleration) が -3.3 を描いているのに action は -2.67 止まりで、
# 止まりきれずにドライバーがブレーキを踏んだ。経路が -3.0..-3.5 を描いた 51 フレームは
# action が全部 -2.6x に潰れており、分布の裾ではなく飽和。壁はモデルの中にあって外からは
# 動かせないので、**同じモデルの経路**を持ってきて min() を取り、床で開け幅を決める。
#
# ⚠ 定数オフセットやスケールでは代用できない。壁に当たっていない route (00e、走行 11377
#   フレーム) で経路方式は 0 件なのに、一律 -0.4 は 2 件・1.25 倍も 2 件発火する。
#   **床を付けても減らない** — 誤発火は -2.10 -> -2.50 で床 -3.0 に届かないため。
#   床は「どこまで深くするか」の摘みで、「いつ発火するか」には関与しない。門になるのは
#   min() の方で、経路が action より浅ければ自動的に何も起きない。
# ⚠ modeld ではなく planner に置く。modeld で潰すと modelV2.action の記録値が補正後になり、
#   壁の位置をログから測り続けられなくなる (計測 = archive/probes/_e2e_accel_ceiling.py)。
E2E_ACCEL_PATH_GATE = -2.0   # これより深い要求のときだけ経路を見る
E2E_ACCEL_PATH_FLOOR = -3.0  # ここより深くはしない (ACCEL_MIN -3.5 に 0.5 残す)
E2E_ACCEL_PATH_N = 9         # 経路の先頭 0.6s (ModelConstants.T_IDXS[8] = 0.625)
E2E_ACCEL_PATH_RC = 0.15     # 経路 min の平滑 (modeld の LONG_SMOOTH_SECONDS と同じ桁)


# GS450h PLN-9 (10-19, user 判断「B」): 上流 0.11.3 の Autospeed は e2e を常に min の候補に入れるので、lead なしの加速が
# モデル任せになる。実測 (route 0f6): lead なし加速の 95% を e2e が min で取り、36-54km/h では設定速度まで 17km/h 余裕が
# あっても aTarget p50 0.09 m/s^2 (旧 GS の ACC 側は同じ帯で約 1.0)。⇒ e2e は「減速したい」ときだけ候補に入れ、
# 加速は巡航候補で決める (= 追従前の DEC の ACC モードに近い)。巡航候補の上限も旧版の速度別テーブルに戻す。
# ⚠ モデルを替えたら見直す (user 10-19「モデル変わったらまた考える」)。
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
E2E_LOW_V = 5.0              # [m/s] 18km/h 未満は、計画が加速を描いていない限り e2e を候補に残す (停止・発進は e2e の止まれ
                             #   判定が要。外すと前車なしの赤信号で巡航候補が加速を出す)
E2E_LOW_GO_MARGIN = 0.3      # [m/s] PLN-11b: 計画速度 (T_IDXS[PLAN_GO_IDX] ~2.2s 先) が v_ego + これを超えたら低速でも e2e を外す。
                             #   10-19 は 18km/h 未満で e2e を常に残していたため、発進後 ~25km/h まで (18km/h + 保持 1s)
                             #   モデルの弱い加速が min を取っていた (user 10-20「25k あたりまでいくと強くなる」)
E2E_DECEL_GATE = -0.3        # [m/s^2] e2e がこれより強く減速を求めたら候補に入れる
E2E_SLOWDOWN_N = 21          # modelV2.velocity の先頭 ~4.4s (T_IDXS[20] = 3.9s, [21] = 4.3s)
E2E_SLOWDOWN_FRAC = 0.85     # 計画速度の最小がこれ x v_ego を下回る = モデルは減速するつもり
E2E_GATE_HOLD = 1.0          # [s] 一度入れたら最低これだけ保持 (わずかな出入りで指令が跳ねないように)

# GS450h PLN-10 (10-19, user 判断「L2 なので有効でよい」): lead なしの停止から自動で出ない = 青でも action ヘッドが
# shouldStop / accel ~0 のまま (08-20 以降 big の lead なし停止 81 回中 34 回がドライバー発進)。同じモデルの計画速度が
# 動いたら e2e の止まれを外す。持続の確認は longcontrol の PLN-3 (止まれが 1.5s 解け続けたら発進) に任せる。
# 事前評価 (_launch_accel_probe.py --go-rules、08-20 以降 204 route / 81 停止、持続 1.5s、20Hz 判定):
#   0.1 m/s = 早く出られる 57 / ⚠ 赤で許可 2 (0dc・0d8、fcam で赤を確認) / 救えない 22。user 10-19「偽陽性は許容する」で
#   救える回数が最大の値。計画の最遠点位置 (GreenLightAlert と同じ 30m) で判定する案は 48 / 4 / 29 で劣る
PLAN_GO_V = 0.1              # [m/s] modelV2.velocity の T_IDXS[15] (~2.2s 先) がこれを超えたら
PLAN_GO_IDX = 15             # ⚠ 1 点は 20Hz で揺れ (route ed は 0.08-0.38)、1 フレーム割ると PLN-3 の 1.5s がリセットされる
                             #   = ed は救えない。区間の最大 (1.0-3.9s 先) で見ると揺れは消えるが、赤のうちに遠い側が上がって
                             #   赤の候補が 17-29 回に増える (20Hz 評価) ので不採用
PLAN_GO_MAX_V = 3.0          # [m/s] ~11km/h 未満 (停止・発進直後) だけ
PLAN_GO_ACCEL = 0.5          # [m/s^2] 発進の加速度の下限 (穏やかに)

# GS450h PLN-11c (10-20): lead なしで e2e が減速を出すときも、止まるつもりでなければ PLN-5 の A_CRUISE_MIN (PLN-12 で -0.3、
# 制動灯側に入りにくい深さ) で止める。追従前は lead なしの減速が巡航候補だけだったので -0.5 で収まっていたが、PLN-9 で e2e の減速を
# そのまま候補に入れたため、lead なしの自主減速が強くなった (user 10-20「前はブレーキランプがつかない -0.5 までに制限してた」)。
# 例外 = 止まるつもり (action の止まれ / 計画速度が地平線内で E2E_STOP_PLAN_V を下回る = 信号・一時停止・飛び出し) と、
# 急な減速 (PLN-1_8 の門 E2E_ACCEL_PATH_GATE より深い)。⚠ 遠い赤信号への接近は、計画が止まりを描くまで A_CRUISE_MIN で減速する
E2E_STOP_PLAN_V = 1.0        # [m/s] modelV2.velocity (~10s 先まで) の最小がこれ未満 = モデルは止まるつもり

# GS450h PLN-14 (11-13, user 判断「実装する」): 停止車間のばらつきを減らす。上流は MPC を「計画上の速度」(v_desired_filter = 実速度へ
# 2.0s で寄せつつ自分の目標加速度を積分した値) から解く。GS は低速の減速で車の減速が指令より浅く (v 1-2 m/s で +0.3 m/s^2、
# carcontroller の PID は 0.1 前後のずれを埋めない)、計画速度が実速度より 0.24 m/s 低いまま止まりに行くので、その停止での車の効き具合と
# 接近速度で止まる位置が動く。減速を計画している間の低速だけ実速度へ速く寄せる = MPC が実際の速度から解く。
# 閉ループ sim (c4 /data/c4_probe/stop_sim.py = openpilot repo archive/probes/_stop_sim.py、現行コードの実走 105 停止を再現):
#   停止車間 p10-p90 の幅 1.27 -> 1.06m、坂 1° あたり 7.1 -> 3.8cm、車の効き具合との相関 -0.45 -> -0.13、減速の硬さ (jerk p90) 1.50 -> 1.46。
#   carcontroller の補正を強める案 (ki x4・積分の巻き戻し停止・feedforward) は止まる位置が 0.6-1.1m 遠くなるだけで幅は減らない。
# ⚠ これだけだと止まる位置が 0.75m 遠くなる。long_mpc の EXTRA_STOP_DISTANCE を 2.0 -> 1.0 にして今の位置 (p50 4.9 -> 4.7m) に合わせてある。
#   片方だけ戻さないこと。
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


def get_cruise_target(v_cruise, v_ego, personality=log.LongitudinalPersonality.standard, curvature=0.0, curve_offset=0.0,
                      a_min=A_CRUISE_MIN):
  """巡航候補の目標 (ジャーク制限の前)。a_min は上流 #39574 の形 (forceDecel のとき A_FORCE_DECEL_MIN。GS では A_CRUISE_MIN と同じ値)"""
  max_accel = get_max_accel(v_ego, personality)
  # カーブ中は総加速度 (前後 + 横) で抑える。横加速度は controlsState.curvature (舵角からオフセット補正済み) から
  a_total_max = np.interp(v_ego, _A_TOTAL_MAX_BP, _A_TOTAL_MAX_V)
  a_y = v_ego ** 2 * abs(curvature)
  max_accel = min(max_accel, float(np.sqrt(max(a_total_max ** 2 - a_y ** 2, 0.))))
  target = float(np.clip(v_cruise - v_ego, a_min, max_accel))
  # PLN-16: 上流のカーブ減速 (curve_offset = 0 .. -0.5) は目標に乗せる。カーブ減速で下げるのは A_CRUISE_MIN (-0.3) まで
  # (user 12-04「今と同じ -0.3」。上流は床なしで -0.5)。加速中なら加速が最大 0.5 弱まり、設定速度付近やカーブ中
  # (総加速度制限で上限 0) なら -0.3 で止まる。
  # ⚠ ジャーク制限の後 (min の候補にする所) で足さないこと。PLN-9 は lead / e2e が min を取るたびに巡航候補を今の指令から
  #   立ち上げ直すので、そこへ -0.5 を足すと巡航候補が毎回指令の 0.5 下に現れて min を奪い返す = 指令が鋸歯になる
  #   (新旧の planner を同じ入力で回して確認: 先行車追従 +0.2 で 1 フレームに 0.45 落ちる繰り返し)。SCC Vision の鋸歯と同じ形
  return min(target, max(target + curve_offset, A_CRUISE_MIN))


def get_cruise_accel(v_cruise, v_ego, a_cruise_prev, a_target_prev, dt, personality=log.LongitudinalPersonality.standard, curvature=0.0,
                     curve_offset=0.0, a_min=A_CRUISE_MIN):
  # GS の巡航候補は旧版テーブル + ジャーク制限 (PLN-9)。上流 #39266 の 1 秒フィルタ (smooth_value) は GS では入れず、上流も #39589 (12-05) で外した。
  # 下限の a_target_prev (上流 #39127 = 設定速度を下げたときの遅れ取り) は上流どおり。GS は呼び出し側で a_cruise_prev を今の指令に
  # 寄せている (下の PLN-9) ので、SCC / SLA が指令を書き換えない限り値は今までと変わらない
  target_accel = get_cruise_target(v_cruise, v_ego, personality, curvature, curve_offset, a_min)
  j_cruise = np.interp(v_ego, J_CRUISE_BP, J_CRUISE_VALS)
  target_accel = float(np.clip(target_accel, min(a_cruise_prev, a_target_prev) - j_cruise * dt, a_cruise_prev + j_cruise * dt))

  return target_accel


def get_v_desired_rc(v_ego, a_target_prev):
  """PLN-14: 計画速度 (MPC の初期速度) を実速度へ寄せる時定数 [s]。"""
  if a_target_prev >= 0.0:
    return V_DESIRED_RC
  return float(np.interp(v_ego, V_DESIRED_RC_DECEL_BP, [V_DESIRED_RC_DECEL, V_DESIRED_RC]))


def e2e_wants_decel(v_ego, e2e_accel, e2e_should_stop, plan_v):
  """PLN-9: e2e を min の候補に入れるか (= モデルが減速・停止したい場面か)。"""
  if e2e_should_stop or e2e_accel < E2E_DECEL_GATE:
    return True
  if v_ego < E2E_LOW_V:
    # 低速: 計画が加速を描いているときだけ外す (止まれは上で拾う = 止まれが立っている間は外れない)
    return not (len(plan_v) > PLAN_GO_IDX and plan_v[PLAN_GO_IDX] > v_ego + E2E_LOW_GO_MARGIN)
  if len(plan_v) >= E2E_SLOWDOWN_N:
    return float(np.min(np.array(plan_v)[:E2E_SLOWDOWN_N])) < E2E_SLOWDOWN_FRAC * v_ego
  return True  # 計画が読めないときは上流どおり (安全側)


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

    self.v_desired_filter = FirstOrderFilter(init_v, V_DESIRED_RC, self.dt)
    self.e2e_path_accel = FirstOrderFilter(0.0, E2E_ACCEL_PATH_RC, self.dt)  # PLN-1_8
    self.e2e_gate_timer = 0.0  # PLN-9: e2e を候補に入れ続ける残り時間 [s]
    self.last_plan_source = LongitudinalPlanSource.cruise  # PLN-9: 前回 min を取った候補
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

    # Prevent divergence, smooth in current v_ego
    # PLN-14: 減速を計画している間の低速は実速度へ速く寄せる (self.output_a_target はここでは前回の目標)
    self.v_desired_filter.update_alpha(get_v_desired_rc(v_ego, self.output_a_target))
    self.v_desired_filter.x = max(0.0, self.v_desired_filter.update(v_ego))

    # No change cost when user is controlling the speed, or when standstill
    prev_accel_constraint = not (reset_state or sm['carState'].standstill)

    # Get new v_cruise and a_target from Smart Cruise Control and Speed Limit Assist
    prev_output_a_target = self.output_a_target  # the cruise law's lower bound, before update_targets reseeds it
    v_cruise, self.output_a_target = LongitudinalPlannerSP.update_targets(self, sm, self.v_desired_filter.x, self.output_a_target, v_cruise)

    self.mpc.set_weights(prev_accel_constraint, personality=personality)
    if self.CP.openpilotLongitudinalControl:
      self.mpc.set_cur_state(self.v_desired_filter.x, self.output_a_target)
      self.mpc.update(sm['modelV2'], sm['radarState'], personality=personality)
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
    # GS450h PLN-16 (12-04 user 判断「SCC Vision でなく上流のカーブ減速を使う・深さは今と同じ -0.3」): 上流 #39307 のカーブ減速
    # (6 秒先までに横 2.8 m/s^2 を超える予測で最大 -0.5、0.5 m/s^3 で出入り) は e2e でなく巡航候補の目標に乗せる (get_cruise_target)。
    # 上流の式どおり e2e に足すと下の門と噛み合わない (12-04 追従時に新旧の planner を同じ入力で回して確認):
    #   - lead なし: 足した値が E2E_ACCEL_PATH_GATE を割ると PLN-11c の床が外れ、-0.3 から -2.0 へ 1 フレームで落ちる
    #   - lead あり: PLN-9 の門が開き、普段は候補に無い e2e (弱い加速 - 0.5) が min を取って指令が 1.0 前後落ちる
    # ⚠ SCC Vision が ON の間は LongitudinalPlannerSP._update_curve_speed が NoCurveSpeed に差し替えるので 0 のまま
    #   (= カーブは SCC Vision が受け持つ)。どちらを使うかは c4 の設定で切り替える。
    #   12-06: SCC Vision の GS 調整 (PLN-6、進入減速の床と曲率別の横 G 上限) は外して上流と同一に戻した (c4 は 12-04 から OFF)。
    #   ON に戻すと上流そのままの SCC Vision になる。GS 調整が要るなら 6748ed8653 の vision_controller.py から戻す
    curve_offset = self.curve_speed.update(sm['modelV2'], sm['vehicleParameters'].roll)
    output_a_target_e2e = sm['modelV2'].action.desiredAcceleration
    output_should_stop_e2e = sm['modelV2'].action.shouldStop

    # PLN-1_8: action ヘッドの飽和を、同じモデルの経路で補う。⚠ 門が閉じている間もフィルタは
    # 回す (開いた瞬間に古い値を出さないため)。shouldStop はモデルの判断のまま触らない。
    # ⚠ capnp のリストは直接スライスしない。この repo の作法は np.array() 経由
    #   (sunnypilot/.../vision_controller.py と同じ)。
    # ⚠ 10-19 追従: accel_boost より前に置く (boost は補正後の e2e 候補に乗る)。
    accel_path = sm['modelV2'].acceleration.x
    if len(accel_path) >= E2E_ACCEL_PATH_N:
      path_accel = float(np.min(np.array(accel_path)[:E2E_ACCEL_PATH_N]))
      self.e2e_path_accel.update(float(np.clip(path_accel, ACCEL_MIN, ACCEL_MAX)))
      if output_a_target_e2e < E2E_ACCEL_PATH_GATE:
        output_a_target_e2e = max(min(output_a_target_e2e, self.e2e_path_accel.x), E2E_ACCEL_PATH_FLOOR)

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

    # PLN-11c: lead なしで止まるつもりのない e2e 減速は A_CRUISE_MIN (-0.3、制動灯側に入りにくい深さ) まで
    if (not sm['radarState'].leadOne.present and not output_should_stop_e2e and output_a_target_e2e > E2E_ACCEL_PATH_GATE
            and len(plan_v) and float(np.min(np.array(plan_v))) > E2E_STOP_PLAN_V):
      output_a_target_e2e = max(output_a_target_e2e, A_CRUISE_MIN)

    # PLN-9: e2e は減速・停止したい場面だけ min の候補にする (上流は常に候補)。判定は boost を足す前のモデルの値で
    if e2e_wants_decel(v_ego, output_a_target_e2e, output_should_stop_e2e, sm['modelV2'].velocity.x):
      self.e2e_gate_timer = E2E_GATE_HOLD
    else:
      self.e2e_gate_timer = max(self.e2e_gate_timer - self.dt, 0.0)
    use_e2e = self.e2e_gate_timer > 0.0

    # PLN-9: 巡航候補は前回 min を取っていなかったなら今の指令から立ち上げる (e2e -> 巡航の切替で指令が跳ねないように)。
    # ⚠ self.mpc.source は上の mpc.update() で上書きされるので、前回の選択は self.last_plan_source で持つ
    a_cruise_prev = self.a_cruise if self.last_plan_source == LongitudinalPlanSource.cruise else min(self.a_cruise, a_prev)
    # 上流 #39589 (12-05、user 12-09「入れて配る」): 巡航候補は実速度でなく計画速度 (v_desired_filter.x) から計算する。
    # 上流の説明は「設定速度付近の行き過ぎと振動を直す、ハイブリッドのトヨタの回転数は普通のまま」。
    # GS は加速上限のテーブルとカーブの総加速度制限も同じ速度で引く。止まれの判定 (下の PLN-11a) は実速度のまま
    self.a_cruise = get_cruise_accel(v_cruise, self.v_desired_filter.x, a_cruise_prev, prev_output_a_target, self.dt,
                                     personality, sm['controlsState'].curvature, curve_offset, a_cruise_min)
    # PLN-11a: 止まれは立ち上げ前の目標で判定する。停止中は指令 (e2e の止まれ) から立ち上げるので self.a_cruise も
    # 0.1 未満にいて、PLN-10 が止まれを外しても巡航候補が止まれを出し続け、PLN-3 の 1.5s の始まりが遅れていた
    # (user 10-20「lead なし発車の反応が前より遅い」)。上流の巡航候補は停止中も上限にいるので止まれを出さない。
    # forceDecel (v_cruise = 0) では目標が ~0 になり、今までどおり止まれを出す。PLN-16 のカーブ減速はここには入れない
    cruise_should_stop = should_stop(v_ego, get_cruise_target(v_cruise, v_ego, personality, sm['controlsState'].curvature))

    # 12-04 追従: 上流の加速ブースト (personality 別。計画が今の速度より先へ行くほど最大 +0.3 と加速の 2 割増し) は e2e 候補に乗る。
    # GS では e2e が候補に入る場面 (減速・停止と 18km/h 未満) でしか効かない。
    # ⚠ モデルが止まれ (action.shouldStop) と言っている間は乗せない。12-03 まで c4 で ON だった旧 sunnypilot ブーストと同じ条件。
    #   PLN-10 がモデルの止まれを外して出るときは、これで PLAN_GO_ACCEL (穏やかに 0.5) のままになる (PLN-10 は赤での誤発進を
    #   承知で入れた機能なので、そのときの強さは決めた値にしておく)。
    #   旧ブーストと違う点 (新旧を同じ入力で回した実測、未調整): 旧は 1 m/s 未満では乗せず 2 m/s で全量だったが、上流の新ブーストは
    #   止まっていても乗る = モデルが止まれを下ろしている発進は 0.5 でなく最大 0.9 で出る (3 m/s 到達が旧より 0.4-1.2 秒早い)。
    #   モデルが止まれに転じると 1 フレームでブースト分 (最大 0.4) が抜ける (旧は 0.03 ずつ絞っていた)
    # ⚠ 非有限は捨てて作り直す。modelV2.position が NaN / inf のフレームを 1 枚食うと上流のフィルタは固着する:
    #   NaN なら以後 e2e 候補が min から黙って外れ (e2e の減速が効かなくなる)、+inf なら戻り値は有限のままブースト最大が乗り続ける。
    #   ⇒ 戻り値だけでなくフィルタの中身も見る
    # ⚠ PLN-16: ブーストにはカーブ減速を渡さない (0.0)。上流は渡してカーブ減速中のブーストを切るが、GS の e2e 候補は減速・停止と
    #   18km/h 未満だけなので、渡すと発進直後の右左折 (予測横 2.8 超えは 20km/h 未満でも立つ) でブースト分が 1 フレームで抜ける
    boosted_a_target_e2e = self.accel_boost.update(sm, output_a_target_e2e, 0.0)
    if not np.all(np.isfinite([boosted_a_target_e2e, self.accel_boost.plan_ahead_filter.x, self.accel_boost.bias_filter.x])):
      self.accel_boost.reset()
    elif not sm['modelV2'].action.shouldStop:
      output_a_target_e2e = boosted_a_target_e2e

    candidates = [(output_a_target_mpc, self.mpc.source, output_should_stop_mpc),
                  (self.a_cruise, LongitudinalPlanSource.cruise, cruise_should_stop)]
    if use_e2e:
      candidates.append((output_a_target_e2e, LongitudinalPlanSource.e2e, output_should_stop_e2e))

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
