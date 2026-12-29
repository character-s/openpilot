"""GS450h PLN-20: 高速道路では、モデルの弱い加速で頭打ちにせず、設定速度へ向けて巡航の表どおりに加速する。

12-19 に PLN-9 (加速は巡航候補で決める) を外して、e2e (モデルの加速) を上流どおり常に min の候補にした (user「市街地だと無駄に加速する」)。
市街地は良くなったが、big モデル (Springbock) は高速で「今の速度のまま」しか描かない = 設定速度を知らないので、設定まで何 km/h 余裕が
あっても加速しなくなった (user 12-29「やはり高速の加速が弱いね」)。
  前車なし・設定まで 8km/h 超の余裕がある場面の指令の中央値: 80-100km/h は +0.92 -> +0.14、100km/h 以上は +0.88 -> +0.14 m/s^2
  (12-04〜12-15 の 44 走行と 12-24〜12-29 の 27 走行)。モデルの生の値は 0.0 前後。
  12-29 夜の 1d5 は設定 115〜135km/h に対して 1 分ごとの平均が 76〜124km/h で、運転者が 14 回アクセルを踏み足していた。

ここは「高速道路を走っていて、モデルが減速したがっていない」ときだけ、e2e 候補を巡航の目標 (速度別の表・設定速度・カーブの総加速度制限)
まで持ち上げる。前車 (MPC) と巡航の候補はそのまま min に残るので、前車への減速・車間・加速の上限・立ち上がりのジャークは変わらない。

高速道路の見分け = FAST_ON 以上が合計 FAST_TIME 続いたら入り、FAST_OFF を切ったら出る。
  ⚠ 車速だけで分けないこと: 12-24 の 1c1 seg19 は、対面通行の夜の一般道を設定 115km/h のまま 85km/h で走っていて、車速だけなら 115 へ
    向けて加速する。設定速度でも分けられない (一般道でも 90km/h 以上のまま走ることがある。1d1 は 40km/h 未満だけで 27 分)。
  10-19 以降の 218 走行 (80km/h 以上 1332 分) で数えると、高速らしい 3 分以上の区間が時間の約 95%。短い区間 (一般道の疑い) は 90 回で、
  大半は手動で運転中だった。1c1 seg19 には入らない。
検証 (12-29、openpilot repo の archive/probes/_planner_ab_replay.py で planner の実物を開ループで再生。12-24〜12-29 の高速判定に入る区間 142 分):
  前車なし・設定まで余裕ありの中央値は 80-100km/h で +0.10 -> +0.88、100km/h 以上で +0.14 -> +0.84。高速判定の外の指令は 1 フレームも
  変わらず、-0.5 より深い減速と止まれも同じ。モデルが -0.15 より減速側なのに 0.2 以上強くなったのは計 7 秒 (どれもモデルは -0.25 まで)。
⚠ 代わりに、合流や料金所のあと 75km/h に乗ってから 20 秒は今までどおりモデル任せ。
⚠ モデルを替えたら見直す (高速でモデルが自分で設定速度へ向かうなら要らない)。
"""
import numpy as np

from openpilot.common.filter_simple import FirstOrderFilter

FAST_ON = 75 / 3.6      # [m/s] この速さ以上でいる時間を足していく
FAST_OFF = 60 / 3.6     # [m/s] これを切ったら高速道路ではないとみなし、時間も数え直す
FAST_TIME = 20.0        # [s]

# どれも 0 -> 1 の重み。境目で指令が跳ねないよう、全部を連続にして掛ける
V_BP = [FAST_OFF, 70 / 3.6]       # [m/s] 出る手前で抜いておく
E2E_BP = [-0.3, -0.1]             # [m/s^2] モデルの加速。「今の速度のまま」のときの揺れは -0.1 まで、それより下は減速の意思
SLOWDOWN_BP = [0.85, 0.95]        # モデルの約 4 秒先までの計画速度の最小 / 今の速度
SLOWDOWN_N = 21                   # modelV2.velocity の先頭 (T_IDXS[20] = 3.9 s)
CURVE_BP = [-0.2, 0.0]            # [m/s^2] 上流のカーブ減速 (curve_speed、0.5 m/s^3 で出入り) が始まって 0.4 秒で抜く。-0.5 までかけると減速の入りが遅れる
RISE_RC = 1.0                     # [s] 入るときはゆっくり、抜けるときは即


class HighwayAccel:
  def __init__(self, dt):
    self.dt = dt
    self.fast_time = 0.0
    self.on_highway = False
    self.weight = FirstOrderFilter(0.0, RISE_RC, dt)

  def reset(self):
    """縦が効いていない間。高速道路かどうかは手動で走っている間も見続ける。"""
    self.weight.x = 0.0

  def _update_highway(self, v_ego):
    if v_ego < FAST_OFF:
      self.fast_time = 0.0
      self.on_highway = False
    elif v_ego >= FAST_ON:
      self.fast_time = min(self.fast_time + self.dt, FAST_TIME)
      self.on_highway = self.on_highway or self.fast_time >= FAST_TIME - self.dt / 2

  def update(self, v_ego, model, a_e2e, e2e_should_stop, curve_offset, a_cruise_target):
    """e2e 候補 a_e2e を、重みのぶんだけ a_cruise_target へ持ち上げて返す (下げることはない)。"""
    self._update_highway(v_ego)

    w = 0.0
    plan_v = np.array(model.velocity.x)
    if self.on_highway and not e2e_should_stop and len(plan_v) >= SLOWDOWN_N:
      w = float(np.interp(v_ego, V_BP, [0.0, 1.0]) *
                np.interp(model.action.desiredAcceleration, E2E_BP, [0.0, 1.0]) *
                np.interp(np.min(plan_v[:SLOWDOWN_N]) / v_ego, SLOWDOWN_BP, [0.0, 1.0]) *
                np.interp(curve_offset, CURVE_BP, [0.0, 1.0]))
    if not np.isfinite(w):   # モデルの NaN をフィルタに食わせない (固着する)
      w = 0.0
    self.weight.x = min(self.weight.x, w)
    w = self.weight.update(w)

    if w <= 0.0 or not a_cruise_target > a_e2e:
      return a_e2e
    return a_e2e + w * (a_cruise_target - a_e2e)
