import numpy as np
from opendbc.car.structs import car
from openpilot.common.params import Params
from openpilot.common.realtime import DT_CTRL
from openpilot.selfdrive.controls.lib.drive_helpers import CONTROL_N
from openpilot.common.pid import PIDController
from openpilot.selfdrive.modeld.constants import ModelConstants
from openpilot.selfdrive.controls.lib.resume_gate import ResumeGate  # GS450h PLN-3

CONTROL_N_T_IDX = ModelConstants.T_IDXS[:CONTROL_N]

LongCtrlState = car.CarControl.Actuators.LongControlState


def long_control_state_trans(CP_SP, active, long_control_state,
                             should_stop, brake_pressed, cruise_standstill,
                             resume_ok=True):
  # Gas Interceptor
  cruise_standstill = cruise_standstill and not CP_SP.enableGasInterceptor

  starting_condition = (not should_stop and
                        not cruise_standstill and
                        not brake_pressed)

  if not active:
    long_control_state = LongCtrlState.off

  else:
    if long_control_state == LongCtrlState.off:
      if not starting_condition:
        long_control_state = LongCtrlState.stopping
      else:
        long_control_state = LongCtrlState.pid

    elif long_control_state == LongCtrlState.stopping:
      if starting_condition and resume_ok:  # PLN-3
        long_control_state = LongCtrlState.pid

    elif long_control_state == LongCtrlState.pid:
      if should_stop:
        long_control_state = LongCtrlState.stopping

  return long_control_state

class LongControl:
  def __init__(self, CP, CP_SP, params=None):
    self.CP = CP
    self.CP_SP = CP_SP
    self.long_control_state = LongCtrlState.off
    self.pid = PIDController(0.0, (CP.longitudinalTuning.kiBP, CP.longitudinalTuning.kiV),
                             rate=1 / DT_CTRL)
    self.last_output_accel = 0.0
    # GS450h PLN-3: 発進の門 (判定と経緯は resume_gate.py)。params はテストと確認ツールが差し替える
    self.resume_gate = ResumeGate(DT_CTRL, CP.deprecated.vEgoStarting, params or Params())

  def reset(self):
    self.pid.reset()

  def update(self, active, CS, a_target, should_stop, accel_limits, has_lead=False):
    """Update longitudinal control. This updates the state machine and runs a PID loop"""
    self.pid.neg_limit = accel_limits[0]
    self.pid.pos_limit = accel_limits[1]

    resume_ok = self.resume_gate.update(should_stop, has_lead, CS.vEgo)  # GS450h PLN-3
    self.long_control_state = long_control_state_trans(self.CP_SP, active, self.long_control_state,
                                                       should_stop, CS.brakePressed,
                                                       CS.cruiseState.standstill,
                                                       resume_ok=resume_ok)
    if self.long_control_state == LongCtrlState.off:
      self.reset()
      output_accel = 0.

    elif self.long_control_state == LongCtrlState.stopping:
      output_accel = self.last_output_accel
      if output_accel > self.CP.stopAccel:
        output_accel = min(output_accel, 0.0)
        # GS450h: 止まっていれば保持力まで速く (5.0)、動いている間は穏やかに (0.15) 深める。上流は一律 1.0。
        # - 停止中 (07-07): 0.2 だと stopAccel -2.0 まで 10 秒かかり creep で車が動く。5.0 なら 0.4 秒
        # - 走行中 (10-19 user 判断): 1.0 は止まる瞬間に指令が -0.96 まで深まってカックンとなる。0.3 は -0.61 付近で、
        #   代わりに中央値で +3cm / +0.2 秒 (7 走行 54 停止、_e2e_accel_ceiling.py --ramp)
        # - 走行中 (12-14 user 判断「距離は取れているのでもっとスムーズに」): 0.3 -> 0.15。9 走行 127 停止の試算で
        #   止まる瞬間の指令 -0.68 -> -0.59 (p10 -0.75 -> -0.67)、代わりに +1cm / +0.06 秒 (突入は 0.39 m/s・指令 -0.49 が中央値)
        decel_rate = 5.0 if CS.standstill else 0.15
        output_accel -= decel_rate * DT_CTRL  # m/s^2/s while trying to stop
      self.reset()

    else:  # LongCtrlState.pid
      error = a_target - CS.aEgo
      output_accel = self.pid.update(error, speed=CS.vEgo,
                                     feedforward=a_target)

    self.last_output_accel = np.clip(output_accel, accel_limits[0], accel_limits[1])
    return self.last_output_accel
