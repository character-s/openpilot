"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""
from collections import deque
import math
import numpy as np

from opendbc.car.lateral import FRICTION_THRESHOLD, get_friction
from opendbc.sunnypilot.car.interfaces import LatControlInputs
from opendbc.sunnypilot.car.lateral_ext import get_friction as get_friction_in_torque_space
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.common.params import Params
from openpilot.selfdrive.modeld.constants import ModelConstants
from openpilot.sunnypilot.selfdrive.controls.lib.latcontrol_torque_ext_base import sign
from openpilot.sunnypilot.selfdrive.controls.lib.latcontrol_torque_jerk_aware import LatControlTorqueJerkAware
from openpilot.sunnypilot.selfdrive.controls.lib.nnlc.helpers import MOCK_MODEL_PATH
from openpilot.sunnypilot.selfdrive.controls.lib.nnlc.model import NNTorqueModel

LOW_SPEED_X = [0, 10, 20, 30]
LOW_SPEED_Y = [12, 3, 1, 0]

# GS450h settled FF trim: 持続カーブでは車側のゲインが上がり、定常で fulfill (実際の横 G / 目標) が育つ (小 |la| で過剰・大 |la| で
# 不足 = 固定 % では駄目)。入り (turn-in) は無補正のまま、同符号のカーブが続いたときだけ FF を補正する。
# trim = 1 - 1/fulfill (正 = FF を減らす / 負 = 増やす)、|trim| は 8% まで。
# ⚠ JSON 側で一様に絞る v6shrink とは二重に効くので併用しない (model は v5f のまま使う)。
# 表と窓の根拠 (道具 = archive/probes/_lat_postdrive.py §8c / §8f、_lane_analysis.py --only=drift。導出の数字は d4599605d7 までのこのコメント):
# - ランプ [0.5, 1.5] 秒 (09-20 に [1.0, 2.5] から)。旧値では効き 100% の滞在が 0-6% で、表が滞在時間の 98% に届いていなかった。
#   ⚠ [0.3, 1.0] まで詰めない: 入りへの干渉が倍になる (>61km/h で +0.77% -> +1.81%)。入りの fulfill は今ちょうど (99.4-101.9%)。
#   ⚠ [0.0, 0.3] は全体が足りない側へ行き過ぎる (fulfill 98.1%)。
# - 25 / 43km/h の行 (09-20): 実測は全セル足りない側 (gain < 1) なので「絞る」値を 0 にした (旧表は 16D 期の測定で向きが逆だった)。
#   ⚠ 実測どおり「増やす」側には振っていない: 低中速を持ち上げると overshoot が <29km/h +9.5% / 29-61km/h +20.8% 悪化する。
# - 43km/h の 0.85 / 1.25 に +1% (09-22、user 体感「イン食いが多い」): 閉ループの平衡点が車線中心よりイン側 (幅 3.1-3.3m で +0.14m、
#   R125-250 が最悪で 0.21m)。走るうちに寄るのでなく最初から寄った位置で安定する。trim が入っている 72km/h 行だけ寄りにくい。
#   ⚠ fulfill の再フィット (43km/h は足りない = 増やせ) とは逆向き。イン食いと定常 fulfill (29-61km/h で 97.1% から) を並べて見る。
# - 72km/h の行 (09-20): 実測に合わせて弱めた。|la| 2.0 は n が薄いので旧値のまま。
# ⚠ 急カーブ (|la| >= 1.5) の不足は FF でなくモデル側 (09-20 に切り分け済み)。ここを増やしても直らない。
# 12-07: モデルが FTMV1.1 に替わっても外せない (61km/h 超は補正込みで定常 fulfill 109-111%、外すと 113% 前後 = 補正の相手は車側)。
SETTLED_LA_MIN = 0.5           # これ未満は「カーブ中」と見なさない
SETTLED_RAMP_X = [0.5, 1.5]    # 同符号カーブの継続時間 [s] (09-20: [1.0, 2.5] から短縮)
SETTLED_RAMP_Y = [0.0, 1.0]    # 補正の効き (0 = 無補正)

SETTLED_TRIM_LA = [0.6, 0.85, 1.25, 2.0]      # |desired la| の代表点
SETTLED_TRIM_V = [7.0, 12.0, 20.0]            # vEgo [m/s] の代表点 (25 / 43 / 72 km/h)
SETTLED_TRIM_TBL = [
    # 実測 gain (09-20, ramp=0) を併記。正 = 絞る / 負 = 増やす。
    [0.000, 0.000, 0.000, -0.080],            # 25km/h  実測 g=0.960/0.967/0.882/0.879 (全部 1 未満 = 絞らない)
    [0.000, 0.010, 0.010, -0.034],            # 43km/h  09-22: 0.85/1.25 に +1.0% (イン食い。上の 09-22 の項)
    [0.025, 0.044, 0.036,  0.029],            # 72km/h  実測 g=1.026/1.046/1.037/(n不足で据え置き)
]


# At a given roll, if pitch magnitude increases, the
# gravitational acceleration component starts pointing
# in the longitudinal direction, decreasing the lateral
# acceleration component. Here we do the same thing
# to the roll value itself, then passed to nnff.
def roll_pitch_adjust(roll, pitch):
  return roll * math.cos(pitch)


class NeuralNetworkLateralControl(LatControlTorqueJerkAware):
  def __init__(self, lac_torque, CP, CP_SP, CI):
    super().__init__(lac_torque, CP, CP_SP, CI)
    self.params = Params()
    self.enabled = self.params.get_bool("NeuralNetworkLateralControl")
    model_path = CP_SP.neuralNetworkLateralControl.model.path
    self.has_nn_model = model_path not in (MOCK_MODEL_PATH, '')

    # NN model takes current v_ego, lateral_accel, lat accel/jerk error, roll, and past/future/planned data
    # of lat accel and roll
    # Past value is computed using previous desired lat accel and observed roll
    self.model = NNTorqueModel(model_path) if self.has_nn_model else None

    self.pitch = FirstOrderFilter(0.0, 0.5, 0.01)
    self.pitch_last = 0.0

    # setup future time offsets
    self.future_times = [0.3, 0.6, 1.0, 1.5] # seconds in the future
    self.nn_future_times = [i + self.desired_lat_jerk_time for i in self.future_times]

    # setup past time offsets
    self.past_times = [-0.3, -0.2, -0.1]
    history_check_frames = [int(abs(i)*100) for i in self.past_times]
    self.history_frame_offsets = [history_check_frames[0] - i for i in history_check_frames]
    self.lateral_accel_desired_deque = deque(maxlen=history_check_frames[0])
    self.roll_deque = deque(maxlen=history_check_frames[0])
    self.error_deque = deque(maxlen=history_check_frames[0])
    self.past_future_len = len(self.past_times) + len(self.nn_future_times)

    # settled FF trim の状態 (同符号カーブの継続時間と符号)
    self._settled_time = 0.0
    self._settled_sign = 0.0

  @property
  def _nnlc_enabled(self):
    return self.enabled and self.model_valid and self.has_nn_model

  @property
  def output_pid(self):
    """NNL-8: 出力を実際に作った PID (NNLC 無効時は None = base 側)。

    PID を base と分けたので、latcontrol_torque.py の p/i/d/f logging はこちらを見る必要がある。
    """
    return self._pid if self._nnlc_enabled else None

  def update_limits(self):
    super().update_limits()
    if not self._nnlc_enabled:
      return

    self._pid.set_limits(self.lac_torque.steer_max, -self.lac_torque.steer_max)

  def update_lateral_lag(self, lag):
    super().update_lateral_lag(lag)
    self.nn_future_times = [t + self.desired_lat_jerk_time for t in self.future_times]

  def update_feedforward_torque_space(self, CS):
    torque_from_setpoint = self.torque_from_lateral_accel_in_torque_space(LatControlInputs(self._setpoint, self._roll_compensation, CS.vEgo, CS.aEgo),
                                                                          self.torque_params, gravity_adjusted=False)
    torque_from_measurement = self.torque_from_lateral_accel_in_torque_space(LatControlInputs(self._measurement, self._roll_compensation, CS.vEgo, CS.aEgo),
                                                                             self.torque_params, gravity_adjusted=False)
    self._pid_log.error = float(torque_from_setpoint - torque_from_measurement)
    self._ff = self.torque_from_lateral_accel_in_torque_space(LatControlInputs(self._gravity_adjusted_lateral_accel, self._roll_compensation,
                                                                               CS.vEgo, CS.aEgo), self.torque_params, gravity_adjusted=True)
    self._ff += get_friction_in_torque_space(self._desired_lateral_accel - self._actual_lateral_accel, self._lateral_accel_deadzone,
                                             FRICTION_THRESHOLD, self.torque_params)

  def update_output_torque(self, CS):
    self.update_limits()  # Stage 1 (A): set PID limits right before PID.update
    super().update_output_torque(CS)

  def update_neural_network_feedforward(self, CS, params, calibrated_pose) -> None:
    if not self._nnlc_enabled or self.model is None or self.model_v2 is None:
      return

    self.update_feedforward_torque_space(CS)

    low_speed_factor = float(np.interp(CS.vEgo, LOW_SPEED_X, LOW_SPEED_Y)) ** 2
    self._setpoint = self._desired_lateral_accel + low_speed_factor * self._desired_curvature
    self._measurement = self._actual_lateral_accel + low_speed_factor * self._actual_curvature

    # update past data
    roll = params.roll
    if calibrated_pose is not None:
      pitch = self.pitch.update(calibrated_pose.orientation.pitch)
      roll = roll_pitch_adjust(roll, pitch)
      self.pitch_last = pitch
    self.roll_deque.append(roll)
    self.lateral_accel_desired_deque.append(self._desired_lateral_accel)

    # prepare past and future values
    # adjust future times to account for longitudinal acceleration
    adjusted_future_times = [t + 0.5 * CS.aEgo * (t / max(CS.vEgo, 1.0)) for t in self.nn_future_times]
    past_rolls = [self.roll_deque[min(len(self.roll_deque) - 1, i)] for i in self.history_frame_offsets]
    future_rolls = [roll_pitch_adjust(np.interp(t, ModelConstants.T_IDXS, self.model_v2.orientation.x) + roll,
                                      np.interp(t, ModelConstants.T_IDXS, self.model_v2.orientation.y) + self.pitch_last) for t in
                    adjusted_future_times]
    past_lateral_accels_desired = [self.lateral_accel_desired_deque[min(len(self.lateral_accel_desired_deque) - 1, i)]
                                   for i in self.history_frame_offsets]
    future_planned_lateral_accels = [np.interp(t, ModelConstants.T_IDXS, self.model_v2.acceleration.y) for t in
                                     adjusted_future_times]

    # compute NNFF error response
    nnff_setpoint_input = [CS.vEgo, self._setpoint, self.lateral_jerk_setpoint, roll] \
                          + [self._setpoint] * self.past_future_len \
                          + past_rolls + future_rolls
    # past lateral accel error shouldn't count, so use past desired like the setpoint input
    nnff_measurement_input = [CS.vEgo, self._measurement, self.lateral_jerk_measurement, roll] \
                             + [self._measurement] * self.past_future_len \
                             + past_rolls + future_rolls
    torque_from_setpoint = self.model.evaluate(nnff_setpoint_input)
    torque_from_measurement = self.model.evaluate(nnff_measurement_input)
    self._pid_log.error = torque_from_setpoint - torque_from_measurement

    # The "pure" NNLC error response can be too weak for cars whose models were trained
    # with a lack of high-magnitude lateral acceleration data, for which the NNLC model
    # torque response flattens out at high lateral accelerations.
    # This workaround blends in a guaranteed stronger error response only when the
    # desired lateral acceleration is high enough to warrant it, by using the lateral acceleration
    # error as the input to the NNLC model. This is not ideal, and potentially degrades the NNLC
    # accuracy for cars that don't have this issue, but it's necessary until a better NNLC model
    # structure is used that doesn't create this issue when high-magnitude data is missing.
    error_blend_factor = float(np.interp(abs(self._desired_lateral_accel), [1.0, 2.0], [0.0, 1.0]))
    if error_blend_factor > 0.0:  # blend in stronger error response when in high lat accel
      # NNFF inputs 5+ are optional, and if left out are replaced with 0.0 inside the NNFF class
      nnff_error_input = [CS.vEgo, self._setpoint - self._measurement, self.lateral_jerk_setpoint - self.lateral_jerk_measurement, 0.0]
      torque_from_error = self.model.evaluate(nnff_error_input)
      if sign(self._pid_log.error) == sign(torque_from_error) and abs(self._pid_log.error) < abs(torque_from_error):
        self._pid_log.error = self._pid_log.error * (1.0 - error_blend_factor) + torque_from_error * error_blend_factor

    # compute feedforward (same as nn setpoint output)
    friction_input = self.update_friction_input(self._setpoint, self._measurement)
    nn_input = [CS.vEgo, self._desired_lateral_accel, friction_input, roll] \
               + past_lateral_accels_desired + future_planned_lateral_accels \
               + past_rolls + future_rolls
    self._ff = self.model.evaluate(nn_input)

    # settled (定常) 区間だけ FF を絞る。入り (turn-in) は無補正なので切り込みは落ちない。
    la = self._desired_lateral_accel
    if abs(la) > SETTLED_LA_MIN and (self._settled_sign == 0.0 or sign(la) == self._settled_sign):
      self._settled_sign = sign(la)
      self._settled_time += 0.01
    else:
      self._settled_time = 0.0
      self._settled_sign = 0.0
    # (v, |la|) の 2 段線形補間。格子点の間は連続に変化する。
    trim_rows = [float(np.interp(abs(la), SETTLED_TRIM_LA, row)) for row in SETTLED_TRIM_TBL]
    trim = float(np.interp(CS.vEgo, SETTLED_TRIM_V, trim_rows))
    self._ff *= 1.0 - trim * float(np.interp(self._settled_time, SETTLED_RAMP_X, SETTLED_RAMP_Y))

    # apply friction override for cars with low NN friction response
    if self.model.friction_override:
      self._pid_log.error += get_friction(friction_input, self._lateral_accel_deadzone, FRICTION_THRESHOLD, self.torque_params)

    self.update_output_torque(CS)
