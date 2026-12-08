"""GS450h PLN-3: 停止保持 (stopping) から発進 (pid) へ移ってよいかの門。

上流の longcontrol は止まれ (shouldStop) が 1 フレーム下りただけで発進する。前車なしの赤信号ではモデルの止まれが短く途切れるので、
そのたびに少し進んでは止まる揺れ (creep の往復) が出た。ここは「止まれが下りた状態がどれだけ続いたか」で発進を許す。
longcontrol.py からは update() を 1 回呼ぶだけ (12-09 に longcontrol.py から出した。判定は同じ)。

- 前車あり (hasLead が PLN3_LEAD_SUSTAIN 続いている): 止まれが PLN3_GO_SUSTAIN_LEAD 下りていれば発進。
  hasLead の持続を見るのは、一瞬だけ現れる幽霊 lead で短い側の窓に切り替わらないため。
- 前車なし: 走っているモデルで決める。
    small: None = 自動発進しない (停止中の誤った GO が 9 回中 3 回あった)。
    big:   1.5 秒 (08-26 に 2.0 から)。2.0 は遅く感じた。実際の自動発進は全部 go_timer 2.0 台で、途中で止まれに戻った GO の
           最長は 1.35 秒だったので、1.5 でも同じ発進だけが通る。
           ⚠ 余裕は 0.15 秒しかない。誤った GO で車が出たら上げ直す。
           ⚠ planner の PLN-10 (前車なしの発進でモデルの止まれを外す) はこの持続確認に頼っている。下げると赤での誤発進が増える。
  ⚠ eGPU が無い・落ちたときは modeld が small に落ちるので、起動時でなく走行中の値で決める (ChestnutActive を 1Hz で読む)。
    ChestnutActive は manager の起動とイグニッションで消え、big が実際にロードできてから立つ = 「まだロード中」も「eGPU なし」も
    false = 安全側。big のロードは約 80 秒かかるので走行中に切り替わる (起動時に 1 回読むだけでは拾えない)。
- 例外: 車がもう動いている (ドライバーがアクセルで出た) ときは、止まれが下りていれば通す。通さないと stopping がブレーキを引きずる。

依存を持たない (dt と params は呼ぶ側が渡す) ので、GS テストはこのファイルをそのまま読み込んで動かす。
"""

PLN3_GO_SUSTAIN_LEAD = 0.5         # [s] 前車あり: 止まれが下りてから発進までの持続
PLN3_LEAD_SUSTAIN = 1.0            # [s] hasLead がこれだけ続いたら前車ありとして扱う
PLN3_GO_SUSTAIN_NOLEAD = None      # [s] 前車なし・small モデル。None = 自動発進しない
PLN3_GO_SUSTAIN_NOLEAD_BIG = 1.5   # [s] 前車なし・big モデル (eGPU)
TIMER_MAX = 10.0                   # [s] タイマの上限


class ResumeGate:
  def __init__(self, dt, v_ego_starting, params):
    self.dt = dt
    self.v_ego_starting = v_ego_starting
    self.params = params
    self.go_timer = 0.0     # 止まれが下りたまま続いている秒数
    self.lead_timer = 0.0   # hasLead が続いている秒数
    self.frame = 0
    self.big_model = False

  def update(self, should_stop, has_lead, v_ego):
    """発進してよければ True。制御フレーム (dt) ごとに 1 回呼ぶ。"""
    self.go_timer = 0.0 if should_stop else min(self.go_timer + self.dt, TIMER_MAX)
    self.lead_timer = min(self.lead_timer + self.dt, TIMER_MAX) if has_lead else 0.0

    self.frame += 1
    if self.frame % int(1. / self.dt) == 0:
      self.big_model = self.params.get_bool("ChestnutActive")

    nolead_sustain = PLN3_GO_SUSTAIN_NOLEAD_BIG if self.big_model else PLN3_GO_SUSTAIN_NOLEAD
    go_sustain = PLN3_GO_SUSTAIN_LEAD if self.lead_timer >= PLN3_LEAD_SUSTAIN else nolead_sustain
    resume_ok = go_sustain is not None and self.go_timer >= go_sustain
    if v_ego > self.v_ego_starting and not should_stop:
      resume_ok = True
    return resume_ok
