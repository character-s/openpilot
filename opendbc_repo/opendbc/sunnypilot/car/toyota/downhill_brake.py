"""GS 450h PLN-19: 下り坂の強めの減速を平地より少し深くし (target)、それでも足りない分を早く足す (update)。

12-26 1c8 seg114 (4% の下り、赤信号の車列へ停止): 要求 -1.8〜-2.6 に対し実際は 0.35〜0.6 足りないまま 4 秒続き、運転者が踏んだ。
carcontroller が坂を使うのは「坂の変化」の補償 (pitch_hp) と PERMIT_BRAKING だけで、続く下りの不足は PID の積分 (5m/s 以上で KI 0.25)
待ちになる。ふだんは車側 (PCM) が坂をほぼ打ち消している (8 走行の 132 区間で不足の平均は平ら 0.09 / 3.5% 以上の下り 0.14) ので、
坂の分をいつも足すと効きすぎる。だから

- 足りないと数えるのは、直近 LAG 秒の目標のうち一番浅い値にも実際の減速が届いていないとき (車の反応の遅れは不足に数えない)
- 余裕も足す上限も重力の下り分 (g sin) に比例。傾きは毎回読み直すので、途中で緩めば抜け、平らと上りでは 0
- 要求が浅いときと止まる間際は 0 (停止の仕上げと、浅い減速の床 PLN-12 には触らない)
"""
import math
from collections import deque

import numpy as np

from opendbc.car import ACCELERATION_DUE_TO_GRAVITY

LAG = 0.45                # s、要求を出してから車がその減速に届くまで
DEADBAND = 0.05           # m/s^2、これより小さい不足は数えない
SMOOTH_RC = 0.25          # s、実減速の揺れを足す量に写さないための平滑。⚠ 目標にも同じだけ掛ける (片方だけだと平滑の遅れを不足に数える)
RATE = 3.0                # 1/s、不足 1 m/s^2 あたり毎秒足す量 (PID の積分は 0.25)
MARGIN = 0.5              # 下り坂では平地より手前で減速する余裕 (重力の下り分に対する割合。4% なら 0.2 深い目標、user 12-27)
UNWIND = 0.5              # m/s^3、足りてきたときに抜く速さ (上げると行き過ぎは少し減るが、指令の変化が急になる)
REQUEST_BP = [-1.2, -0.8] # m/s^2、要求がこの区間で 全量 -> 0
SPEED_BP = [1.0, 3.0]     # m/s、この区間で 0 -> 全量


class DownhillBrake:
  def __init__(self, dt: float):
    self.dt = dt
    self.targets: deque[float] = deque(maxlen=round(LAG / dt) + 1)
    self.a_ego_smooth = 0.0
    self.target_smooth = 0.0
    self.downhill = 0.0  # いまの坂で使ってよい量 (重力の下り分。浅い要求と低速では 0 へ)
    self.x = 0.0  # 足す量 (0 以上、指令からは引く)

  def reset(self) -> None:
    self.targets.clear()
    self.x = 0.0

  def target(self, request: float, pitch: float, v_ego: float) -> float:
    """要求に下り坂の余裕を足した目標。PID より前に使う (後ろで足すと PID が効きすぎと見て打ち消し、勾配が緩んだときに反動が出る)"""
    self.downhill = 0.0
    if all(map(math.isfinite, (request, pitch, v_ego))):
      self.downhill = max(-math.sin(pitch), 0.0) * ACCELERATION_DUE_TO_GRAVITY
      self.downhill *= float(np.interp(request, REQUEST_BP, [1.0, 0.0]) * np.interp(v_ego, SPEED_BP, [0.0, 1.0]))
    return request - MARGIN * self.downhill

  def update(self, target: float, a_ego: float, active: bool) -> float:
    """目標に届いていない分として、指令に足す値 (0 以下) を返す"""
    if not active or not math.isfinite(target) or not math.isfinite(a_ego):
      self.reset()
      return 0.0

    if not self.targets:
      self.a_ego_smooth, self.target_smooth = a_ego, target
    k = self.dt / (SMOOTH_RC + self.dt)
    self.a_ego_smooth += k * (a_ego - self.a_ego_smooth)
    self.target_smooth += k * (target - self.target_smooth)
    self.targets.append(self.target_smooth)

    short = self.a_ego_smooth - max(self.targets) - DEADBAND
    filled = len(self.targets) == self.targets.maxlen  # 作動直後は遅れと不足を見分けられない
    if short > 0.0 and filled:
      self.x += RATE * short * self.dt
    else:
      self.x -= UNWIND * self.dt
    self.x = min(max(self.x, 0.0), self.downhill)
    return -self.x
