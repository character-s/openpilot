"""
GS 450h (2026-12-28): 塀やガードレールに反応した死角の検知を、画面と警告文から外す弱めのフィルタ。

純正の死角センサーは塀にも反応する (ドアミラーのランプも同じに点く。user 12-28)。検知の値では車と塀を分けられないので、
modelV2 の道路の端で「その側に車 1 台が入る幅が無い」と分かる間だけ捨てる。迷ったら捨てない。

⚠ 操舵の判定 (desire_helper / lane_turn_desire) には使わない。生の検知のまま残す:
  塀の側への車線変更を、いまは誤検知がたまたま止めている瞬間があり、消すと通ってしまう。
20 km/h 未満では何も捨てない (左折や渋滞で横をすり抜けるバイクは、端が近くても入れる)。
"""
from openpilot.common.constants import CV

MIN_SPEED = 20 * CV.KPH_TO_MS
CAR_HALF_WIDTH = 1.08  # m、relc.py の VEHICLE_EDGE_MARGIN と同じ
MAX_CLEARANCE = 2.0    # m、車の横から道路の端まで。12-14〜12-28 の 744 回の検知は 2.5 m 以下と 3.7 m 以上の 2 つの山に分かれた
MAX_EDGE_STD = 0.65    # 道路の端の確かさ (relc.py の EDGE_PROB 0.35 と同じ所)
MAX_OUTER_LINE_PROB = 0.3  # 隣の車線の外側の線が見えていたら捨てない
ON_TIME = 0.5          # s、続いたら捨て始める
OFF_TIME = 0.3         # s、外れたら戻す
MAX_DT = 0.1           # s、modelV2 が飛んだ分を続いた時間に数えない


class BsmWallFilter:
  def __init__(self):
    self.wall = [False, False]  # 左, 右
    self._on = [0.0, 0.0]
    self._off = [0.0, 0.0]
    self._last_mono = 0

  def reset(self) -> None:
    self.wall = [False, False]
    self._on = [0.0, 0.0]
    self._off = [0.0, 0.0]

  def update(self, sm, CS) -> tuple[bool, bool]:
    """塀を除いた (左, 右) の死角を返す。modelV2 が来ていなければ生の検知をそのまま返す。"""
    if not sm.alive['modelV2'] or CS.vEgo < MIN_SPEED:
      self.reset()
    elif sm.logMonoTime['modelV2'] != self._last_mono:
      self._update_walls(sm['modelV2'], (sm.logMonoTime['modelV2'] - self._last_mono) * 1e-9)
    self._last_mono = sm.logMonoTime['modelV2']
    return CS.leftBlindspot and not self.wall[0], CS.rightBlindspot and not self.wall[1]

  def _update_walls(self, model, dt: float) -> None:
    edges, stds, probs = model.roadEdges, model.roadEdgeStds, model.laneLineProbs
    if len(edges) != 2 or len(stds) != 2 or len(probs) != 4 or not len(edges[0].y) or not len(edges[1].y):
      self.reset()
      return

    dt = min(max(dt, 0.0), MAX_DT)
    for i, (sign, outer) in enumerate(((-1.0, 0), (1.0, 3))):  # y は右が正
      clearance = sign * edges[i].y[0] - CAR_HALF_WIDTH
      if clearance < MAX_CLEARANCE and stds[i] < MAX_EDGE_STD and probs[outer] < MAX_OUTER_LINE_PROB:
        self._on[i] += dt
        self._off[i] = 0.0
        self.wall[i] = self.wall[i] or self._on[i] > ON_TIME
      else:
        self._off[i] += dt
        if self._off[i] > OFF_TIME:
          self._on[i] = 0.0
          self.wall[i] = False
