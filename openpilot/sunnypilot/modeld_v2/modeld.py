#!/usr/bin/env python3
"""
Copyright (c) 2021-, Haibin Wen, sunnypilot, and a number of other contributors.

This file is part of sunnypilot and is licensed under the MIT License.
See the LICENSE.md file in the root directory for more details.
"""

from collections import deque
from collections.abc import Callable
from functools import partial
import gc
import os
import sys
import traceback
os.environ['GMMU'] = '0'
from tinygrad.device import Device
import numpy as np
import threading
import time
from setproctitle import setproctitle

import openpilot.cereal.messaging as messaging
from openpilot.common.hardware import COMMA_HARDWARE
from openpilot.selfdrive.modeld.helpers import chestnut_present, wait_for_chestnut, reset_chestnut, save_dmesg_snapshot, capture_stdio, save_stdio_snapshot
from openpilot.selfdrive.modeld.helpers import save_chestnut_snapshot
from openpilot.cereal import log
from opendbc.car.structs import car
from openpilot.cereal.services import SERVICE_LIST
from openpilot.cereal.messaging import PubMaster, SubMaster
from openpilot.cereal.visionipc import VisionStreamType
from msgq.visionipc import VisionIpcClient, VisionBuf
from opendbc.car.car_helpers import get_demo_car_params
from openpilot.common.swaglog import cloudlog
from openpilot.common.params import Params
from openpilot.common.hardware.usb import cable_connected
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.common.realtime import config_realtime_process, DT_MDL
from openpilot.common.transformations.camera import DEVICE_CAMERAS
from openpilot.common.transformations.model import get_warp_matrix
from openpilot.selfdrive.controls.lib.desire_helper import DesireHelper
from openpilot.selfdrive.controls.lib.drive_helpers import get_accel_from_plan, smooth_value
from openpilot.selfdrive.modeld.modeld import ChestnutGpuState

from openpilot.sunnypilot.modeld_v2.fill_model_msg import fill_model_msg, fill_pose_msg, PublishState, get_curvature_from_output
from openpilot.sunnypilot.modeld_v2.parse_model_outputs import Parser
from openpilot.sunnypilot.modeld_v2.blendful import Blendful
from openpilot.sunnypilot.modeld_v2.constants import ModelConstants, Plan
from openpilot.sunnypilot.modeld_v2.meta_helper import load_meta_constants
from openpilot.sunnypilot.modeld_v2.camera_offset_helper import CameraOffsetHelper
from openpilot.sunnypilot.modeld_v2.chestnut_power_limit import apply_power_limit, get_power_limit
from openpilot.sunnypilot.modeld_v2.chestnut_selfheal import (is_self_locked, note_load_failure,
                                                              note_load_success, request_reboot)
from openpilot.sunnypilot.modeld_v2.light_frame import get_light_warp_matrix
from openpilot.sunnypilot.livedelay.helpers import get_lat_delay
from openpilot.sunnypilot.modeld_v2.modeld_base import ModelStateBase
from openpilot.sunnypilot.modeld_v2.helpers import load_model
from openpilot.sunnypilot.modeld_v2.frame_fusion import fused_with_warp
from openpilot.sunnypilot.modeld_v2.model_adapters import get_model_adapter
from openpilot.sunnypilot.models.helpers import get_active_bundle
from openpilot.sunnypilot.selfdrive.controls.lib.relc import RoadEdgeLaneChangeController

PROCESS_NAME = "openpilot.selfdrive.modeld.modeld_tinygrad"
BIG_MODEL_TIMEOUT = 150  # GS450h: chestnut cold load is ~80s, upstream's 60s always timed out

# GS450h: cap on the bundle's "long" override (first-order lag on desiredAcceleration, see smooth_value).
# TT ships .3 = alpha 0.154/frame, which dominates the onset on a car whose actuator delay is .05 ("soft pedal").
# 0.15 reaches 49% in 0.1s / 74% in 0.2s (vs 28%/49% at .3) with less surge-on-noise risk than 0.1.
# ⚠ cap, not a fixed value. ⚠ long_delay already adds LONG_SMOOTH_SECONDS - do not compensate twice.
LONG_SMOOTH_SECONDS_MAX = 0.15

# GS450h: tinygrad takes /tmp/am_usb:*.lock with LOCK_EX|LOCK_NB; the only other taker is a previous
# modeld instance still exiting, so a short retry loop is the fix (see _load_with_retry).
EGPU_LOAD_ATTEMPTS = 5  # total attempts, not retries
# GS450h (11-21 Fable review): 非有限の出力は 1 フレーム捨てて走り続けるが、連続したら自分で落ちる。
# 上限が無いと、GPU 側の状態が壊れて毎フレーム NaN になったとき modeld は生きたまま何も publish しなくなる
# (manager からは正常に見えるので再起動されない)。落ちれば restart_on_crash が big を取り直す。
NONFINITE_MAX_FRAMES = 10  # 20Hz で 0.5 秒
EGPU_LOCK_RETRY_WAIT = 3.0  # [s] between attempts (attempts x wait must stay well inside BIG_MODEL_TIMEOUT)


def _is_lock_contention(e: BaseException) -> bool:
  # the real error is nested inside an ExceptionGroup, so match on the rendered text
  return "Failed to acquire lock file" in repr(e)


def _egpu_lock_holder() -> str:
  """Who is holding the am_usb lock. Diagnosis only - never raises.

  ⚠ `fuser` は「ファイルを開いているプロセス」しか教えてくれない。tinygrad の `flock_acquire` は `os.open`
  してから flock するので、flock に失敗しても fd は開いたまま残る = 開いているだけと保持を区別できない。
  flock を実際に保持しているかは `/proc/locks` にしか出ないので、3 つを分けて出す:

    my_fds        自分が開いている lock ファイルの fd (漏れの数)
    flock_held_by flock を実際に保持している PID (me / other)
    fuser         開いているだけのプロセス一覧
  """
  import glob
  import subprocess
  try:
    locks = glob.glob("/tmp/am_usb:*.lock")
    if not locks:
      return "no lock file"
    me = os.getpid()
    parts = [f"pid={me}"]

    mine = []
    for fd in os.listdir(f"/proc/{me}/fd"):
      try:
        if "am_usb" in os.readlink(f"/proc/{me}/fd/{fd}"):
          mine.append(fd)
      except OSError:
        pass
    parts.append(f"my_fds={mine}")

    inodes = set()
    for path in locks:
      try:
        inodes.add(os.stat(path).st_ino)
      except OSError:
        pass
    held = []
    with open("/proc/locks") as f:
      for line in f:
        # 例: "1: FLOCK  ADVISORY  WRITE 1234 08:01:12345 0 EOF"
        # ⚠ "2: -> FLOCK ..." はロック待ちの行で保持者ではない (潰して読むと待っている自分を保持者と誤読する)。
        raw = line.split()
        waiting = len(raw) > 1 and raw[1] == "->"
        cols = (raw[:1] + raw[2:]) if waiting else raw
        if len(cols) < 6 or cols[1] != "FLOCK":
          continue
        ino = cols[5].rsplit(":", 1)[-1]
        if ino.isdigit() and int(ino) in inodes:
          # ⚠ PID だけだと後から誰か分からない (保持者が modeld とは限らない) ので comm を一緒に採る。
          try:
            with open(f"/proc/{cols[4]}/comm") as cf:
              comm = cf.read().strip()
          except OSError:
            comm = "gone"
          held.append(f"{cols[4]}({'me' if cols[4] == str(me) else 'other'}:{comm}:{'WAIT' if waiting else 'HELD'})")
    parts.append(f"flock_held_by={held or 'nobody'}")

    out = subprocess.run(["fuser", "-v"] + locks, capture_output=True, text=True, timeout=5)
    parts.append("fuser=" + (" ".join((out.stdout + out.stderr).split())[:150] or "nobody"))
    return " ".join(parts)
  except Exception:
    return "unknown"


def _load_with_retry(make_model, attempts: int = EGPU_LOAD_ATTEMPTS, wait: float = EGPU_LOCK_RETRY_WAIT):
  """Call make_model up to `attempts` times, retrying only on am_usb lock contention.

  Returns (model, error); model is None when every attempt failed.

  ⚠⚠ 返すのは 1 回目の例外。tinygrad は候補インターフェースを順に試し、1 つ目で am_usb ロックを取ったまま
  初期化に失敗すると 2 つ目以降が自分の残したロックとぶつかるので、最後の例外を返すと本当の失敗理由が
  毎回「ロック競合」に化ける。
  """
  first: Exception | None = None
  cloudlog.warning(f"eGPU load starting (lock holder before: {_egpu_lock_holder()})")
  for attempt in range(1, attempts + 1):
    try:
      return make_model(), None
    except Exception as e:  # an unhandled exception in the load thread would die silently
      if first is None:
        first = e
        # ⚠ ExceptionGroup は repr だと 1 行に潰れる (経路ごとの原因はサブ例外の traceback にしか無い) ので 1 回目だけ全部展開する。
        cloudlog.error("eGPU load attempt 1 failed:\n" + "".join(traceback.format_exception(e)))
      if not _is_lock_contention(e) or attempt == attempts:
        break
      cloudlog.warning(f"eGPU lock held (attempt {attempt}/{attempts}), retry in {wait}s (holder: {_egpu_lock_holder()})")
      time.sleep(wait)
  cloudlog.error(f"eGPU model load failed (lock holder: {_egpu_lock_holder()})")
  return None, first


def _pkl_exists(path):
  return os.path.exists(path)


def _find_driving_pkl(bundle):
  if (override := os.environ.get('COMBINED_MODEL_PKL')) and _pkl_exists(override):
    return override
  if bundle is None or not bundle.models:
    return None
  from openpilot.common.hardware.hw import Paths
  model_root = Paths.model_root()

  pkl_name = bundle.models[0].artifact.fileName
  pkl_path = os.path.join(model_root, pkl_name)
  if _pkl_exists(pkl_path):
    return pkl_path
  return None


class FrameMeta:
  frame_id: int = 0
  timestamp_sof: int = 0
  timestamp_eof: int = 0

  def __init__(self, vipc=None):
    if vipc is not None:
      self.frame_id, self.timestamp_sof, self.timestamp_eof = vipc.frame_id, vipc.timestamp_sof, vipc.timestamp_eof


# CLOCK_BOOTTIME は Linux 専用。PC で modeld を回しても落ちないよう MONOTONIC に逃がす (lat の値は実機でだけ意味がある)
CLOCK_BOOTTIME = getattr(time, 'CLOCK_BOOTTIME', time.CLOCK_MONOTONIC)


class FrameDropDiag:
  """GS450h PLN-15 診断: フレームが欠けた瞬間の直前数周の内訳を swaglog (event "modeld_frame_drop") に残す。

  欠けの出どころは 3 つあり、rlog だけでは区別できない (11-21 調査):
    a) model.run の中で止まる (exec 100-300ms のスパイク) → copy / enqueue / sync のどこで止まったか
    b) model.run の外で modeld が遅れる (前の周の post や loop が長い = GC・CPU 取り合い)
    c) カメラ側の遅れ (lat = 受信時刻 - eof が大きい / wide だけ遅れて `frames out of sync`)
  欠けた周か exec > 100ms の周だけ記録 (最大 1 回/秒) なので平常時の負担は perf_counter 数回だけ。
  exec は平常 28ms 前後 (11-21 route 150-157) なので 100ms を越えるのはスパイクだけ。

  列 (時間は ms):
    wait_main / wait_extra = 周の頭から main 受信まで / main 受信から extra 受信まで
    lat_* = 受信時刻 - そのフレームの eof (CLOCK_BOOTTIME)。sof_diff = main.sof - extra.sof
    copy / enqueue / cb = model.run の中の内訳。exec のうちこの 3 つ以外が GPU 待ち
    other = extra 受信から周の終わりまでのうち exec 以外 (sm.update・params 読み・warp・publish)
    loop = 前の周の頭からこの周の頭まで = **前の周の全長** (前の周の cloudlog も含む)
  skipped = 前回の event 以降に 1 秒制限で出さなかった回数。
  """
  FIELDS = ('fid_main', 'fid_extra', 'n_main', 'n_extra', 'wait_main', 'wait_extra', 'lat_main', 'lat_extra',
            'sof_diff', 'copy', 'enqueue', 'cb', 'exec', 'other', 'loop')

  def __init__(self, maxlen: int = 8):
    self.hist: deque = deque(maxlen=maxlen)
    self.last_log = 0.
    self.skipped = 0
    self.t_loop_prev = time.perf_counter()

  @staticmethod
  def _ms(s: float) -> float:
    return round(s * 1000, 1)

  def record(self, t_loop: float, t_main: float, t_extra: float, t_boot_main: int, t_boot_extra: int, n_main: int, n_extra: int,
             meta_main: FrameMeta, meta_extra: FrameMeta, stages: tuple[float, float, float], exec_s: float, t_end: float) -> None:
    ms = self._ms
    self.hist.append((meta_main.frame_id, meta_extra.frame_id, n_main, n_extra, ms(t_main - t_loop), ms(t_extra - t_main),
                      round((t_boot_main - meta_main.timestamp_eof) / 1e6, 1), round((t_boot_extra - meta_extra.timestamp_eof) / 1e6, 1),
                      round((meta_main.timestamp_sof - meta_extra.timestamp_sof) / 1e6, 1),
                      ms(stages[0]), ms(stages[1]), ms(stages[2]), ms(exec_s), ms(t_end - t_extra - exec_s), ms(t_loop - self.t_loop_prev)))
    self.t_loop_prev = t_loop

  def maybe_log(self, dropped: int, out_of_sync: bool, exec_s: float) -> None:
    if not (dropped > 0 or out_of_sync or exec_s > 0.1):
      return
    now = time.monotonic()
    if now - self.last_log < 1.:
      self.skipped += 1
      return
    self.last_log = now
    cloudlog.event("modeld_frame_drop", dropped=dropped, out_of_sync=out_of_sync, exec_ms=self._ms(exec_s),
                   skipped=self.skipped, fields=self.FIELDS, hist=list(self.hist))
    self.skipped = 0


class ModelState(ModelStateBase):
  inputs: dict[str, np.ndarray]
  prev_desire: np.ndarray

  def __init__(self, cam_w: int, cam_h: int, chestnut: bool = False):
    ModelStateBase.__init__(self)
    self.nonfinite_frames = 0  # 非有限の出力が何フレーム続いているか (NONFINITE_MAX_FRAMES)

    env_pkl = os.environ.get('COMBINED_MODEL_PKL')
    if env_pkl and os.path.exists(env_pkl):
      model_bundle = None
    else:
      model_bundle = get_active_bundle(chestnut=chestnut)
    self.generation = model_bundle.generation if model_bundle is not None else None
    overrides = {override.key: override.value for override in model_bundle.overrides} if model_bundle else {}

    self.LAT_SMOOTH_SECONDS = float(overrides.get('lat', ".0"))
    self.LONG_SMOOTH_SECONDS = min(float(overrides.get('long', ".0")), LONG_SMOOTH_SECONDS_MAX)
    self.MIN_LAT_CONTROL_SPEED = 0.3
    self.PLANPLUS_CONTROL: float = 1.0
    self.chestnut = chestnut

    pkl_path = _find_driving_pkl(model_bundle)
    assert pkl_path is not None, f"No driving pkl found for {'chestnut' if chestnut else 'small model'} — all models must be compiled with compile_modeld.py"
    self._init_combined(pkl_path, cam_w, cam_h, model_bundle)

  def _init_combined(self, pkl_path, cam_w, cam_h, bundle):
    cloudlog.warning(f"loading combined pkl: {pkl_path}")
    jits = load_model(pkl_path, extend=fused_with_warp(cam_w, cam_h, self.chestnut))

    metadata = jits['metadata']
    self.WARP_DEV = metadata.get('warp_dev', 'QCOM') if COMMA_HARDWARE else 'CPU'
    self.DEV = ('AMD' if self.chestnut else 'QCOM') if COMMA_HARDWARE else 'CPU'
    self.QUEUE_DEV = self.DEV
    self.adapter = get_model_adapter(jits, cam_w, cam_h, self.DEV, self.QUEUE_DEV, self.WARP_DEV, self.chestnut)
    self.vision_output_slices = self.adapter.vision_output_slices
    self.policy_output_slices = self.adapter.policy_output_slices
    self._policy_slices_list = self.adapter._policy_slices_list
    self._combined_model_type = self.adapter._combined_model_type
    self._vision_input_names = self.adapter._vision_input_names
    self.numpy_inputs = self.adapter.numpy_inputs
    self._policy_keys = self.adapter._policy_keys
    self._has_on_policy = self.adapter._has_on_policy
    self._desire_key = self.adapter._desire_key
    self._road_key = self.adapter._road_key
    self._wide_key = self.adapter._wide_key
    self.frame_buf_params = self.adapter.frame_buf_params

    is_20hz = bundle.is20hz if bundle else self._combined_model_type in ('split', 'multi_policy')
    if is_20hz:
      from openpilot.sunnypilot.models.split_model_constants import SplitModelConstants
      self.constants = SplitModelConstants()
    else:
      self.constants = ModelConstants()

    self.parser = Parser()
    self.prev_desire = np.zeros(self.constants.DESIRE_LEN, dtype=np.float32)

  def warmup(self) -> None:
    dummy_frames, transforms, dummy_inputs = self.adapter.get_dummy_inputs()
    self.run(dummy_frames, transforms, dummy_inputs)
    self.adapter.reset_warmup_buffers()
    self.prev_desire[:] = 0

  @property
  def mlsim(self) -> bool:
    return bool(self.generation is not None and self.generation >= 11)

  @property
  def vision_input_names(self) -> list[str]:
    return self._vision_input_names

  @property
  def desire_key(self) -> str:
    return self._desire_key

  def run(self, bufs: dict[str, VisionBuf], transforms: dict[str, np.ndarray],
          inputs: dict[str, np.ndarray],
          after_enqueue: Callable[[], None] | None = None) -> dict[str, np.ndarray] | None:
    t_run0 = time.perf_counter()
    self.adapter.copy_frames(bufs)
    t_copy = time.perf_counter()

    desire_key = self.desire_key
    inputs[desire_key][0] = 0
    (self.numpy_inputs[desire_key].flat if self.adapter.is_native else self.numpy_inputs[desire_key])[:] = \
      np.where(inputs[desire_key] - self.prev_desire > .99, inputs[desire_key], 0)
    self.prev_desire[:] = inputs[desire_key]

    for key in ('traffic_convention', 'lateral_control_params', 'action_t', 'speed_limit'):
      if key in self.numpy_inputs and key in inputs:
        self.numpy_inputs[key][:] = inputs[key]

    if self.adapter.is_native:
      for i, key in enumerate(self._vision_input_names):
        if key in transforms:
          self.numpy_inputs['tfm'][i] = transforms[key].reshape(3, 3)
      if 'light_tfm' in self.numpy_inputs and 'light' in transforms:
        self.numpy_inputs['light_tfm'][0] = transforms['light'].reshape(3, 3)
    else:
      self.numpy_inputs['tfm'][:, :] = transforms[self._road_key].reshape(3, 3)
      self.numpy_inputs['big_tfm'][:, :] = transforms[self._wide_key].reshape(3, 3)

    raw_outputs = self.adapter.run()
    t_enqueue = time.perf_counter()
    if self.chestnut and (err := Device[self.DEV].error_state.host.view(fmt='q')[0]):
      raise RuntimeError(f"chestnut failed with {err}")

    if after_enqueue is not None:
      after_enqueue()
    # GS450h PLN-15 診断: (copy, enqueue, after_enqueue)。残り = exec - 合計 が GPU 待ち (numpy) + parse
    self.run_stages = (t_copy - t_run0, t_enqueue - t_copy, time.perf_counter() - t_enqueue)

    if self._combined_model_type == 'supercombo':
      model_output = raw_outputs.numpy().flatten()
      if self.chestnut and not np.all(np.isfinite(model_output)):
        # GS450h: 上流はここで raise するが、1 フレーム捨てるだけで走行は続けられる (09-01 user 判断)。
        self.nonfinite_frames += 1
        if self.nonfinite_frames >= NONFINITE_MAX_FRAMES:
          raise RuntimeError(f"model output not finite for {self.nonfinite_frames} frames in a row")
        cloudlog.error("model output not finite, dropping frame")
        return None
      self.nonfinite_frames = 0
      sliced = {k: model_output[np.newaxis, v] for k, v in self.vision_output_slices.items()}
      outputs = self.parser.parse_outputs(sliced)
      if 'prev_feat' in self.numpy_inputs and 'hidden_state' in self.vision_output_slices:
        (self.numpy_inputs['prev_feat'].flat if self.adapter.is_native else self.numpy_inputs['prev_feat'])[:] = \
          model_output[self.vision_output_slices['hidden_state']]
    else:
      vision_output = raw_outputs[0].numpy().flatten()
      vision_sliced = {k: vision_output[np.newaxis, v] for k, v in self.vision_output_slices.items()}
      outputs = self.parser.parse_vision_outputs(vision_sliced)

      if 'prev_feat' in self.numpy_inputs and 'hidden_state' in self.vision_output_slices:
        (self.numpy_inputs['prev_feat'].flat if self.adapter.is_native else self.numpy_inputs['prev_feat'])[:] = \
          vision_output[self.vision_output_slices['hidden_state']]

      for i, policy_slices in enumerate(self._policy_slices_list):
        policy_output = raw_outputs[i + 1].numpy().flatten()
        policy_sliced = {k: policy_output[np.newaxis, v] for k, v in policy_slices.items()}
        parsed = self.parser.parse_policy_outputs(policy_sliced)
        if 'off' in self._policy_keys[i] and self._has_on_policy:
          for key in ('plan', 'planplus', 'action'):
            if any(key in self._policy_slices_list[j] for j, k in enumerate(self._policy_keys) if 'on' in k.lower()):
              parsed.pop(key, None)

        outputs.update(parsed)

      if 'planplus' in outputs and 'plan' in outputs:
        outputs['plan'] = outputs['plan'] + outputs['planplus']

    if 'desired_curvature' in outputs and 'prev_desired_curv' in self.numpy_inputs:
      buf = self.numpy_inputs['prev_desired_curv']
      buf[0, :-1] = buf[0, 1:]
      buf[0, -1, :] = outputs['desired_curvature'][0, :] if not self.mlsim else 0

    return outputs

  def get_action_from_model(self, model_output: dict[str, np.ndarray], prev_action: log.ModelDataV2.Action,
                            lat_action_t: float, long_action_t: float, v_ego: float,
                            blendful: Callable[[float], float] | None = None) -> log.ModelDataV2.Action:
    if 'action' not in model_output:
      plan = model_output['plan'][0]
      desired_accel = get_accel_from_plan(plan[:, Plan.VELOCITY][:, 0], plan[:, Plan.ACCELERATION][:, 0], self.constants.T_IDXS,
                                          action_t=long_action_t)

      curvature_plan = (plan + (self.PLANPLUS_CONTROL - 1.0) * model_output['planplus'][0]
                        if 'planplus' in model_output and self.PLANPLUS_CONTROL != 1.0 else plan)
      desired_curvature = get_curvature_from_output(model_output, curvature_plan, v_ego, lat_action_t, self.mlsim)
    else:
      desired_accel = model_output['action'][0, 1]
      desired_curvature = model_output['action'][0, 0] / (max(2.5, v_ego))**2
    if blendful is not None:
      desired_curvature += blendful(desired_curvature)

    stop = v_ego < 0.3 and desired_accel < 0.1
    desired_accel = smooth_value(desired_accel, prev_action.desiredAcceleration, self.LONG_SMOOTH_SECONDS)

    if self.generation is not None and self.generation >= 10: # smooth curvature for post FOF models
      if v_ego > self.MIN_LAT_CONTROL_SPEED:
        desired_curvature = smooth_value(desired_curvature, prev_action.desiredCurvature, self.LAT_SMOOTH_SECONDS)
      else:
        desired_curvature = prev_action.desiredCurvature

    return log.ModelDataV2.Action(desiredCurvature=float(desired_curvature), desiredAcceleration=float(desired_accel), shouldStop=bool(stop))


def main(demo=False):
  cloudlog.warning("modeld init")

  cloudlog.bind(daemon=PROCESS_NAME)
  setproctitle(PROCESS_NAME)

  # 10-19 upstream: ケーブルが繋がっていれば enumerate 前でも chestnut 扱いにし、make_big の wait_for_chestnut で待つ
  CHESTNUT = _find_driving_pkl(get_active_bundle(chestnut=True)) is not None and (chestnut_present() or cable_connected())
  cloudlog.event("modeld eGPU decision", chestnut=CHESTNUT, present=chestnut_present(),
                 bundle=getattr(get_active_bundle(chestnut=CHESTNUT), 'internalName', None),
                 since_boot=round(time.monotonic(), 1))
  if CHESTNUT:
    from tinygrad.runtime.ops_amd import AMDDevice
    AMDDevice.wait_timeout_ms = 3000

  params = Params()
  params.put_bool("ChestnutLoading", CHESTNUT)
  params.remove("ChestnutActive")

  gc.disable()

  # visionipc clients
  while True:
    available_streams = VisionIpcClient.available_streams("camerad", block=False)
    if available_streams:
      use_extra_client = VisionStreamType.VISION_STREAM_WIDE_ROAD in available_streams and VisionStreamType.VISION_STREAM_NARROW_ROAD in available_streams
      main_wide_camera = VisionStreamType.VISION_STREAM_NARROW_ROAD not in available_streams
      break
    time.sleep(.1)

  vipc_client_main_stream = VisionStreamType.VISION_STREAM_WIDE_ROAD if main_wide_camera else VisionStreamType.VISION_STREAM_NARROW_ROAD
  vipc_client_main = VisionIpcClient("camerad", vipc_client_main_stream, True)
  vipc_client_extra = VisionIpcClient("camerad", VisionStreamType.VISION_STREAM_WIDE_ROAD, False)
  cloudlog.warning(f"vision stream set up, main_wide_camera: {main_wide_camera}, use_extra_client: {use_extra_client}")

  while not vipc_client_main.connect(False):
    time.sleep(0.1)
  while use_extra_client and not vipc_client_extra.connect(False):
    time.sleep(0.1)

  cam_w, cam_h = vipc_client_main.width, vipc_client_main.height
  assert cam_w is not None and cam_h is not None
  cloudlog.warning(f"connected main cam with buffer size: {vipc_client_main.buffer_len} ({cam_w} x {cam_h})")
  if use_extra_client:
    cloudlog.warning(f"connected extra cam with buffer size: {vipc_client_extra.buffer_len} ({vipc_client_extra.width} x {vipc_client_extra.height})")

  cloudlog.warning("loading model")
  st = time.monotonic()

  model = None
  if CHESTNUT:
    result: list = []

    def make_big():
      # the cable is detected before chestnut enumerates (10-19 upstream)。⚠ 電力制限は開ける前提なので先に待つ
      wait_for_chestnut()
      # GS450h: 転送と推論の前にパッケージ電力を絞る。stock の 170W はブースト時に入力へ
      # 瞬間 116W を要求し、PD 充電器の定格を超えて給電が落ちる (chestnut_power_limit 参照)。
      # ⚠ 失敗しても続行する (絞れなくても従来どおり動く)。効いたかは chestnutState.powerLimitW で見る。
      limit = get_power_limit()
      applied = apply_power_limit(limit)
      m = ModelState(cam_w=cam_w, cam_h=cam_h, chestnut=True)
      # ⚠⚠ USB reset 直後の初回 open は `flush_tlb timeout` で落ちることがあり、そのとき上の適用は不発のまま
      # ModelState が次の open で成功する = **stock 170W で走る** (09-24 実車: 不発 → 1.5 分後に Device hang)。
      # デバイスが確実に開いた今、効いていなければもう一度掛ける (warmup = 最初の推論より前)。
      if limit > 0 and applied != limit:
        apply_power_limit(limit)
      m.warmup()
      return m

    def load():
      result.append(_load_with_retry(make_big))

    loader = threading.Thread(target=load, daemon=True)
    loader.start()
    loader.join(BIG_MODEL_TIMEOUT + (EGPU_LOAD_ATTEMPTS - 1) * EGPU_LOCK_RETRY_WAIT)
    # read the result exactly once: the thread may still be running after a timeout, and a model
    # that finishes loading late must not swap in mid-drive
    model, load_err = result[0] if result else (None, None)
    params.put_bool("ChestnutActive", model is not None)
    if model is None:
      why = repr(load_err) if load_err else f"no result after {BIG_MODEL_TIMEOUT}s"
      # GS450h: 落ちる直前のカーネルログを残す (再起動で dmesg が消えるため)。
      save_stdio_snapshot("-loadfail")
      save_dmesg_snapshot("-loadfail")
      save_chestnut_snapshot("-loadfail")
      # GS450h: GPU がハングしたままだと何度ロードしても失敗する。USB をリセットしてから死ぬ (reset_chestnut 参照)。
      reset_chestnut()
      # ⚠ 上流 (6831cf5e79) はここで small model へ降格して走り続けるが、GS 450h では採らない:
      # big と small の実力差が大きく、restart_on_crash (倍々 backoff で回数では諦めない =
      # ManagerProcess.reap_if_crashed) で big の再ロードを粘る方が良い (user 判断)。
      # 再ロード中は bigModelLoading / bigModelFailed が engage を止める。
      # ⚠⚠ ただし **粘る時間には上限を置く**。09-17 に「load 失敗 → crash → 再起動」が 30-150 秒おきに
      # 45 分続き、openpilot が一度も使えなかった (#1964 の flock 自家中毒。復旧は c4 の再起動 =
      # ロックはプロセスと一緒に消える)。⇒ 5 分粘っても載らなければ **c4 が自分で再起動して
      # big を取り直す**。⚠ small へは降格しない (user 09-17「small はいらない」) — chestnut_selfheal 参照。
      # ⚠ 粘る時間は原因で変える。**自分で flock を握ったまま弾かれている (#1964)** なら
      #   modeld の再起動も USB reset も効かないと分かっているので長く粘る意味がない
      #   (60s/2 回)。読めなければ GPU ハングの可能性を残して長い方 (300s/3 回) で見る。
      if note_load_failure(self_locked=is_self_locked(_egpu_lock_holder())):
        request_reboot()
      raise RuntimeError(f"eGPU model load failed or timed out ({why})")
    # ⚠ 連続失敗の記録と **自動再起動の累計** をここで捨てる (chestnut_selfheal 参照)。
    note_load_success()
  else:
    model = ModelState(cam_w=cam_w, cam_h=cam_h, chestnut=False)

  params.put_bool("ChestnutLoading", False)
  cloudlog.warning(f"models loaded in {time.monotonic() - st:.1f}s, modeld starting")

  config_realtime_process(7, 54)

  # messaging
  pub_socks = ["modelV2", "drivingModelData", "cameraOdometry", "modelDataV2SP"] + (["chestnutGpuState"] if CHESTNUT else [])
  pm = PubMaster(pub_socks)
  sm = SubMaster(["deviceState", "carState", "narrowRoadCameraState", "extrinsicsCalibration", "driverMonitoringState",
                  "carControl", "controlsState", "lateralDelay"])

  publish_state = PublishState()
  chestnut_state = ChestnutGpuState(pm, model.chestnut) if CHESTNUT else None

  # setup filter to track dropped frames
  frame_dropped_filter = FirstOrderFilter(0., 10., 1. / model.constants.MODEL_FREQ)
  frame_id = 0
  last_vipc_frame_id = 0
  run_count = 0

  model_transform_main = np.zeros((3, 3), dtype=np.float32)
  model_transform_extra = np.zeros((3, 3), dtype=np.float32)
  model_transform_light = np.zeros((3, 3), dtype=np.float32)
  live_calib_seen = False
  buf_main, buf_extra = None, None
  meta_main = FrameMeta()
  meta_extra = FrameMeta()
  camera_offset_helper = CameraOffsetHelper()


  if demo:
    CP = get_demo_car_params()
  else:
    CP = messaging.log_from_bytes(params.get("CarParams", block=True), car.CarParams)
  cloudlog.info("modeld got CarParams: %s", CP.brand)

  # TODO Move smooth seconds to action function
  long_delay = CP.longitudinalActuatorDelay + model.LONG_SMOOTH_SECONDS
  prev_action = log.ModelDataV2.Action()

  DH = DesireHelper()
  # GS450h: 小モデルへ降格しない (上の load 失敗の節) ので、降格先のモデルは持たない。上流はここで両方のモデルの入力を見る
  # (12-04 追従: 上流の行をそのまま通すと未定義の変数を読んで起動直後に落ちる)
  desire_frames = [q.shape[0] for name, q in model.adapter.input_queues.items() if 'desire' in name]
  if desire_frames:
    DH.turn_repulse = min(desire_frames) - 2
  meta_constants = load_meta_constants()
  RELC = RoadEdgeLaneChangeController()
  blendful = Blendful()
  blendful_enabled = False
  drop_diag = FrameDropDiag()

  while True:
    t_loop = time.perf_counter()
    n_main = n_extra = 0
    # Keep receiving frames until we are at least 1 frame ahead of previous extra frame
    while meta_main.timestamp_sof < meta_extra.timestamp_sof + 25000000:
      buf_main = vipc_client_main.recv()
      meta_main = FrameMeta(vipc_client_main)
      n_main += 1
      if buf_main is None:
        break
    t_main = time.perf_counter()
    t_boot_main = time.clock_gettime_ns(CLOCK_BOOTTIME)  # frame の sof/eof と同じ時計 (nanos_since_boot)

    if buf_main is None:
      cloudlog.debug("vipc_client_main no frame")
      continue

    out_of_sync = False
    if use_extra_client:
      # Keep receiving extra frames until frame id matches main camera
      while True:
        buf_extra = vipc_client_extra.recv()
        meta_extra = FrameMeta(vipc_client_extra)
        n_extra += 1
        if buf_extra is None or meta_main.timestamp_sof < meta_extra.timestamp_sof + 25000000:
          break

      if buf_extra is None:
        cloudlog.debug("vipc_client_extra no frame")
        continue

      if abs(meta_main.timestamp_sof - meta_extra.timestamp_sof) > 10000000:
        out_of_sync = True
        cloudlog.error(f"frames out of sync! main: {meta_main.frame_id} ({meta_main.timestamp_sof / 1e9:.5f}),\
                       extra: {meta_extra.frame_id} ({meta_extra.timestamp_sof / 1e9:.5f})")

    else:
      # Use single camera
      buf_extra = buf_main
      meta_extra = meta_main
    t_extra = time.perf_counter()
    t_boot_extra = time.clock_gettime_ns(CLOCK_BOOTTIME)

    sm.update(0)
    desire = DH.desire
    is_rhd = sm["driverMonitoringState"].isRHD
    frame_id = sm["narrowRoadCameraState"].frameId
    v_ego = max(sm["carState"].vEgo, 0.)
    if sm.frame % 60 == 0:
      model.lat_delay = get_lat_delay(params, sm["lateralDelay"].lateralDelay)
      model.PLANPLUS_CONTROL = params.get("PlanplusControl", return_default=True)
      camera_offset_helper.load_offset(params)
      blendful_enabled = params.get_bool("Blendful")
    lat_delay = model.lat_delay + model.LAT_SMOOTH_SECONDS
    if sm.updated["extrinsicsCalibration"] and sm.seen['narrowRoadCameraState'] and sm.seen['deviceState']:
      device_from_calib_euler = np.array(sm["extrinsicsCalibration"].rpyCalib, dtype=np.float32)
      dc = DEVICE_CAMERAS[(str(sm['deviceState'].deviceType), str(sm['narrowRoadCameraState'].sensor))]
      main_intrinsics = dc.wide_road.intrinsics if main_wide_camera else dc.narrow_road.intrinsics
      model_transform_main = get_warp_matrix(device_from_calib_euler, main_intrinsics, False).astype(np.float32)
      model_transform_extra = get_warp_matrix(device_from_calib_euler, dc.wide_road.intrinsics, True).astype(np.float32)
      model_transform_main, model_transform_extra = camera_offset_helper.update(model_transform_main, model_transform_extra, sm, main_wide_camera)
      model_transform_light = get_light_warp_matrix(device_from_calib_euler, main_intrinsics)
      live_calib_seen = True

    traffic_convention = np.zeros(2)
    traffic_convention[int(is_rhd)] = 1

    vec_desire = np.zeros(model.constants.DESIRE_LEN, dtype=np.float32)
    if desire >= 0 and desire < model.constants.DESIRE_LEN:
      vec_desire[desire] = 1

    # tracked dropped frames
    vipc_dropped_frames = max(0, meta_main.frame_id - last_vipc_frame_id - 1)
    frames_dropped = frame_dropped_filter.update(min(vipc_dropped_frames, 10))
    if run_count < 10: # let frame drops warm up
      frame_dropped_filter.x = 0.
      frames_dropped = 0.
    run_count = run_count + 1

    frame_drop_ratio = frames_dropped / (1 + frames_dropped)

    bufs = {name: buf_extra if 'big' in name else buf_main for name in model.vision_input_names}
    transforms = {name: model_transform_extra if 'big' in name else model_transform_main for name in model.vision_input_names}
    transforms['light'] = model_transform_light

    frame_delay = DT_MDL # compensate for time passed since the frame was captured: current_time - timestamp_eof is 50ms on average
    action_delay = DT_MDL / 2 # middle of the interval between model output (current state) and next frame (expected state)
    lat_action_t = lat_delay + frame_delay + action_delay
    long_action_t = long_delay + frame_delay + action_delay

    inputs:dict[str, np.ndarray] = {
      model.desire_key: vec_desire,
      'traffic_convention': traffic_convention,
    }

    if 'lateral_control_params' in model.numpy_inputs:
      inputs['lateral_control_params'] = np.array([v_ego, lat_delay], dtype=np.float32)

    if 'action_t' in model.numpy_inputs:
      inputs['action_t'] = np.array([lat_action_t, long_action_t], dtype=np.float32)

    if 'speed_limit' in model.numpy_inputs:
      inputs['speed_limit'] = np.zeros(1, dtype=np.float32)

    mt1 = time.perf_counter()
    send_chestnut = (chestnut_state is not None and
                     run_count % round(model.constants.MODEL_FREQ / SERVICE_LIST['chestnutGpuState'].frequency) == 0)
    model_output = model.run(bufs, transforms, inputs, chestnut_state.send if send_chestnut else None)
    mt2 = time.perf_counter()
    model_execution_time = mt2 - mt1

    if model_output is not None:
      modelv2_send = messaging.new_message('modelV2')
      drivingdata_send = messaging.new_message('drivingModelData')
      posenet_send = messaging.new_message('cameraOdometry')
      mdv2sp_send = messaging.new_message('modelDataV2SP')

      if not sm['carControl'].latActive:
        prev_action.desiredCurvature = sm['controlsState'].curvature
      blendful_active = desire == log.Desire.none and DH.lane_change_state == log.LaneChangeState.off
      action = model.get_action_from_model(model_output, prev_action, lat_action_t, long_action_t, v_ego,
                                           partial(blendful.update, model_output, v_ego, blendful_active, enabled=blendful_enabled))
      prev_action = action
      fill_model_msg(drivingdata_send, modelv2_send, model_output, action,
                     publish_state, meta_main.frame_id, meta_extra.frame_id, frame_id,
                     frame_drop_ratio, meta_main.timestamp_eof, model_execution_time, live_calib_seen, meta_constants)
      modelv2_send.modelV2.big = model.chestnut

      desire_state = modelv2_send.modelV2.meta.desireState
      l_lane_change_prob = desire_state[log.Desire.laneChangeLeft]
      r_lane_change_prob = desire_state[log.Desire.laneChangeRight]
      lane_change_prob = l_lane_change_prob + r_lane_change_prob
      left_edge, right_edge = RELC.update_and_fill(modelv2_send.modelV2, mdv2sp_send.modelDataV2SP, v_ego)
      DH.update(sm['carState'], sm['carControl'].latActive, lane_change_prob, left_edge, right_edge)
      modelv2_send.modelV2.meta.laneChangeState = DH.lane_change_state
      modelv2_send.modelV2.meta.laneChangeDirection = DH.lane_change_direction
      mdv2sp_send.valid = modelv2_send.valid
      mdv2sp_send.modelDataV2SP.laneTurnDirection = DH.lane_turn_direction
      mdv2sp_send.modelDataV2SP.blendfulCurvature = blendful.curvature
      mdv2sp_send.modelDataV2SP.blendfulTrust = float(blendful.trust)
      mdv2sp_send.modelDataV2SP.modelCurvature = float(blendful.model_curvature)
      mdv2sp_send.modelDataV2SP.blendfulGoingAround = bool(blendful.going_around)
      mdv2sp_send.modelDataV2SP.blendfulLeftProb = blendful.l_prob
      mdv2sp_send.modelDataV2SP.blendfulRightProb = blendful.r_prob
      mdv2sp_send.modelDataV2SP.blendfulLaneWidth = float(blendful.lane_width.x)
      drivingdata_send.drivingModelData.meta.laneChangeState = DH.lane_change_state
      drivingdata_send.drivingModelData.meta.laneChangeDirection = DH.lane_change_direction

      fill_pose_msg(posenet_send, model_output, meta_main.frame_id, vipc_dropped_frames, meta_main.timestamp_eof, live_calib_seen)
      pm.send('modelV2', modelv2_send)
      pm.send('drivingModelData', drivingdata_send)
      pm.send('cameraOdometry', posenet_send)
      pm.send('modelDataV2SP', mdv2sp_send)
    last_vipc_frame_id = meta_main.frame_id
    # GS450h PLN-15 診断 (publish の後なので出力は遅らせない)
    drop_diag.record(t_loop, t_main, t_extra, t_boot_main, t_boot_extra, n_main, n_extra, meta_main, meta_extra,
                     getattr(model, 'run_stages', (0., 0., 0.)), model_execution_time, time.perf_counter())
    if run_count > 10:  # 起動直後の warmup (exec が長い・欠けを数えない窓) は記録しない
      drop_diag.maybe_log(vipc_dropped_frames, out_of_sync, model_execution_time)

if __name__ == "__main__":
  try:
    capture_stdio()
    import argparse
    parser = argparse.ArgumentParser()
    parser.add_argument('--demo', action='store_true', help='A boolean for demo mode.')
    args = parser.parse_args()
    main(demo=args.demo)
  except KeyboardInterrupt:
    cloudlog.warning(f"child {PROCESS_NAME} got SIGINT")
  except Exception:
    cloudlog.exception("modeld exception")
    # GS450h: eGPU で走っていたなら死ぬ直前に USB をリセットしておく (reset_chestnut 参照)。
    # manager 側の再起動 (restart_on_crash) と対で効く。
    try:
      save_stdio_snapshot("-crash")
      save_dmesg_snapshot("-crash")
      save_chestnut_snapshot("-crash")
      if Params().get_bool("ChestnutActive"):
        reset_chestnut()
    except Exception:
      cloudlog.exception("reset_chestnut on crash failed")
    # GS450h: ⚠⚠ eGPU を開いていたら interpreter の後始末を飛ばして即座に死ぬ。
    # 普通に raise すると atexit の tinygrad `Device.finalize()` (fini・バッファ解放) が **ハングした /
    # いま reset した** GPU に timeout 待ちを積み上げ、プロセスが ~5 分死なない。manager は exitcode が
    # 出るまで再起動できない (reap_if_crashed) ので、その間 big は戻らない (09-24 実車で 2 回とも 4 分 50 秒)。
    from tinygrad.device import Device
    if "AMD" in Device._opened_devices:
      traceback.print_exc()
      sys.stdout.flush()
      sys.stderr.flush()
      os._exit(1)
    raise
