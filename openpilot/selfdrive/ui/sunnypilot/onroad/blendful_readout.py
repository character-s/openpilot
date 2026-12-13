"""GS450h: 走行画面の Blendful の数字と矢印の表示。

上流は 2026-12-09 の sunnypilot #2172「ui: remove blendful pill」でこの表示を削除した (理由は書かれていない)。
user 12-09「表示は維持したい いまのところ。これを退けて他のを入れてきたら考える」ので、GS 側に残す。

上流の BlendfulRenderer (青い中心線) を継承し、その上に「中心へ寄せている量 [cm]・寄せる向きの矢印・バー」を足すだけ。
描画の中身は #2172 の前の blendful.py から動かしたもので、見た目も更新の順も変えていない。
使うのは mici の ModelRendererSP (import を 1 行差し替えている)。上流が別の形の表示を入れてきたら、user に伝えてこれを外すか聞く。

12-13: 同じ場所に「先行車の距離と速度」も出せるようにした。LKA スイッチで Blendful と切り替える (gs_readout_mode.py)。
  user 12-13: 会社の積車はメーターに前の車との距離と速度が出て便利。12-11 の赤信号のフライング (PLN-17) は、
  radar が交差点の向こうの車を前車にしていたのが原因で、これが見えていれば動き出す前に気づけた。
  出すのは planner と同じ radarState.leadOne (距離 dRel [m] と前車の速度 vLead)。前車が居なければ「--」。
"""
import time
import numpy as np
import raylib_nb as rl
from openpilot.common import gs_readout_mode
from openpilot.common.constants import CV
from openpilot.common.filter_simple import FirstOrderFilter
from openpilot.common.realtime import DT_MDL
from openpilot.selfdrive.ui.ui_state import ui_state
from openpilot.selfdrive.ui.sunnypilot.ui_state import UIStateSP
from openpilot.selfdrive.ui.sunnypilot.onroad.blendful import BLENDFUL_COLOR, BlendfulRenderer
from openpilot.sunnypilot.modeld_v2.blendful import LOOKAHEAD_TIME, MIN_LOOKAHEAD
from openpilot.system.ui.lib.application import gui_app, FontWeight
from openpilot.system.ui.lib.text_measure import measure_text_cached

FULL_BAR = 1.0  # m, バーが端まで伸びる寄せ量
MODE_READ_PERIOD = 0.5  # s, LKA スイッチの切り替えを読みに行く間隔
LEAD_JUMP = 5.0  # m, 前車の車間がこれ以上飛んだら別の車 = 表示の平滑化をやり直す


class BlendfulReadoutRenderer(BlendfulRenderer):
  def __init__(self, *args, **kwargs):
    super().__init__(*args, **kwargs)
    self._font = gui_app.font(FontWeight.BOLD)
    self._pull_display = FirstOrderFilter(0.0, 0.5, DT_MDL)
    self._trust_display = FirstOrderFilter(0.0, 0.5, DT_MDL)
    self._font_unit = gui_app.font(FontWeight.SEMI_BOLD)
    self._mode = gs_readout_mode.read()
    self._mode_read_t = time.monotonic()
    self._lead_d = FirstOrderFilter(0.0, 0.3, DT_MDL)
    self._lead_v = FirstOrderFilter(0.0, 0.5, DT_MDL)
    self._lead_present = False

  def update(self, renderer, max_idx: int, *map_args) -> None:
    super().update(renderer, max_idx, *map_args)
    if ui_state.sm.updated['modelDataV2SP']:
      blendful = ui_state.sm['modelDataV2SP']
      lookahead = max(ui_state.sm['carState'].vEgo * LOOKAHEAD_TIME, MIN_LOOKAHEAD)
      self._pull_display.update(blendful.blendfulCurvature * lookahead ** 2 / 2)
      self._trust_display.update(self._trust)
    if ui_state.sm.updated['radarState']:
      self._update_lead()

  def _update_lead(self) -> None:
    lead = ui_state.sm['radarState'].leadOne
    present = ui_state.sm.valid['radarState'] and lead.present
    if present and (not self._lead_present or abs(lead.dRel - self._lead_d.x) > LEAD_JUMP):
      self._lead_d.x, self._lead_v.x = lead.dRel, lead.vLead  # 新しい前車は平滑化を挟まずに出す
    elif present:
      self._lead_d.update(lead.dRel)
      self._lead_v.update(lead.vLead)
    self._lead_present = bool(present)

  def draw(self, rect: rl.Rectangle) -> None:
    super().draw(rect)
    now = time.monotonic()
    if now - self._mode_read_t > MODE_READ_PERIOD:
      self._mode, self._mode_read_t = gs_readout_mode.read(), now
    if self._mode == gs_readout_mode.LEAD:
      self._draw_lead(rect)
    elif UIStateSP.lateral_active(ui_state) and self._center_points.size:
      self._draw_readout(rect)

  def _draw_lead(self, rect: rl.Rectangle) -> None:
    """先行車の距離 [m] と速度 [km/h] を、Blendful の表示と同じ場所に 1 段で「38 m | 42 km/h」と出す。
    数字 44・単位 22 の大きさは 2 段だった時のまま、単位を数字の右に下揃えで置く (user 12-14「1 段にしてほしい」)。"""
    w, h = 320, 60
    x, y = rect.x + (rect.width - w) / 2, rect.y + 10
    value_y = y + (h - 44) / 2
    unit_y = value_y + 0.8 * (44 - 22)  # 字の下端 (大きさの約 0.8) を数字と揃える
    rl.draw_rectangle_rounded(rl.Rectangle(x, y, w, h), 0.5, 12, rl.Color(0, 0, 0, 170))
    if self._lead_present:
      speed = self._lead_v.x * (CV.MS_TO_KPH if ui_state.is_metric else CV.MS_TO_MPH)
      cols = ((f"{max(self._lead_d.x, 0.0):.0f}", "m"), (f"{max(speed, 0.0):.0f}", "km/h" if ui_state.is_metric else "mph"))
      color = rl.Color(255, 255, 255, 255)
    else:
      cols = (("--", "m"), ("--", "km/h" if ui_state.is_metric else "mph"))
      color = rl.Color(255, 255, 255, 110)
    gap = 6
    for i, (value, unit) in enumerate(cols):
      cx = x + w * (0.25 if i == 0 else 0.75)
      value_w = measure_text_cached(self._font, value, 44, 0).x
      unit_w = measure_text_cached(self._font_unit, unit, 22, 0).x
      left = cx - (value_w + gap + unit_w) / 2
      rl.draw_text_ex(self._font, value, rl.Vector2(left, value_y), 44, 0, color)
      rl.draw_text_ex(self._font_unit, unit, rl.Vector2(left + value_w + gap, unit_y), 22, 0, rl.Color(255, 255, 255, 150))
    rl.draw_rectangle(int(x + w / 2 - 1), int(y + 12), 2, int(h - 24), rl.Color(255, 255, 255, 60))

  def _draw_readout(self, rect: rl.Rectangle) -> None:
    pull, trust = self._pull_display.x, self._trust_display.x
    w, h = 190, 76
    x, y = rect.x + (rect.width - w) / 2, rect.y + 10
    cx, cy = x + w / 2, y + 30
    rl.draw_rectangle_rounded(rl.Rectangle(x, y, w, h), 0.5, 12, self._color((0, 0, 0), 170))

    text = f"{abs(pull) * 100:.0f}"
    text_w = measure_text_cached(self._font, text, 44, 0).x
    rl.draw_text_ex(self._font, text, rl.Vector2(cx - text_w / 2, cy - 24), 44, 0, self._color((255, 255, 255), 255))

    active = self._color(BLENDFUL_COLOR, np.clip(abs(pull) / 0.1, 0.0, 1.0) * 255)
    idle = self._color((255, 255, 255), 40)
    lx, rx = x + 18, x + w - 18
    rl.draw_triangle_fan([rl.Vector2(lx, cy), rl.Vector2(lx + 16, cy + 12), rl.Vector2(lx + 16, cy - 12)], 3, active if pull < 0 else idle)
    rl.draw_triangle_fan([rl.Vector2(rx - 16, cy - 12), rl.Vector2(rx - 16, cy + 12), rl.Vector2(rx, cy)], 3, active if pull > 0 else idle)

    bar = rl.Rectangle(x + 24, y + h - 16, w - 48, 6)
    rl.draw_rectangle_rounded(bar, 1.0, 6, self._color((255, 255, 255), 40))
    rl.draw_rectangle(int(cx - 1), int(bar.y - 2), 2, int(bar.height + 4), self._color((255, 255, 255), 120))
    fill = bar.width / 2 * float(np.sqrt(np.clip(abs(pull) / FULL_BAR, 0.0, 1.0)))
    if fill > 1:
      fill_x = cx if pull > 0 else cx - fill
      rl.draw_rectangle_rounded(rl.Rectangle(fill_x, bar.y, fill, bar.height), 1.0, 6,
                                self._color(BLENDFUL_COLOR, np.clip(0.3 + 0.7 * trust, 0.0, 1.0) * 255))
