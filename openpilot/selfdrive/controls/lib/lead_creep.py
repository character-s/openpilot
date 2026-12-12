"""GS450h PLN-17: 止まった列で前車が前へ進んだのに、モデルの止まれ (action.shouldStop) が下りない → MPC に任せて付いていく。

planner は候補のどれか 1 つでも止まれなら止まる。前車が数 m 詰めただけ / ゆっくり発進した場面では、MPC (車間) は「出ろ」なのに
モデルだけが止まれを出し続け、列に取り残される (12-04 route 189 seg1 = 5m 詰められて 12 秒動かず。187 seg6 と 11 月の 3 場面はアクセルで発進)。
ここは「モデルの止まれを外してよいか」だけを決める。外したあとの加速は MPC が車間から決める (planner 側で e2e 候補を MPC 以上にする)。

⚠ モデルの止まれを単純に外すのは危険 (11-09 route 133 seg16: 5.3m 前の前車の lead が消え、MPC は巡航加速 +2.41。止めていたのはモデルの止まれだけ)。
  だから「止まっている間ずっと追えている同じ前車が、実際に前へ進んで、今も動いている」ことを条件にしている:
  - lead が 1 フレームでも消えたら数え直す。車間が 1 フレームで LEAD_JUMP 以上飛んだら別の物として数え直す
  - 止まった別の物へ乗り換えても、その物は動いていないので LEAD_MIN_V の条件で出ない
  - ⚠ radar の捕捉 (lead.radar) は条件にしない。前車が動き出した瞬間に radar の点が外れて vision だけの lead に替わるのが普通 (187 seg6)
⚠ 一度動いて止まり直したら終わり。保持したままだと、詰めたあとの停止保持まで MPC 任せになってじりじり進む (11-11 route 138 seg94)。
⚠ 動き出したあとは車間の飛びでは取り消さない (発進時は radar と vision の乗り換えで飛ぶ)。取り消すのは lead の消失・ウインカー・MAX_V・止まり直し。
⚠ 止まったときの前車が遠いときは外さない (LEAD_MAX_D0)。12-11 route 1a6 seg18: 夜の交差点で赤信号に止まり (モデルの止まれは正しい)、
  radar が交差点の向こうを 4m/s で走り去る車を lead にした。別の物への乗り換え (車間 3.6m の飛び) で 18.9m から数え直し、
  3.1m 進んだ所で外して発進 → 1.2 秒後・3km/h で運転者がブレーキ (user 12-13「自動発進がフライング」)。
  列で詰める場面は前車が近い: 12-07〜12-12 の 22 走行でうまく外れた 18 回は、数え始めの車間 (d0) がすべて 10.6m 以下。

検証 (12-07、archive/probes/_planner_ab_replay.py = planner の実ファイルを同じ rlog で現行と並べて回す。開ループ):
  12 月 FTMV1.1 の 18 走行 (op 縦 543 分) + 11 月 CTV3M の 4 走行で、前車が進んでいないのに外した区間 0・前車なしで外した区間 0・133 seg16 は一度も出ない。
  189 seg1 は約 11 秒、アクセルで発進した 4 場面は 2〜12 秒早く外れる。ほかの加減速は差 0。
  LEAD_TRAVEL 2.0 だと 133 seg16 で 1.98m まで行く (前車速度の条件で止まるだけ) ので 3.0 にした。
  未検証: 動き出したあとの滑らかさ (再生では車が記録どおりにしか動かない)、前車との間に人が入る場面 (ログに無い。MPC は前車しか見ない)。
"""

LEAD_TRAVEL = 3.0     # [m] 自車が止まっている間に、追い続けている前車がこれだけ前へ進んだら
LEAD_MIN_V = 0.3      # [m/s] かつ今も前へ動いている
LEAD_MOVING_T = 0.3   # [s] その状態がこれだけ続いている
LEAD_JUMP = 1.5       # [m] 1 フレームでこれ以上車間が飛んだら別の物として数え直す
LEAD_MAX_D0 = 12.0    # [m] 数え始めの車間がこれより遠い前車では外さない (信号待ちで交差点の向こうの車を追うのを避ける。1a6 seg18 は 18.9m)
MAX_V = 3.0           # [m/s] ここまで出たらモデルの止まれに戻す (planner の PLAN_GO_MAX_V と同じ)
GO_TIMEOUT = 5.0      # [s] 外してもこの時間動き出さなければ取り消す (前車がまだ動いていれば次のフレームでまた外れる)


class LeadCreep:
  def __init__(self, dt):
    self.dt = dt
    self.reset()

  def reset(self):
    self.d0 = None        # 止まっている間の最小車間 (追跡が切れたら None)
    self.prev_d = None
    self.travel = 0.0     # 前車が前へ進んだ距離 = 今の車間 - d0
    self.moving_t = 0.0
    self.go = False
    self.go_t = 0.0
    self.moved = False

  def update(self, lead, car_state, v_ego, big_model, e2e_should_stop, mpc_should_stop):
    """モデルの止まれを外してよければ True。lead = radarState.leadOne、car_state = carState。"""
    still = car_state.standstill
    tracked = lead.present and self.prev_d is not None and abs(lead.dRel - self.prev_d) < LEAD_JUMP
    self.prev_d = lead.dRel if lead.present else None
    if tracked and still:
      self.d0 = lead.dRel if self.d0 is None else min(self.d0, lead.dRel)
      self.travel = lead.dRel - self.d0
      self.moving_t = self.moving_t + self.dt if lead.vLead > LEAD_MIN_V else 0.0
    else:
      self.d0 = None
      self.travel = 0.0
      self.moving_t = 0.0

    blinker = car_state.leftBlinker or car_state.rightBlinker
    if not lead.present or blinker or v_ego >= MAX_V or not big_model:
      self.go = False
    elif self.go:
      self.go_t += self.dt
      self.moved = self.moved or not still
      if still and (self.moved or self.go_t > GO_TIMEOUT):
        self.go = False
    elif (still and self.travel > LEAD_TRAVEL and self.moving_t >= LEAD_MOVING_T and self.d0 is not None and self.d0 <= LEAD_MAX_D0
          and e2e_should_stop and not mpc_should_stop):
      self.go = True
      self.go_t = 0.0
      self.moved = False
    return self.go
