"""GS450h: selfdrived の警告の窓と判定 (一過性の入力落ちで「TAKE CONTROL IMMEDIATELY」を鳴らさない)。

selfdrived.py から使う定数・純関数・小さなカウンタを置く。12-06 までは selfdrived.py の先頭に書いていて、追従のたびに衝突していた。
commIssue の連続フレーム数は SelfdriveD が持ち (comm_issue_event に渡す)、localization の 3 つは LocalizationDebounce が持つ。
"""
from openpilot.cereal import log
from openpilot.common.realtime import DT_CTRL

EventName = log.OnroadEvent.EventName

# GS450h: big model のロード完了後、安全チェックを抑止し続ける猶予。
# この窓の間は NO_ENTRY も出し続けないと「チェックは死んでいるのに engage は通る」穴になる。
BIG_MODEL_WARMUP = 5.

# GS450h PLN-7: localization 系の**一過性**の NG ではアラートを出さないためのデバウンス窓。
# 機序 (09-13 に rlog で確定) = modeld が 1 フレーム落とすと、その瞬間の cameraOdometry が
# valid=0 で publish され、locationd の `inputs_valid = sm.all_valid() and ...` が 1 メッセージ
# だけ False になって deviceMotion.inputsOK=0 が出る。selfdrived はこれを ET.SOFT_DISABLE で
# 拾うので **state が softDisabling に入り warningSoft (「TAKE CONTROL IMMEDIATELY」) が鳴る**。
# ところが inputsOK は次のメッセージで戻るため実際の解除には至らず、音と表示だけが残る。
# ⚠ softDisabling は ACTIVE_STATES なので `active` は 1 のまま = active の遷移では見えない。
#
# 実測 (route 062/063/064 = 計 7h、archive/probes/_alert_sound_trace.py で音まで確認):
#   鳴った 6 件のうち 5 件は deviceMotion 1 メッセージ (40-60ms)。最長は 064 seg227 の 0.47 秒で、
#   これは cameraOdometry に加えて extrinsicsCalibration まで巻き込まれた分だけ復帰が遅れたもの
#   (引き金は同じ 1 フレーム欠落)。⇒ 0.6 秒あれば実測の偽アラートは全部落ちる。
# 一方 **本物の「入力が無い」状態は起動直後に 0.5 秒以上続く**ので、この窓で分離できる。
# ⚠ soft disable 自体が 3 秒のカウントダウンを持つため、0.6 秒の遅延は安全側を実質損なわない。
LOCALIZATION_DEBOUNCE_FRAMES = int(0.6 / DT_CTRL)


class LocalizationDebounce:
  """GS450h PLN-7: NG が LOCALIZATION_DEBOUNCE_FRAMES を超えて続いたときだけ True を返す (一過性の NG は数えるだけ)。
  selfdrived は上流の条件式をそのまま over() に渡す。連続フレーム数は name ごとに持つ (12-09 に selfdrived.py から出した)。"""
  def __init__(self):
    self.frames = {}

  def over(self, name: str, bad: bool) -> bool:
    self.frames[name] = self.frames.get(name, 0) + 1 if bad else 0
    return self.frames[name] > LOCALIZATION_DEBOUNCE_FRAMES

  def reset(self):
    self.frames.clear()

# GS450h PLN-15: 1 フレーム欠けの波及で valid だけ落ちるサービス。commIssue の debounce はこの集合に限る
# (cameraOdometry → calibrationd → lagd → torqued と、locationd / paramsd / dmonitoringd)。
# ⚠ それ以外 (pandaStates / longitudinalPlan / controlsState など) の valid 落ちは今までどおり即 commIssue。
COMM_INVALID_DEBOUNCE_SERVICES = frozenset({'extrinsicsCalibration', 'lateralDelay', 'lateralTorqueParameters',
                                            'deviceMotion', 'vehicleParameters', 'driverMonitoringState'})
# 窓: calibrationd / lagd / torqued は 4Hz (sm.frame % 5) の 3 段なので、位相が悪いブートでは
# 波及が理論上最大 0.75 秒まで延びる (PLN-7 の 0.6 秒では漏れる)。実測 (archive/probes/_invalid_span.py、
# route 140-14e): 集合内だけの NG は 516 / 621 / 708ms の 3 回で 0.6 秒超えが 2 回、0.8 秒超えは 0。
COMM_INVALID_DEBOUNCE_FRAMES = int(0.8 / DT_CTRL)


def comm_issue_event(all_alive: bool, all_freq_ok: bool, invalid: set[str], frames: int):
  """catch-all の commIssue を決める (GS450h PLN-15)。返り値は (イベント or None, 新しいカウンタ)。
  alive / 周期 / 集合外の invalid は即発火し、カウンタを窓の外にラッチする
  (復帰直後に valid だけ残っても窓を数え直さない = アラートに穴を開けない)。"""
  latched = COMM_INVALID_DEBOUNCE_FRAMES + 1
  if not all_alive:
    return EventName.commIssue, latched
  if not all_freq_ok:
    return EventName.commIssueAvgFreq, latched
  if not invalid <= COMM_INVALID_DEBOUNCE_SERVICES:
    return EventName.commIssue, latched
  frames += 1
  return (EventName.commIssue if frames > COMM_INVALID_DEBOUNCE_FRAMES else None), frames
