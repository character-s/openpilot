"""upstream 追従で GS 450h 改造が黙って落ちていないかを検出する。

⚠ これは機能テストではない。**追従作業の事故を検出するテスト**。個々の値が正しいかは
実走で決めたことであり、ここが守るのは「**実走で決めた値が今もそこに在るか**」だけ。

sunnypilot 本家 `staging-chestnut` は orphan force-push なので、追従は毎回
「新ベースを checkout して GS 改造を cherry-pick で載せ直す」になる。そこで起きる事故が 4 種類:

1. **改造が載り漏れる** — 定数が upstream の値に戻る。⚠ 走らせるまで気づけない (静かに劣化する)
2. **上流が API を消す/改名する** — GS 側が呼んでいる関数が無くなり、実車で ImportError
3. **捨てた関数への参照が残る** — 逆方向。定義だけ消して呼び出し元が残る
4. **car 側と panda 側がズレる** — ⚠⚠ 操舵の限界値は 2 箇所に書いてある。片方だけ載ると
   panda が tx を拒否して**操舵が効かなくなる**

⚠ import は一切しない (openpilot の import は依存が重く、CI で回すと scons が要る)。
ソースを `ast` と正規表現で読んで、値がそこに在るかだけを見る。⇒ 依存は pytest だけ。

⚠⚠ **値を変えたくなったら、まず実走で確かめてからここを直すこと。**
テストを通すために値を書き換えるのは、実走で決めた根拠を捨てるのと同じ。
根拠は各定数のコメントと memory (`project_gs_steer_headroom` / `project_gs_longitudinal_tune` 等) にある。
"""

import ast
import re
from itertools import pairwise
from pathlib import Path

import pytest

# openpilot/sunnypilot/tests/ から数えて 3 つ上がリポジトリのルート
REPO_ROOT = Path(__file__).resolve().parents[3]

VALUES_PY = 'opendbc_repo/opendbc/car/toyota/values.py'
INTERFACE_PY = 'opendbc_repo/opendbc/car/toyota/interface.py'
SAFETY_H = 'opendbc_repo/opendbc/safety/modes/toyota.h'
CARCONTROLLER_PY = 'opendbc_repo/opendbc/car/toyota/carcontroller.py'
LONGCONTROL_PY = 'openpilot/selfdrive/controls/lib/longcontrol.py'
RESUME_GATE_PY = 'openpilot/selfdrive/controls/lib/resume_gate.py'  # 12-09: 発進の門 (PLN-3) を longcontrol.py から出した
DRIVE_HELPERS_PY = 'openpilot/selfdrive/controls/lib/drive_helpers.py'
LONG_MPC_PY = 'openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/long_mpc.py'
CEREAL_LOG_CAPNP = 'openpilot/cereal/log.capnp'
# acados が生成した cost 関数。STOP_DISTANCE はここに焼き付いており、実機が見るのはこちら
LONG_COST_C = 'openpilot/selfdrive/controls/lib/longitudinal_mpc_lib/c_generated_code/long_cost/long_cost_y_fun.c'
MODELD_PY = 'openpilot/sunnypilot/modeld_v2/modeld.py'
# stock 側の modeld。パッケージ電力の既定 (AM_POWER_LIMIT) はここで決まり、modeld_v2 はこのモジュールを import する
STOCK_MODELD_PY = 'openpilot/selfdrive/modeld/modeld.py'
TINYGRAD_AMDEV_PY = 'tinygrad_repo/tinygrad/runtime/support/am/amdev.py'
NNLC_PY = 'openpilot/sunnypilot/selfdrive/controls/lib/nnlc/nnlc.py'
TORQUE_EXT_BASE_PY = 'openpilot/sunnypilot/selfdrive/controls/lib/latcontrol_torque_ext_base.py'
FETCHER_PY = 'openpilot/sunnypilot/models/fetcher.py'
MICI_MODELS_PY = 'openpilot/selfdrive/ui/sunnypilot/mici/layouts/models.py'
# 12-04 追従: 上流 #39338 が toggles.py を driving.py に改名した
MICI_TOGGLES_PY = 'openpilot/selfdrive/ui/mici/layouts/settings/driving.py'
MICI_PERSONALITY_PY = 'openpilot/selfdrive/ui/mici/widgets/personality.py'
PARAMS_KEYS_H = 'openpilot/common/params_keys.h'
PANDAD_CC = 'openpilot/selfdrive/pandad/pandad.cc'
SPI_CC = 'openpilot/selfdrive/pandad/spi.cc'
# ⚠ ソースではなく **配布されるバイナリ**。C++ の改造はここに焼かれていないと実機で効かない
PANDAD_BIN = 'openpilot/selfdrive/pandad/pandad'
# 09-03 に追加 (追従 8 回目で「テストが見ていない改造」を棚卸しした分)
CARSTATE_PY = 'opendbc_repo/opendbc/car/toyota/carstate.py'
CAR_EVENTS_PY = 'openpilot/selfdrive/car/car_events.py'
LONG_PLANNER_PY = 'openpilot/selfdrive/controls/lib/longitudinal_planner.py'
RADARD_PY = 'openpilot/selfdrive/controls/radard.py'
SELFDRIVED_PY = 'openpilot/selfdrive/selfdrived/selfdrived.py'
ALERT_DEBOUNCE_PY = 'openpilot/selfdrive/selfdrived/alert_debounce.py'  # 12-06: 警告の窓の定数と comm_issue_event を selfdrived.py から出した
MODELD_HELPERS_PY = 'openpilot/selfdrive/modeld/helpers.py'
CHESTNUT_RECOVER_PY = 'openpilot/sunnypilot/modeld_v2/chestnut_recover.py'
BLENDFUL_PY = 'openpilot/sunnypilot/modeld_v2/blendful.py'
BLENDFUL_UI_PY = 'openpilot/selfdrive/ui/sunnypilot/onroad/blendful.py'  # 上流の描画 (青い中心線)
TOYOTA_COMMUNITY_DBC = 'opendbc_repo/opendbc/dbc/generator/toyota/_community.dbc'  # 12-13: SDSU の車間ボタンの位置
TOYOTA_CARSTATE_EXT_PY = 'opendbc_repo/opendbc/sunnypilot/car/toyota/carstate_ext.py'  # 12-15: Enhanced BSM の左右
TOYOTA_ENHANCED_BSM_PY = 'opendbc_repo/opendbc/sunnypilot/car/toyota/enhanced_bsm.py'
BLENDFUL_READOUT_PY = 'openpilot/selfdrive/ui/sunnypilot/onroad/blendful_readout.py'  # 12-09: 数字と矢印の表示 (GS 専用の新規ファイル)
GS_READOUT_MODE_PY = 'openpilot/common/gs_readout_mode.py'  # 12-13: LKA スイッチで表示を Blendful / 先行車に切り替える (GS 専用の新規ファイル)
MICI_MODEL_RENDERER_SP_PY = 'openpilot/selfdrive/ui/sunnypilot/mici/onroad/model_renderer.py'
PROCESS_PY = 'openpilot/system/manager/process.py'
PROCESS_CONFIG_PY = 'openpilot/system/manager/process_config.py'
MICI_SOFTWARE_PY = 'openpilot/selfdrive/ui/mici/layouts/settings/software.py'
MICI_BUTTON_PY = 'openpilot/selfdrive/ui/mici/widgets/button.py'
# ⚠ tinygrad 本体へのパッチ。上流が tinygrad を総入れ替えするたびに (09-02 に 1 回目) ここが競合する
TG_SYSTEM_PY = 'tinygrad_repo/tinygrad/runtime/support/system.py'
TG_USB_PY = 'tinygrad_repo/tinygrad/runtime/support/usb.py'
# panda の safety 本体 (opendbc 共通部)。⚠ C なので **panda ファームを焼き直さないと実機に効かない**
OPENDBC_SAFETY_H = 'opendbc_repo/opendbc/safety/safety.h'


# ---------------------------------------------------------------------------
# ソースを読むための道具 (import はしない)
# ---------------------------------------------------------------------------

def _read(rel: str) -> str:
  path = REPO_ROOT / rel
  if not path.exists():
    pytest.fail(f"{rel} が無い。上流がファイルごと移動/削除した可能性がある")
  return path.read_text(encoding='utf-8')


def _name_targets(stmt: ast.stmt) -> list[str]:
  """Assign/AnnAssign の左辺のうち単純名だけ。"""
  if isinstance(stmt, ast.Assign):
    return [t.id for t in stmt.targets if isinstance(t, ast.Name)]
  if isinstance(stmt, ast.AnnAssign) and isinstance(stmt.target, ast.Name):
    return [stmt.target.id]
  return []


def _toplevel_names(rel: str) -> set[str]:
  """モジュールのトップレベルで定義されている名前を集める。"""
  names: set[str] = set()
  for node in ast.parse(_read(rel), filename=rel).body:
    if isinstance(node, ast.FunctionDef | ast.AsyncFunctionDef | ast.ClassDef):
      names.add(node.name)
    else:
      names.update(_name_targets(node))
  return names


def _literal_in(rel: str, body: list[ast.stmt], name: str, where: str):
  """body 直下の `name = <リテラル>` を取り出す。定数が upstream の値に戻ると落ちる。"""
  for stmt in body:
    if name in _name_targets(stmt):
      try:
        return ast.literal_eval(stmt.value)
      except ValueError:
        pytest.fail(f"{rel}: {name} がリテラルでなくなっている ({ast.unparse(stmt.value)[:70]})")
  pytest.fail(f"{rel}: {where} に {name} が無い。追従で載り漏れた疑い")


def _literal(rel: str, name: str):
  """トップレベルの `name = <リテラル>`。"""
  return _literal_in(rel, ast.parse(_read(rel), filename=rel).body, name, 'トップレベル')


def _class_literal(rel: str, cls: str, name: str):
  """`class <cls>:` 直下の `name = <リテラル>` (クラス属性)。"""
  for node in ast.parse(_read(rel), filename=rel).body:
    if isinstance(node, ast.ClassDef) and node.name == cls:
      return _literal_in(rel, node.body, name, f'class {cls}')
  pytest.fail(f"{rel}: class {cls} が無い")


def _assignments_in_gs_f_branch(rel: str, attr_root: str) -> dict[str, object]:
  """`if ... LEXUS_GS_F ...:` ブロックの中の `<attr_root>.X.Y = <リテラル>` を集める。

  ⚠ GS 改造は「LEXUS_GS_F のときだけ値を差し替える」形で入っているので、
  トップレベル定数と違ってブロックごと消える落ち方をする。ブロック自体の存在も見たい。
  """
  found: dict[str, object] = {}
  for node in ast.walk(ast.parse(_read(rel), filename=rel)):
    if not isinstance(node, ast.If) or 'LEXUS_GS_F' not in ast.unparse(node.test):
      continue
    for sub in ast.walk(node):
      if not isinstance(sub, ast.Assign):
        continue
      for target in sub.targets:
        if not isinstance(target, ast.Attribute):
          continue
        chain = ast.unparse(target)
        if not chain.startswith(f'{attr_root}.'):
          continue
        try:
          found[chain.split('.')[-1]] = ast.literal_eval(sub.value)
        except ValueError:
          continue
  if not found:
    pytest.fail(f"{rel}: LEXUS_GS_F の分岐で {attr_root}.* への代入が見つからない。ブロックごと落ちた疑い")
  return found


def _c_struct_fields(rel: str, struct_name: str) -> dict[str, int]:
  """panda 安全側の C 構造体から `.field = N` を取り出す。

  ⚠ C をパースするのではなく、`= {` から対応する `}` までを切り出して指定子を拾うだけ。
  安全側の値は数値リテラル直書きなので、これで十分かつ壊れにくい。
  """
  src = _read(rel)
  start = src.find(struct_name)
  if start < 0:
    pytest.fail(f"{rel}: 構造体 {struct_name} が無い。panda 側の GS 改造が落ちている")
  brace = src.find('{', start)
  end = src.find('};', brace)
  if brace < 0 or end < 0:
    pytest.fail(f"{rel}: {struct_name} の本体を切り出せない")
  body = src[brace:end]
  fields = {m.group(1): int(m.group(2)) for m in re.finditer(r'\.(\w+)\s*=\s*(-?\d+)', body)}
  if not fields:
    pytest.fail(f"{rel}: {struct_name} に数値フィールドが無い")
  return fields


# ===========================================================================
# 1) 車両制御 (opendbc) — ⚠ 安全に直結。ここが崩れると操舵が効かなくなる
# ===========================================================================

# ⚠ 値の根拠は values.py のコメントと [[project_gs_steer_headroom]] にある。実走で決めた値。
GS_F_STEER_LIMITS = {
  'STEER_MAX': 1500,                    # EPS の hard limit。これ以上は EPS が受け付けない
  'STEER_ERROR_MAX': 900,               # Stage 4 (07-16): 750 -> 900
  'STEER_DELTA_UP': 22,                 # 12-19 user 判断: 20 -> 22 (20 で往復なし)。12-08: 17 -> 20 (09-08 に CTM の低速振動で 17 へ下げた)
  'STEER_DELTA_DOWN': 45,               # Stage 8 (08-03): 高トルク帯は fault 実績のある 45 に戻す
  'STEER_DELTA_DOWN_FAST': 50,          # 低トルク帯だけ 50
  'STEER_DELTA_DOWN_FAST_BELOW': 500,   # fault 最小事例 741 の下に余裕を取った閾値
}


@pytest.mark.parametrize(('name', 'expected'), sorted(GS_F_STEER_LIMITS.items()))
def test_gs_f_raised_steer_limits_survive(name, expected):
  actual = _assignments_in_gs_f_branch(VALUES_PY, 'self').get(name)
  assert actual == expected, f"{name} が {expected} から {actual} に変わっている (実走で決めた値)"


def test_panda_gs_f_limits_struct_survives():
  """panda 側の GS 専用リミット構造体。⚠ 消えると upstream の狭いリミットが使われる。"""
  fields = _c_struct_fields(SAFETY_H, 'TOYOTA_GS_F_TORQUE_STEERING_LIMITS')
  assert fields.get('max_torque') == 1800
  assert fields.get('max_rate_up') == 25
  assert fields.get('max_rate_down') == 50
  assert fields.get('max_torque_error') == 900
  assert fields.get('max_rt_delta') == 1500


def test_car_side_never_exceeds_panda_side():
  """⚠⚠ **これが一番大事なテスト。**

  操舵の限界値は car 側 (values.py) と panda 側 (toyota.h) の 2 箇所に書いてある。
  car 側が panda 側を 1 でも超えると、panda が tx を弾いて**操舵が出なくなる**。
  片方だけ cherry-pick された瞬間にこうなるので、値そのものより**関係**を守る。
  """
  car = _assignments_in_gs_f_branch(VALUES_PY, 'self')
  panda = _c_struct_fields(SAFETY_H, 'TOYOTA_GS_F_TORQUE_STEERING_LIMITS')

  # (car 側の名前, panda 側の名前)。car が 1 でも大きいと panda が tx を弾く
  for car_key, panda_key in (('STEER_MAX', 'max_torque'), ('STEER_DELTA_UP', 'max_rate_up'),
                             ('STEER_DELTA_DOWN', 'max_rate_down'), ('STEER_DELTA_DOWN_FAST', 'max_rate_down'),
                             ('STEER_ERROR_MAX', 'max_torque_error')):
    assert car[car_key] <= panda[panda_key], \
      f"car の {car_key} {car[car_key]} > panda の {panda_key} {panda[panda_key]} = panda が弾く"

  # max_rt_delta は 250ms (25 frames) 分の累積上限。car 側が出せる最速で埋めても超えないこと
  worst_case = 25 * car['STEER_DELTA_DOWN_FAST']
  assert worst_case <= panda['max_rt_delta'], \
    f"250ms 累積 {worst_case} > panda の max_rt_delta {panda['max_rt_delta']} = 連続クリップで弾かれる"


def test_raised_steer_limits_flag_bit_matches_between_car_and_panda():
  """⚠ フラグのビット位置が car と panda で一致していないと、リミットが切り替わらない。

  car: `RAISED_STEER_LIMITS = (16 << 8)` / panda: `16UL << TOYOTA_PARAM_OFFSET`
  ⇒ 数字の 16 が両方に在ることを見る。片方だけ変えると**黙って upstream リミットに落ちる**
  (エラーにならないので実走するまで気づけない)。
  """
  car_src = _read(VALUES_PY)
  m = re.search(r'RAISED_STEER_LIMITS\s*=\s*\((\d+)\s*<<\s*8\)', car_src)
  assert m, 'values.py に ToyotaSafetyFlags.RAISED_STEER_LIMITS が無い'

  panda_src = _read(SAFETY_H)
  p = re.search(r'TOYOTA_PARAM_RAISED_STEER_LIMITS\s*=\s*(\d+)UL\s*<<\s*TOYOTA_PARAM_OFFSET', panda_src)
  assert p, 'toyota.h に TOYOTA_PARAM_RAISED_STEER_LIMITS が無い'

  assert m.group(1) == p.group(1), \
    f"フラグのビットがズレている: car={m.group(1)} panda={p.group(1)} = リミットが切り替わらない"


def test_panda_actually_switches_limits_on_the_flag():
  """フラグを定義しただけで tx_hook が使っていない、という落ち方を防ぐ。"""
  src = _read(SAFETY_H)
  assert 'toyota_raised_steer_limits ? TOYOTA_GS_F_TORQUE_STEERING_LIMITS' in src, \
    'tx_hook が toyota_raised_steer_limits で分岐していない = GS リミットが使われない'
  assert re.search(r'toyota_raised_steer_limits\s*=\s*GET_FLAG', src), \
    'toyota_init がフラグを読んでいない = 常に false になる'
  # 12-04 追従 (opendbc の safety 二重化): モードの設定値は safety_setup (SafetySetup 構造体、declarations.h) に置く。
  # hook は 2 つのコピー (safety_a / safety_b) で 1 回ずつ走って結果を突き合わせるので、構造体の外の static に戻すと
  # 二重化の保護から外れる。メンバを落とすと c4 でファームを焼くときまでコンパイルエラーに気付けない。
  assert 'safety_setup.toyota_raised_steer_limits ? TOYOTA_GS_F_TORQUE_STEERING_LIMITS' in src, \
    'フラグが safety_setup の外にある (上流の二重化の対象から外れる)'
  assert re.search(r'^\s*bool toyota_raised_steer_limits;', _read('opendbc_repo/opendbc/safety/declarations.h'), re.MULTILINE), \
    'SafetySetup 構造体に toyota_raised_steer_limits が無い = ファームがコンパイルできない'
  assert not re.search(r'^static\s+\w+\s+toyota_\w+\s*=', src, re.MULTILINE), \
    'toyota.h に static の状態変数が戻った (二重化で 2 回更新される / 保護から外れる)'


def test_interface_sets_the_raised_limits_flag():
  """car 側がフラグを立てていなければ panda は upstream リミットのまま。"""
  src = _read(INTERFACE_PY)
  assert re.search(r'safetyParam\s*\|=\s*ToyotaSafetyFlags\.RAISED_STEER_LIMITS', src), \
    'interface.py が RAISED_STEER_LIMITS を safetyParam に立てていない'


def test_dsu_cruise_rx_check_for_mads_survives():
  """⚠ DSU_CRUISE (0x365) を RX に通していないと acc_main_on が更新されず、MADS の横が engage できない。"""
  src = _read(SAFETY_H)
  assert 'toyota_lka_unsupported_dsu_rx_checks' in src and 'TOYOTA_DSU_CRUISE_ADDR_CHECK' in src, \
    'unsupported-DSU 用の DSU_CRUISE RX check が落ちている = MADS の横が engage しなくなる'


def test_rx_check_honors_ignore_frequency_check():
  """⚠⚠ 0x365 (DSU_CRUISE) は 5Hz なので、最低頻度 (10Hz) チェックの免除 `ignore_frequency_check` が効いていないと
  rx_checks_invalid が立ちっぱなしになる → controls_allowed が立たず、main ON で即 controlsMismatch (TAKE CONTROL IMMEDIATELY)。

  10-19 追従で踏んだ: 上流の safety.h リファクタが `frequency_invalid = frequency < 10U` に変わり免除を見なくなった
  (宣言と toyota.h / chrysler / tesla の指定は残ったまま)。c4 の rlog では 0x365 を含む RX 対象 5 件とも健全なのに
  pandaStates.safetyRxChecksInvalid が 100% True だった。
  """
  # 12-04 追従 (opendbc の safety 二重化): 実行時の「10Hz 未満は無効」(frequency_invalid) は無くなり、10Hz 未満の禁止は
  # 上流のテスト (TestSafetyConfigs) 側に移った。実行時に残るのは遅延の判定だけで、免除付きの check は閾値が
  # 10 メッセージぶん (5Hz なら 2 秒) に伸びる。⇒ 見張るのは「frequency_invalid が戻ってきたら免除を見ていること」と
  # 「遅延の閾値が免除付きで頻度に合わせて伸びること」。
  src = _read(OPENDBC_SAFETY_H)
  m = re.search(r'bool frequency_invalid\s*=\s*(.*?);', src, re.DOTALL)
  if m:
    assert 'ignore_frequency_check' in m.group(1), \
      '最低頻度チェックが ignore_frequency_check を見ていない = 5Hz の DSU_CRUISE で RX 無効が立ちっぱなしになる'
  assert not re.search(r'frequency\s*<\s*10U', src) or m, \
    'safety.h に 10Hz 未満を弾く判定が別の形で入った。ignore_frequency_check の免除が効くか手で読み直すこと'
  lag = re.search(r'if \(msg_check->ignore_frequency_check\) \{(.*?)\}', src, re.DOTALL)
  assert lag and re.search(r'lag_threshold\s*=\s*10U\s*\*\s*\(1000000U\s*/\s*msg_check->frequency\)', lag.group(1)), \
    'safety.h の遅延判定の形が変わった。5Hz の DSU_CRUISE が 1 秒の閾値で遅延扱いにならないか手で読み直すこと'
  assert re.search(r'0x365, 0, 7, 5U,[^\n]*\.ignore_frequency_check = true', _read(SAFETY_H)), \
    'DSU_CRUISE (0x365) の RX check が 5Hz + 頻度免除でなくなった'


def test_sdsu_engage_cancel_suppression_survives():
  """SDSU 構成で engage 時に cancel を送らないための抑止フレーム数。"""
  assert _literal(CARCONTROLLER_PY, 'SDSU_ENGAGE_CANCEL_SUPPRESS_TX') == 2


# ===========================================================================
# 2) 縦制御
# ===========================================================================

def _scalar_np():
  """numpy の代わり (この CI は pytest しか入れない)。抜き出した関数が呼ぶスカラーの演算だけを、同じ結果になるように返す。"""
  import math
  import types

  def interp(x, xp, fp):
    if x <= xp[0]:
      return fp[0]
    for i in range(1, len(xp)):
      if x <= xp[i]:
        return fp[i - 1] + (fp[i] - fp[i - 1]) * (x - xp[i - 1]) / (xp[i] - xp[i - 1])
    return fp[-1]

  return types.SimpleNamespace(interp=interp, clip=lambda x, lo, hi: min(max(x, lo), hi), sqrt=math.sqrt,
                               min=min, array=list, inf=math.inf)


def _fake_log():
  """cereal の log の代わり (personality の enum だけ)。"""
  import types
  return types.SimpleNamespace(LongitudinalPersonality=types.SimpleNamespace(aggressive=0, standard=1, relaxed=2, moreAggressive=3))


def _exec_parts(rel: str, want: set[str], ns: dict) -> dict:
  """rel を import せず (PC と CI には cereal / capnp / acados が無い)、モジュール直下の関数・クラス・定数のうち want だけを
  取り出して ns の上で実行する。足りない依存 (np や log) は ns に代わりを入れて渡す。"""
  tree = ast.parse(_read(rel))
  nodes, found = [], set()
  for n in tree.body:
    names = {n.name} if isinstance(n, ast.FunctionDef | ast.ClassDef) else set(_name_targets(n))
    if names & want:
      nodes.append(n)
      found |= names
  assert want <= found, f'{rel} のモジュール直下に無い: {sorted(want - found)}'
  exec(compile(ast.Module(body=nodes, type_ignores=[]), rel, 'exec'), ns)
  return ns


def _resume_gate():
  """resume_gate.py は標準ライブラリだけで書いてある (openpilot を import しない) ので、そのまま読み込んで動かす。"""
  import importlib.util
  spec = importlib.util.spec_from_file_location('gs_resume_gate', REPO_ROOT / RESUME_GATE_PY)
  mod = importlib.util.module_from_spec(spec)
  spec.loader.exec_module(mod)
  return mod


class _GateParams:
  """発進の門が読む Params の代わり (走っているモデル = ChestnutActive だけ)。"""
  def __init__(self, big=False):
    self.big = big
    self.reads = 0

  def get_bool(self, key):
    assert key == 'ChestnutActive', f'発進の門が読む Params が変わった: {key}'
    self.reads += 1
    return self.big


def _stopped_gate(mod, big, has_lead=False, stop_s=2.0):
  """止まれを stop_s 秒流した (= 停止保持中の) 門を返す。100Hz、vEgoStarting 0.25 (GS の値)。"""
  params = _GateParams(big)
  gate = mod.ResumeGate(0.01, 0.25, params)
  for _ in range(round(stop_s * 100)):
    assert not gate.update(True, has_lead, 0.0), '止まれの間に門が開いた'
  return gate, params


def _frames_to_go(mod, big, has_lead, max_s=10.0):
  """停止保持から止まれを下ろし、門が開くまでのフレーム数 (100Hz)。開かなければ None。"""
  gate, _ = _stopped_gate(mod, big, has_lead)
  for i in range(round(max_s * 100)):
    if gate.update(False, has_lead, 0.0):
      return i + 1
  return None


def _load_longcontrol():
  """longcontrol.py を import せず (capnp / Params が無い) LongControl と状態遷移だけを取り出す。発進の門は resume_gate.py の実物、
  PID は feedforward をそのまま返す代役 (stopping と門の確認には要らない)。"""
  import types

  class Pid:
    def __init__(self, *args, **kwargs):
      self.neg_limit = self.pos_limit = 0.0

    def reset(self):
      pass

    def update(self, error, speed=0.0, feedforward=0.0):
      return feedforward

  ns = {'np': _scalar_np(), 'DT_CTRL': 0.01, 'PIDController': Pid, 'Params': _GateParams,
        'LongCtrlState': types.SimpleNamespace(off='off', pid='pid', stopping='stopping', starting='starting'),
        'ResumeGate': _resume_gate().ResumeGate}
  return _exec_parts(LONGCONTROL_PY, {'long_control_state_trans', 'LongControl'}, ns)


def _long_control(ns, big=True):
  """GS の値 (stopAccel -2.0、vEgoStarting 0.25) で LongControl を作る。big = 走っているモデル (ChestnutActive)。"""
  import types
  cp = types.SimpleNamespace(longitudinalTuning=types.SimpleNamespace(kiBP=[0.], kiV=[0.]), stopAccel=-2.0,
                             deprecated=types.SimpleNamespace(vEgoStarting=0.25))
  return ns['LongControl'](cp, types.SimpleNamespace(enableGasInterceptor=False), params=_GateParams(big))


def _car_state(v=0.0, standstill=True, brake=False):
  import types
  return types.SimpleNamespace(vEgo=v, aEgo=0.0, brakePressed=brake, standstill=standstill,
                               cruiseState=types.SimpleNamespace(standstill=False))


def test_pln3_auto_resume_survives():
  """PLN-3: 先頭停止からの自動発進。⚠ big model 限定なのが仕様 (small では None = 無効)。

  12-09: 判定は resume_gate.py (ResumeGate) へ出した。longcontrol.py は門を作って毎フレーム呼ぶだけ。
  """
  # 12-09 (user 判断「両方縮めて配る」): 前車あり 0.5 -> 0.3、前車なし・big 1.5 -> 1.0。10-19 以降の 163 走行を archive/probes/_pln3_go_timer.py で
  # 数え、この窓でも余計に発進する場面が無いことを確かめた。⚠ 前車ありは今のモデル (FTMV1.1) での話 = モデルを替えたら数え直す
  assert _literal(RESUME_GATE_PY, 'PLN3_GO_SUSTAIN_LEAD') == 0.3, '前車ありの窓が 0.3s から変わっている (12-09 に 0.5 -> 0.3)'
  assert _literal(RESUME_GATE_PY, 'PLN3_LEAD_SUSTAIN') == 1.0
  assert _literal(RESUME_GATE_PY, 'PLN3_GO_SUSTAIN_NOLEAD') is None, \
    'small model で自動発進が有効になっている。big 限定が仕様'
  assert _literal(RESUME_GATE_PY, 'PLN3_GO_SUSTAIN_NOLEAD_BIG') == 1.0, \
    '青発進 sustain が 1.0s から変わっている (08-26 に 2.0 -> 1.5、12-09 に 1.0。163 走行で門が止めた GO の最長は 0.75s)'
  # 上流ファイル側の形 (追従で落ちやすい所): 門を作る・毎フレーム呼ぶ・stopping から出る条件に入れる・hasLead を渡す
  src = _read(LONGCONTROL_PY)
  assert 'self.resume_gate = ResumeGate(DT_CTRL, CP.deprecated.vEgoStarting, params or Params())' in src, \
    'LongControl が発進の門を作っていない (周期・vEgoStarting・Params の渡し方が変わった)'
  assert 'resume_ok = self.resume_gate.update(should_stop, has_lead, CS.vEgo)' in src, 'longcontrol が発進の門を毎フレーム呼んでいない'
  assert 'if starting_condition and resume_ok:' in src, \
    'stopping から pid へ出る条件に門が入っていない = 止まれが 1 フレーム下りただけで発進する'
  assert 'resume_ok=resume_ok)' in src, '状態遷移に門の結果を渡していない'
  assert 'has_lead=long_plan.hasLead' in _read('openpilot/selfdrive/controls/controlsd.py'), \
    'controlsd が hasLead を longcontrol に渡していない = 前車ありの発進まで前車なしの窓 (1.0s / 無効) になる'


def test_pln3_resume_gate_waits_for_sustained_go():
  """PLN-3 の挙動: 止まれが下りた状態が続いて初めて門が開く。窓は前車の有無と走っているモデルで決まる。"""
  mod = _resume_gate()
  for big in (False, True):
    n = _frames_to_go(mod, big, has_lead=True)
    assert n is not None and 29 <= n <= 31, f'前車ありの発進が {n} フレーム (0.3 秒 = 30 のはず。big={big})'
  n = _frames_to_go(mod, True, has_lead=False)
  assert n is not None and 99 <= n <= 101, f'前車なし・big の発進が {n} フレーム (1.0 秒 = 100 のはず)'
  assert _frames_to_go(mod, False, has_lead=False) is None, 'small model が前車なしで自動発進した (big 限定が仕様)'


def test_pln3_resume_gate_restarts_when_go_flickers():
  """止まれが 1 フレームでも戻ったら数え直す。10-19 以降の 163 走行で門が止めた GO の最長は 0.75 秒 = 何度来ても出ない。"""
  mod = _resume_gate()
  gate, _ = _stopped_gate(mod, big=True)
  for _ in range(5):
    outs = [gate.update(False, False, 0.0) for _ in range(75)]
    assert not any(outs), '0.75 秒の GO で門が開いた (前車なし 1.0 秒の窓が効いていない)'
    assert not gate.update(True, False, 0.0)


def test_pln3_resume_gate_ignores_brief_lead():
  """hasLead が 1 秒続くまでは前車ありの短い窓 (0.3 秒) を使わない (一瞬だけ現れる幽霊 lead で出ない)。"""
  mod = _resume_gate()
  gate, _ = _stopped_gate(mod, big=False)   # small・前車なし = 自動発進しない状態
  outs = [gate.update(False, True, 0.0) for _ in range(90)]
  assert not any(outs), '0.9 秒しか続いていない lead で門が開いた'
  outs = [gate.update(False, True, 0.0) for _ in range(15)]
  assert any(outs), 'lead が 1 秒続いても前車ありの窓に切り替わらない'
  gate.update(False, False, 0.0)            # lead が 1 フレーム消えたら数え直し
  outs = [gate.update(False, True, 0.0) for _ in range(90)]
  assert not any(outs), 'lead が途切れたのに持続を数え直していない'


def test_pln3_resume_gate_follows_the_running_model():
  """走っているモデルは起動時でなく走行中の ChestnutActive (1Hz) で決める。

  ⚠ big のロードは約 80 秒かかるので走行中に立つ。eGPU が落ちれば modeld は small に戻る (ChestnutActive も下りる)。
  """
  mod = _resume_gate()
  gate, params = _stopped_gate(mod, big=False)
  outs = [gate.update(False, False, 0.0) for _ in range(300)]
  assert not any(outs), 'small のうちに前車なしで門が開いた'
  params.big = True    # big がロードできた
  outs = [gate.update(False, False, 0.0) for _ in range(101)]
  assert any(outs), 'big に替わって 1 秒たっても門が開かない (ChestnutActive を走行中に読み直していない)'
  params.big = False   # eGPU が落ちて small に戻った
  outs = [gate.update(False, False, 0.0) for _ in range(101)]
  assert not outs[-1], 'small に戻って 1 秒たっても門が開いたまま'
  assert 5 <= params.reads <= 8, f'ChestnutActive を 7 秒で {params.reads} 回読んだ (1Hz のはず。100Hz の制御ループで毎フレーム読まない)'


def test_pln3_resume_gate_lets_a_moving_car_go():
  """例外: もう動いている (ドライバーがアクセルで出た) ときは、止まれが下りていれば窓を待たない。通さないと stopping がブレーキを引きずる。"""
  mod = _resume_gate()
  gate, _ = _stopped_gate(mod, big=False)   # small・前車なし = 窓では決して開かない状態
  assert gate.update(False, False, 0.5), '動いているのに門が閉じたまま'
  assert not gate.update(True, False, 0.5), '止まれが立っているのに門が開いた'
  assert not gate.update(False, False, 0.25), 'vEgoStarting ちょうどで開いた (超えたときだけ)'


def test_low_speed_override_skips_track_slower_than_lead():
  """10-28: 停止中に前車より近い静止 radar 反射 (modelProb 0) が lead に残り、前車が出ても発進しなかった (10e seg 14)。

  上流の low_speed_override は 4m/s 未満で vision の確認なしに一番近い track を採る。vision の前車より 1m/s 以上遅い
  track は前車ではないので採らない。両方止まっているときは上流どおり (停止中に前の物へ詰めない)。
  """
  assert _literal(RADARD_PY, 'LOW_SPEED_OVERRIDE_SPEED_GAP') == 1.0
  src = _read(RADARD_PY)
  assert re.search(r'slower_than_lead = lead_prob > \.5 and lead_msg\.v\[0\] - \(v_ego \+ closest_track\.vRel\) > LOW_SPEED_OVERRIDE_SPEED_GAP', src), \
    'radard の low_speed_override の「前車より遅い track は採らない」が落ちている'
  assert re.search(r'if not slower_than_lead and \(\(not lead_dict\[.present.\]\) or', src), \
    'slower_than_lead が差し替えの判定に使われていない'


def _load_radard_match():
  """radard を import せず (PC では cereal が無い) match_vision_to_track と、それが読む定数だけを取り出して実行する。"""
  import math
  import types
  tree = ast.parse(_read(RADARD_PY))
  want = {'RADAR_TO_CAMERA', 'STATIONARY_TRACK_SPEED', 'MOVING_LEAD_SPEED', 'MOVING_LEAD_RATIO', 'laplacian_pdf', 'match_vision_to_track'}
  nodes = [n for n in tree.body if (isinstance(n, ast.FunctionDef) and n.name in want) or
           (isinstance(n, ast.Assign) and any(isinstance(t, ast.Name) and t.id in want for t in n.targets))]
  assert len(nodes) == len(want), 'match_vision_to_track / laplacian_pdf / 定数がモジュール直下に無い'
  ns = {'math': math, 'capnp': types.SimpleNamespace(_DynamicStructReader=object), 'Track': object}
  exec(compile(ast.Module(body=nodes, type_ignores=[]), RADARD_PY, 'exec'), ns)
  return ns


def test_match_skips_stationary_track_for_moving_lead():
  """12-04: カーブ・右左折の途中で、止まっている物が一瞬だけ前車として選ばれ、指令が -3.0 まで落ちた (186 seg 11 / 18 / 20)。

  前車が横へずれて前車の radar 点が消えると、モデルはまだ前車を見ているので、残った止まっている点のどれかが当たる。
  上流の vel_sane は「速度差 10 m/s 未満」なので、前車が 36km/h 未満だと止まっている点も通る。
  ⇒ 止まっている点 (1 m/s 未満) は、モデルが前車を「自車と一緒に流れている」(4 m/s 超、かつ自車の 0.6 倍超) と見ている間は当てない。
    当てなければモデルだけの lead に落ちる。
  ⚠ 境目の根拠は 608 分の再生 (openpilot repo の archive/probes/_radard_match_replay.py、候補 vel4+rel0.6)。変えるなら数え直すこと:
    - 速度 4 m/s: 上げると 186 seg 11 が残る (モデルの前車 4.6-4.9 m/s)、3 m/s に下げると 13m 先の本物の止まった車を 0.2 秒落とす。
      30m 以内・正面の本物の止まった車を、モデルは 99% の時間 2.4 m/s 以下と見ていた
    - 比 0.6: 3 場面の比は 0.84-1.25、30m より先の本物の止まった車は最大 0.46。比が無いと 50m 以上先の止まった車を計 1 秒落とす
  ⚠ 確率の比べ方 (積が 0 に潰れると先頭の点が選ばれる) は上流のまま。対数で比べる案は得が小さく、動いている点を落とす側だった。
  """
  import types
  assert _literal(RADARD_PY, 'STATIONARY_TRACK_SPEED') == 1.0
  assert _literal(RADARD_PY, 'MOVING_LEAD_SPEED') == 4.0
  assert _literal(RADARD_PY, 'MOVING_LEAD_RATIO') == 0.6
  assert re.search(r'if dist_sane and vel_sane and not stationary_vs_moving_lead:', _read(RADARD_PY)), \
    'stationary_vs_moving_lead が照合の判定に使われていない'

  match = _load_radard_match()['match_vision_to_track']
  cam = _literal(RADARD_PY, 'RADAR_TO_CAMERA')

  def point(d, y, v_abs, v_ego):
    return types.SimpleNamespace(dRel=d, yRel=y, vRel=v_abs - v_ego)

  def lead(d, y_radar, v, y_std=1.0):   # モデルの y は左が正 (radar の yRel と逆向き)。x / v の std は実機どおり上限張り付き
    return types.SimpleNamespace(x=[d + cam], y=[-y_radar], v=[v], xStd=[59874.14], yStd=[y_std], vStd=[59874.14])

  v_ego = 5.6   # 20 km/h
  ghost = point(14.4, -3.3, 0.0, v_ego)
  # 186 seg 11 34.75s: 前車 (10.7m 先・横 -4.0・19 km/h) の点が消え、横位置の近い止まった点だけが残った
  assert match(v_ego, lead(10.7, -4.0, 5.28, y_std=48.0), {6662: ghost}) is None
  # 186 seg 18 0.1s: 横位置の std が 0 で確率が全部 0 に潰れ、先頭の点 (正面の止まった物) が選ばれていた
  first = point(15.7, -0.7, -0.3, 8.3)
  assert match(8.3, lead(17.6, 6.1, 7.2, y_std=0.002), {11108: first, 11124: point(22.1, -1.5, -3.3, 8.3)}) is None
  # モデルの前車も止まりかけ (4 m/s 以下) なら、止まっている点は上流どおり当てる
  assert match(v_ego, lead(10.7, -4.0, 3.9, y_std=48.0), {6662: ghost}) is ghost
  wall = point(30.0, 0.0, 0.0, v_ego)
  assert match(v_ego, lead(30.0, 0.0, 0.2), {1: wall}) is wall
  # 175 seg 2 31.6s: 51m 先の止まった車。モデルは 17.8 km/h と見ているが、自車 (46 km/h) の 0.39 倍 = 流れてはいない → 当てる
  far = point(51.5, -0.4, 0.0, 12.75)
  assert match(12.75, lead(57.1, -0.4, 4.94), {1: far}) is far
  # 比だけ超えても 4 m/s 以下なら当てる (16e seg 14: 13m 先の止まった車、モデル 3.4 m/s。自車が遅ければ比は超える)
  near = point(13.5, 0.0, 0.0, 4.5)
  assert match(4.5, lead(13.1, 0.0, 3.44), {1: near}) is near
  # 動いている点は上流どおり (前車の点がある間は前車が選ばれる)
  car = point(9.8, -4.2, 5.5, v_ego)
  assert match(v_ego, lead(10.7, -4.0, 5.28, y_std=48.0), {6662: ghost, 6658: car}) is car


def test_pln1_5_stop_threshold_survives():
  """PLN-1_5: chestnut 移行で CP.vEgoStopping が読まれなくなったので should_stop に直書きした値。

  ⚠ ここが 0.3 に戻ると停止が手前で緩み、**停止線を越えてから止まる**ようになる。
  """
  should_stop = _exec_parts(DRIVE_HELPERS_PY, {'should_stop'}, {})['should_stop']
  assert should_stop(0.35, 0.0), '0.35 m/s で止まれにならない = 停止閾値が上流の 0.3 に戻った (PLN-1_5 は 0.4)'
  assert not should_stop(0.45, 0.0), '0.45 m/s で止まれになる = 停止閾値が 0.4 より上がった'
  assert not should_stop(0.35, 0.2), '加速を求めているのに止まれになる'
  assert 'PLN-1_5' in _read(DRIVE_HELPERS_PY), 'PLN-1_5 の由来コメントが消えている (なぜ 0.4 なのかが失われる)'


def test_stopping_ramp_rates_survive():
  """stopping 状態でブレーキを詰める速度。standstill は GS 独自 (5.0)、走行中は 0.15
  (10-19 に 1.0 -> 0.3、user「毎回カックンしなくてよい」。12-14 に 0.3 -> 0.15、user「距離は取れているのでもっとスムーズに」)。

  ⚠ 上流はここを `output_accel -= 1.0 * DT_CTRL` の 1 行で書くので、追従のたびに
  standstill 分岐ごと消えやすい。消えるとホールド力が育たずクリープで動く (2026-07-07 の症状)。
  ⚠ 走行中側を下げると停止直前の詰めが遅くなり「じりじり」が伸びる。2026-09-04 の実測
  (2.3h / 41 停止) では 0.2 のとき突入 accel -0.15 の場面で 1.75s / 48cm かかっていた。
  """
  lc = _long_control(_load_longcontrol())
  limits = (-3.5, 2.0)
  # 10-19: 走行中は 1.0 -> 0.3。モデルが手前で十分な距離を取るようになったので、停止距離を稼ぐ 1.0 は不要
  # (止まる瞬間の指令が -0.96 まで深まるのがカックンの正体)。7 route / 54 停止で中央値 +3cm / +0.2s
  out = [lc.update(True, _car_state(1.0, standstill=False), 0.0, True, limits) for _ in range(100)]
  assert lc.long_control_state == 'stopping'
  # 12-14: 0.3 -> 0.15 (9 route / 127 停止の試算で止まる瞬間の指令 -0.68 -> -0.59、+1cm / +0.06s)
  assert abs(out[-1] - -0.15) < 0.01, f'走行中に止まれが立って 1 秒後の指令が {out[-1]:.2f} (12-14 から 0.15 m/s^2/s で深める)'
  # 止まったら 5.0 m/s^2/s で保持力 (stopAccel -2.0) まで詰め、そこで止まる
  start = out[-1]
  out = [lc.update(True, _car_state(0.0), 0.0, True, limits) for _ in range(60)]
  # 開始値 (走行中側の値で変わる) から 10 フレームで 0.45 以上深まること = 4.5 m/s^2/s 超 (上流の 1.0 なら 0.1 しか深まらない)
  assert out[9] < start - 0.45, (f'停止して 0.1 秒後の指令が {out[9]:.2f} (開始 {start:.2f}) = 保持力が育つのが遅い ' +
                                 '(GS は 5.0 m/s^2/s。上流の 1.0 だとクリープで動く)')
  assert -2.06 <= out[-1] <= -2.0, f'保持力が {out[-1]:.2f} で止まった (stopAccel -2.0 のはず)'


def test_longcontrol_holds_stopping_until_the_resume_gate_opens():
  """longcontrol を通して見る: 止まれが下りても、発進の門 (PLN-3) が開くまでは stopping のまま保持力を保つ。"""
  limits = (-3.5, 2.0)

  def frames_to_pid(big, brake=False, n=400):
    lc = _long_control(_load_longcontrol(), big)
    for _ in range(200):
      lc.update(True, _car_state(), 0.0, True, limits)
    assert lc.long_control_state == 'stopping'
    for i in range(n):
      out = lc.update(True, _car_state(brake=brake), 0.5, False, limits)
      if lc.long_control_state == 'pid':
        return i + 1
      assert out <= -2.0, f'門が開く前に保持力が抜けた ({out:.2f})'
    return None

  n = frames_to_pid(big=True)
  assert n is not None and 99 <= n <= 101, f'前車なし・big の発進が {n} フレーム (1.0 秒 = 100 のはず)'
  assert frames_to_pid(big=False) is None, 'small model が前車なしで stopping を抜けた'
  assert frames_to_pid(big=True, brake=True) is None, 'ブレーキを踏んでいるのに stopping を抜けた (上流の条件が落ちた)'


def test_stop_distance_matches_compiled_cost():
  """STOP_DISTANCE は **コンパイル時定数**。Python 側だけ変えても実機は変わらない。

  gen_long_ocp() が casadi の式に埋め込み、acados が吐いた C に焼き付く。この repo は
  生成済み C と .so を同梱し root の `prebuilt` でビルドを飛ばすので、再生成は起きない。

  ⚠ 過去に Python 側だけ変えて、実機の MPC が一度もその値を見ていなかった事故がある。
    ここが落ちたら「定数を書き換えれば効く」と思い込む前に、c_generated_code を
    再生成する経路があるのかを先に確かめること。
  """
  py_val = _literal(LONG_MPC_PY, 'STOP_DISTANCE')
  src = _read(LONG_COST_C)
  # desired_dist = v^2/(2*COMFORT_BRAKE) + t_follow*v + STOP_DISTANCE
  # 生成コードでは t_follow*v を足した直後の定数がそれ:
  #   a4=(a4*a2); a3=(a3+a4); a4=<STOP_DISTANCE>; a3=(a3+a4);
  m = re.search(r'a4=\(a4\*a2\);\s*a3=\(a3\+a4\);\s*a4=([0-9.]+);', src)
  assert m, f'{LONG_COST_C}: cost 式の形が変わった。手で読み直すこと'
  c_val = float(m.group(1))
  assert c_val == py_val, (
    f'long_mpc.py の STOP_DISTANCE={py_val} に対しコンパイル済み cost は {c_val}。'
    + 'Python 側の変更は実機に効かない。停止位置を動かすなら EXTRA_STOP_DISTANCE を使う')


def test_more_aggressive_personality_survives():
  """10-10 追加: 4 段目の personality `moreAggressive` (@3、T_FOLLOW 1.0s、user「MORE aggressive が欲しい」)。

  ⚠ enum に足しただけだと selfdrived が範囲外として 0-2 に丸める / 車間ボタンが 3 段で回る / 画面に出ない、の
  どれかで死ぬので、通り道を全部見る。⚠ t_follow は MPC の実行時パラメータ (params[:,4]) なので
  STOP_DISTANCE と違ってコンパイル済み C を作り直さなくても効く (ここも崩れていないことを見る)。
  """
  assert re.search(r'^\s*moreAggressive @3;', _read(CEREAL_LOG_CAPNP), re.MULTILINE), 'log.capnp から moreAggressive @3 が消えた'
  mpc = _read(LONG_MPC_PY)
  m = re.search(r'personality==log\.LongitudinalPersonality\.moreAggressive:\s*\n(?:\s*#.*\n)*\s*return ([0-9.]+)\n\s*else:', mpc)
  assert m, 'get_T_FOLLOW に moreAggressive の分岐が無い (NotImplementedError で plannerd が落ちる)'
  assert float(m.group(1)) == 1.0
  assert mpc.count('LongitudinalPersonality.moreAggressive') == 2, 'get_jerk_factor / get_T_FOLLOW の両方に要る'
  assert 'self.params[:,4] = t_follow' in mpc, 't_follow が実行時パラメータで渡っていない = コンパイル済み C を作り直さないと効かない'
  # 12-13: 車間ボタンは personality を回さなくなった (走行画面の表示の切り替え。test_distance_button_toggles_readout_not_personality)。
  #   moreAggressive は設定画面の専用ウィジェットで選ぶ (下の 2 つ)
  # 10-15: 設定画面は専用ウィジェット。表示は上から車間の短い順、保存値は enum 番号 (表示 index とは別)
  # 10-19: upstream #39100 に合わせて名前は "following distance" → 12-04: upstream #39218 で "driving personality" に戻った
  assert 'PersonalityToggle("driving personality", "LongitudinalPersonality"' in _read(MICI_TOGGLES_PY), \
    '専用ウィジェットでない (BigMultiParamToggle は 4 個目の pill が下端に食い込む)'
  assert 'set_personality(personality)' in _read(MICI_TOGGLES_PY), '車間ボタンで変えたときに画面が追従しない'
  assert _literal(MICI_PERSONALITY_PY, 'PERSONALITY_LABELS') == ("more aggressive", "aggressive", "standard", "relaxed")
  assert _literal(MICI_PERSONALITY_PY, 'PERSONALITY_VALUES') == (3, 0, 1, 2), '表示と保存値 (enum 番号) の対応が崩れた'
  # 12-04 追従: 走行画面の車間バー (上流 #39456 で新設、3 本)。上流の式 personality + 1 のままだと moreAggressive (3) が
  # relaxed と同じ 3 本 = 一番離す表示になる。上流は同時に mici の personality 変更アラートも消した (#39327) ので、
  # 画面で段を読めるのはこのバーだけ
  assert 'bars = 0 if personality == MORE_AGGRESSIVE else personality + 1' in _read('openpilot/selfdrive/ui/mici/onroad/long_indicator.py'), \
    '車間バーが moreAggressive を一番離す段として描く (上流の式のまま)'
  # 10-10: more aggressive だけ巡航の加速上限を上乗せ (全速度 1.25 倍)。10-19 追従で一度外したが、PLN-9 で旧版テーブルごと戻した
  # 12-04 user 判断「高速なほど今の上限に近づけるが少し下げ、低速は stock に近づける」: 停止は表のまま、108km/h 以上で 1.2 倍
  bp = _literal(LONG_PLANNER_PY, 'MORE_AGGRESSIVE_ACCEL_SCALE_BP')
  scale = _literal(LONG_PLANNER_PY, 'MORE_AGGRESSIVE_ACCEL_SCALE_V')
  assert bp == [0., 30.] and scale == [1.0, 1.2], 'more aggressive の上乗せが変わった (値は user 判断。変えるなら確認)'
  assert scale[0] == 1.0 and scale == sorted(scale) and scale[-1] < 1.25, '低速は表のまま・高速ほど上乗せ・旧 1.25 倍より下、が崩れた'
  planner = _read(LONG_PLANNER_PY)
  assert re.search(r'if personality == log\.LongitudinalPersonality\.moreAggressive:\s*\n\s*scale = float\(np\.interp\(v_ego, ' +
                   r'MORE_AGGRESSIVE_ACCEL_SCALE_BP, MORE_AGGRESSIVE_ACCEL_SCALE_V\)\)\s*\n\s*max_accel = min\(max_accel \* scale, ACCEL_MAX\)',
                   planner), 'more aggressive の上乗せが速度連動で掛かっていない'


def test_every_personality_switch_handles_more_aggressive():
  """11-06: upstream #2089 (accel_boost.get_boost_max) が 3 段だけで NotImplementedError を投げ、moreAggressive の c4 で
  plannerd が起動直後に落ちた (engage 不可)。personality で分岐して投げる関数が上流で増えても拾えるよう、全部を見る。"""
  raise_line = 'raise NotImplementedError("Longitudinal personality not supported")'
  missing = []
  for sub in ('openpilot/selfdrive', 'openpilot/sunnypilot'):
    for path in (REPO_ROOT / sub).rglob('*.py'):
      text = path.read_text(encoding='utf-8', errors='ignore')
      n_raise = text.count(raise_line)
      if n_raise and text.count('LongitudinalPersonality.moreAggressive') < n_raise:
        missing.append(str(path.relative_to(REPO_ROOT)))
  assert not missing, f'moreAggressive の分岐が足りない (plannerd などが NotImplementedError で落ちる): {missing}'


def test_pln9_e2e_only_caps_when_decelerating():
  """PLN-9 (10-19 user 判断「B」): e2e は減速・停止したい場面だけ min の候補。加速は旧版テーブルの巡航候補で決める。

  上流 0.11.3 (Autospeed) は e2e を常に候補に入れるので、lead なし加速がモデル任せになる
  (route 0f6: 36-54km/h で設定速度まで 17km/h あっても aTarget p50 0.09)。⚠ 低速 (<18km/h) は計画が加速を描かない限り
  e2e を残す (PLN-11b) = 外すと lead なしの赤信号で巡航候補が加速を出す。⚠ モデルを替えたら見直す。
  """
  src = _read(LONG_PLANNER_PY)
  assert _literal(LONG_PLANNER_PY, 'A_CRUISE_MAX_VALS') == [1.6, 1.2, 0.8, 0.6], '巡航候補の上限が旧版テーブルでない'
  assert _literal(LONG_PLANNER_PY, 'E2E_LOW_V') <= 5.0, '低速で e2e を外すと lead なしの赤信号で加速しうる'
  assert 'def e2e_wants_decel(' in src, 'e2e を減速時だけ候補にする判定が落ちた = 上流どおり常に e2e が加速を抑える'
  assert re.search(r'if use_e2e:\s*\n\s*candidates\.append\(\(output_a_target_e2e', src), \
    'e2e を条件付きで候補に足す形が崩れた'
  assert 'if e2e_should_stop or e2e_accel < E2E_DECEL_GATE:' in src, 'e2e の止まれ判定で候補に入れる条件が落ちた (停止に必須)'
  assert "sm['controlsState'].curvature" in src, 'カーブ中の総加速度制限 (旧版) が落ちた'
  # 12-04 追従: 上流 #39266 は巡航候補に 1 秒フィルタ (smooth_value) を入れた。GS の巡航候補は旧版テーブル + ジャーク制限のまま
  # にしてある (入れると立ち上がりが遅くなる = user 10-20「発車後アクセルが弱い」の向き)。下限の a_target_prev (#39127) は上流どおり
  assert 'smooth_value(' not in src, '巡航候補に上流の 1 秒フィルタが入った = 加速の立ち上がりが遅くなる。入れるなら user に確認'
  # 12-09: 速度は上流 #39589 どおり計画速度 (v_desired_filter.x) を渡す (user 判断「入れて配る」)。実速度に戻すなら user に確認
  assert re.search(r'get_cruise_accel\(v_cruise, self\.v_desired_filter\.x, a_cruise_prev, prev_output_a_target, self\.dt,\s*\n\s*personality,', src), \
    '巡航候補の呼び出しが GS の形でない (計画速度 / 今の指令からの立ち上げ / personality / カーブ制限のどれかが落ちた)'
  # 止まれの判定 (PLN-11a) は実速度のまま: 計画速度に替えると停止中の発進の門が動く (再生で確かめていない)
  assert 'cruise_should_stop = should_stop(v_ego, get_cruise_target(v_cruise, v_ego, personality,' in src, \
    '巡航候補の止まれの判定が実速度でなくなった'
  assert 'target_accel = get_cruise_target(v_cruise, v_ego, personality, curvature, curve_offset, a_min)' in src, \
    '巡航候補の目標が旧版テーブルを通っていない / カーブ減速 (PLN-16) が目標に渡っていない'
  # 12-04 追従: 上流 #39307 のカーブ減速 (curve_offset) を e2e に足すと GS の門と噛み合わない。新旧の planner を同じ入力で回すと、
  # lead なしで -0.3 から -2.0 へ 1 フレームで落ち (足した値が E2E_ACCEL_PATH_GATE を割って PLN-11c の床が外れる)、lead ありでは
  # 普段候補に無い e2e が min を取って指令が 1.0 前後落ちた。⇒ e2e には足さない
  assert "output_a_target_e2e = sm['modelV2'].action.desiredAcceleration\n" in src, \
    'e2e 候補にモデルの値以外が足されている (上流のカーブ減速は巡航候補に乗せる。e2e に足すと門と噛み合わない)'
  # PLN-16 (12-04 user 判断「SCC Vision でなく上流のカーブ減速を使う・深さは今と同じ -0.3」): 巡航候補の目標に乗せ、-0.3 で止める。
  # SCC Vision が ON の間は上流の SP 層が 0 を返す実装に差し替える (= SCC Vision の設定で切り替わる)
  assert "curve_offset = self.curve_speed.update(sm['modelV2'], sm['vehicleParameters'].roll)" in src, \
    '上流のカーブ減速を呼んでいない (SCC Vision を切るとカーブで何も減速しなくなる)'
  assert 'return min(target, max(target + curve_offset, A_CRUISE_MIN))' in src, \
    'カーブ減速が巡航候補の目標に乗っていない / 深さの床が変わった (-0.3 は user 判断。変えるなら確認)'
  assert re.search(r"personality, sm\['controlsState'\]\.curvature, curve_offset, a_cruise_min\)\n", src), \
    '巡航候補の計算にカーブ減速を渡していない / forceDecel のときの下限 (上流 #39574) を渡していない'
  # ⚠ ジャーク制限の後 (min の候補) で足すと、PLN-9 の立ち上げ直しと噛み合って指令が鋸歯になる (ハーネスで確認: 追従 +0.2 で 0.45 の段差)
  assert '(self.a_cruise, LongitudinalPlanSource.cruise, cruise_should_stop)' in src, \
    '巡航候補が self.a_cruise でない (カーブ減速を min の所で足すと指令が鋸歯になる。目標 get_cruise_target に乗せること)'
  # 止まれの判定はカーブ減速を入れない目標で (PLN-11a)
  assert "cruise_should_stop = should_stop(v_ego, get_cruise_target(v_cruise, v_ego, personality, sm['controlsState'].curvature))" in src, \
    '止まれの判定にカーブ減速が入った (PLN-11a の判定はカーブ減速なしの目標で)'
  assert 'self.accel_boost.update(sm, output_a_target_e2e, 0.0)' in src, \
    'ブーストにカーブ減速を渡している = 発進直後の右左折で e2e 候補のブースト分が 1 フレームで抜ける'
  assert 'self.curve_speed = NoCurveSpeed() if scc_curves else CurveSpeed(self.dt)' in \
    _read('openpilot/sunnypilot/selfdrive/controls/lib/longitudinal_planner.py'), \
    'SCC Vision が ON のとき上流のカーブ減速を止める切り替えが上流の SP 層から消えた = 両方が同時に減速する'
  assert "'vehicleParameters'" in _read('openpilot/selfdrive/controls/plannerd.py'), \
    'plannerd が vehicleParameters を購読していない = roll を読めず plannerd が落ちる'
  # 12-04 追従: 上流の加速ブーストは、モデルが止まれ (action.shouldStop) と言っている間は乗せない (旧 sunnypilot ブーストと同じ
  # 条件)。PLN-10 がモデルの止まれを外して出るとき、e2e 候補はこれで PLAN_GO_ACCEL の 0.5 のままになる (乗せると 0.9)。
  # ⚠ 指令が 0.5 で走り続けるわけではない: 計画が加速を描けば PLN-11b で e2e が候補から外れ、巡航候補に移る。
  # 非有限は捨てて作り直す: 上流のフィルタは NaN を 1 枚食うと e2e 候補が min から外れたまま、+inf だとブースト最大のまま固着する。
  # +inf は戻り値が有限なので、フィルタの中身も見ること
  boost = (r'if not np\.all\(np\.isfinite\(\[boosted_a_target_e2e, self\.accel_boost\.plan_ahead_filter\.x, ' +
           r'self\.accel_boost\.bias_filter\.x\]\)\):\s*\n\s*self\.accel_boost\.reset\(\)\s*\n' +
           r"\s*elif not sm\['modelV2'\]\.action\.shouldStop:\s*\n\s*output_a_target_e2e = boosted_a_target_e2e")
  assert re.search(boost, src), \
    '加速ブーストの受け方が崩れた (モデルが止まれの間に乗る / 非有限で固着する)'
  ab = _read('openpilot/selfdrive/controls/lib/accel_boost.py')
  assert 'self.plan_ahead_filter' in ab and 'self.bias_filter' in ab, \
    '上流の AccelBoost のフィルタ名が変わった = planner の非有限ガードが AttributeError で plannerd ごと落ちる'


def test_pln10_plan_go_survives():
  """PLN-10 (10-19): lead なしの停止で、計画速度が動いたら e2e の止まれを外す (action ヘッドが青でも止まれのまま)。

  ⚠ 赤信号でも計画が跳ねることがある (0dc で 1.41 m/s) = 赤で出る可能性を承知で入れている (user「L2 なので有効でよい」
  「偽陽性は許容する」)。閾値 0.1 m/s = 81 停止で早く出られる 57 / 赤で許可 2 / 救えない 22 (20Hz 評価)。
  持続の確認は PLN-3 (resume_gate.py、lead なし big = 1.0s。12-09 に 1.5 から) に任せているので、そちらを下げると誤発進が増える。
  """
  src = _read(LONG_PLANNER_PY)
  assert 0.0 < _literal(LONG_PLANNER_PY, 'PLAN_GO_V') <= 0.3, '計画速度の閾値が範囲外 (0.1 で ed が救える、0.3 超は効果が減る)'
  assert _literal(LONG_PLANNER_PY, 'PLAN_GO_MAX_V') <= 3.0
  assert "not sm['radarState'].leadOne.present and sm['modelV2'].big" in src, 'lead なし・big の条件が落ちた'
  # 11-21 Fable review: 停止から始まった低速区間だけ。外すと止まりに行く途中 (v < 3) でも止まれを外す
  armed = (r"if sm\['carState'\]\.standstill:\s*\n\s*self\.plan_go_armed = True\s*\n" +
           r"\s*elif v_ego >= PLAN_GO_MAX_V:\s*\n\s*self\.plan_go_armed = False")
  assert re.search(armed, src), \
    'PLN-10 の「一度止まってから」の門 (standstill で立て、PLAN_GO_MAX_V で下ろす) が崩れた'
  assert re.search(r'if \(self\.plan_go_armed and v_ego < PLAN_GO_MAX_V', src), 'PLN-10 の発火条件が停止の門を見ていない'
  assert 'self.plan_go_armed = False  #' in src, '__init__ で門を初期化していない'
  assert _literal(RESUME_GATE_PY, 'PLN3_GO_SUSTAIN_NOLEAD_BIG') >= 1.0, \
    'PLN-10 の持続確認は PLN-3 の lead なし sustain に依存している (下げると赤での誤発進が増える)'


def test_pln11_launch_and_nolead_decel():
  """PLN-11 (10-20 実走の指摘 3 点、いずれも PLN-9 の副作用)。

  a: 巡航候補の止まれは立ち上げ前の目標で判定 (停止中の指令から立ち上げた値で判定すると発進が遅れる)
  b: 低速でも計画が加速を描いたら e2e を外す (18km/h 未満で常に残すと ~25km/h までモデルの弱い加速になる)。
     ⚠ 止まれが立っている間は外さない (赤で巡航候補が加速を出さないように)
  c: lead なしで止まるつもりのない e2e 減速は A_CRUISE_MIN (PLN-12 で -0.3) まで
  """
  src = _read(LONG_PLANNER_PY)
  assert 'cruise_should_stop = should_stop(v_ego, get_cruise_target(' in src, 'PLN-11a: 立ち上げ後の値で止まれを判定している'
  assert 'cruise_should_stop = should_stop(v_ego, self.a_cruise)' not in src
  wants = src[src.index('def e2e_wants_decel('):src.index('class LongitudinalPlanner(')]
  assert wants.index('e2e_should_stop') < wants.index('E2E_LOW_V'), 'PLN-11b: 低速の判定より先に止まれを拾わないと赤で外れる'
  assert 0.0 < _literal(LONG_PLANNER_PY, 'E2E_LOW_GO_MARGIN') <= 0.5
  assert 'output_a_target_e2e = max(output_a_target_e2e, A_CRUISE_MIN)' in src, 'PLN-11c: lead なしの e2e 減速が A_CRUISE_MIN で止まらない'
  assert 0.0 < _literal(LONG_PLANNER_PY, 'E2E_STOP_PLAN_V') <= 2.0
  # c は PLN-10 の後 (発進の下限を上書きしない)、PLN-9 の門の前
  assert src.index('output_a_target_e2e = max(output_a_target_e2e, PLAN_GO_ACCEL)') < \
         src.index('output_a_target_e2e = max(output_a_target_e2e, A_CRUISE_MIN)') < src.index('if e2e_wants_decel(')
  # 12-09 (user 判断「直して配る」): 門には -0.3 に揃える前の値を渡す。
  # c を入れたとき (964e44d41c) の床は -0.5 で、門の「-0.3 より深いか」を通っていた。同じ日の PLN-12 (0b98dad560) で床を -0.3 に
  # 下げて門と同じ値になり、計画速度が 0.85 倍を下回らない軽い減速では e2e が候補に入らなくなっていた
  # (= -0.3 で減速するつもりが、巡航候補のまま設定速度へ加速する)。⚠ 床か門の値を動かすときは、この 2 つの関係を見直すこと
  assert src.index('e2e_before_floor = output_a_target_e2e\n') < src.index('output_a_target_e2e = max(output_a_target_e2e, A_CRUISE_MIN)'), \
    '門に渡す値を、-0.3 に揃えた後で取っている'
  assert 'if e2e_wants_decel(v_ego, e2e_before_floor, output_should_stop_e2e,' in src, \
    'PLN-9 の門が -0.3 に揃えた後の値を見ている = lead なしの軽い減速で e2e が候補に入らない'


def test_pln14_stop_plans_from_real_speed():
  """PLN-14 (11-13 user 判断「実装する」): 減速を計画している間の低速は、MPC の初期速度を実速度へ速く寄せる。

  停止車間のばらつき対策。上流の 2.0s のままだと計画速度が実速度より 0.24 m/s 低いまま止まりに行き、その停止での車の効き具合と
  接近速度で止まる位置が動く。閉ループ sim (実走 105 停止): 幅 (p10-p90) 1.27 -> 1.06m、坂 1° あたり 7.1 -> 3.8cm。
  ⚠ EXTRA_STOP_DISTANCE 1.0 と対 (これだけだと 0.75m 遠くに止まる / EXTRA だけ 1.0 だと 1m 近くに止まる)。
  ⚠ 加速・発進と 29km/h 以上は上流のまま (評価したのは停止だけ)。
  """
  src = _read(LONG_PLANNER_PY)
  assert _literal(LONG_PLANNER_PY, 'V_DESIRED_RC') == 2.0, '加速・高速側は上流の値のまま'
  assert 0.0 < _literal(LONG_PLANNER_PY, 'V_DESIRED_RC_DECEL') <= 0.5, '止まり際の時定数が範囲外 (sim は 0.2。0.5 で効果は約 7 割)'
  assert _literal(LONG_PLANNER_PY, 'V_DESIRED_RC_DECEL_BP') == [5.0, 8.0], '低速だけに限る帯が変わった (sim で評価したのは停止だけ)'
  fn = src[src.index('def get_v_desired_rc('):src.index('def e2e_wants_decel(')]
  assert 'if a_target_prev >= 0.0:\n    return V_DESIRED_RC\n' in fn, '加速・発進まで実速度寄りになっている (未評価)'
  # 時定数を切り替えてから寄せる。切り替えが落ちると上流の 2.0s に戻る
  assert src.index('self.v_desired_filter.update_alpha(get_v_desired_rc(v_ego, self.output_a_target))') < \
         src.index('self.v_desired_filter.x = max(0.0, self.v_desired_filter.update(v_ego))'), \
    '時定数の切り替えが落ちた / 寄せた後に切り替えている'
  assert 'self.mpc.set_cur_state(self.v_desired_filter.x, self.output_a_target)' in src, \
    'MPC の初期速度が計画速度でなくなった (上流が変えたなら PLN-14 を見直す)'
  assert _literal(LONG_MPC_PY, 'EXTRA_STOP_DISTANCE') == 1.0, \
    'PLN-14 と対の停止目標の上乗せが 1.0 でない (2.0 のままだと 0.75m 遠くに止まる)'


def test_tailscale_unit_restored_after_agnos_update():
  """AGNOS 更新で /etc の tailscaled unit が消える (08-25・09-04・10-19 の 3 回、10-19 は 19.7 -> 19.9)。

  消えると cellular で外から ssh / rlog 回収ができない (c4 の LAN に入るまで直せない)。起動時に保全版 (.installed) と比べて入れ直す。
  ⚠ 上流の追従で launch_chffrplus.sh が衝突したら、agnos_init からの呼び出しごと残すこと。
  """
  src = _read('launch_chffrplus.sh')
  assert 'function gs_tailscale_restore' in src
  agnos_init = src[src.index('function agnos_init'):src.index('function gs_tailscale_restore')]
  assert 'gs_tailscale_restore &' in agnos_init, 'agnos_init から呼ばれていない (呼ばないと AGNOS 更新後に戻らない)'
  assert agnos_init.index('AGNOS_VERSION') < agnos_init.index('gs_tailscale_restore &'), \
    'AGNOS 更新 (reboot) の判定より後に呼ぶ (新スロットで起動してから入れ直す)'
  body = src[src.index('function gs_tailscale_restore'):]
  assert '/data/tailscale/tailscaled.service.installed' in body, '保全版 unit を使っていない'
  assert '/data/tailscale/systemd/tailscaled.service' not in body, '配布物のオリジナル (/usr/sbin を指す別物) を使っている'
  assert 'remount,rw /' in body and 'remount,ro /' in body, 'AGNOS の / は ro。rw にして cp し、ro に戻す'
  # 12-04: enable は /etc/systemd/system/*.wants/ に symlink を作るので / が rw の間にやる。ro に戻してからだと enable が
  # 失敗し、次の起動からは cmp が一致して関数が何もせずに抜けるので、二度と直らない
  i_rw, i_enable, i_ro, i_start = (body.index(s) for s in ('remount,rw /', 'systemctl enable tailscaled', 'remount,ro /',
                                                           'systemctl start tailscaled'))
  assert i_rw < i_enable < i_ro < i_start, 'enable は / が rw の間に、start は ro に戻してから'


def test_panda_sconscript_builds_the_current_firmware_layout():
  """12-04 追従: GS のファームは c4 で scons して焼く。`panda/SConscript` は GS が持ち込んだファイル (上流の配布ブランチは
  prebuilt だけでビルドスクリプトを含まない) なので、上流が panda のソース構成を変えても衝突にならず、古いまま残る。

  12-04 の上流 (safety の二重化・自己診断) で 3 か所ずれていて、そのままだと c4 でビルドが通らなかった:
    - `GITVERSION` は `-D` で渡す文字列になった (旧 obj/gitversion.h の配列は誰も読まない) → 未定義でコンパイルエラー
    - `board/stm32h7/self_test.s` (cpu_test / fpu_test) がリンク対象に要る → 未定義参照
    - safety の 2 つのコピーを MPU 領域へ集めるリンカスクリプトが名前付きセクションを前提にしている → `-fdata-sections` が要る
  ⚠ 追従のたびに、上流 panda (sunnypilot の submodule) の同じ版の SConscript と突き合わせること。
  """
  src = _read('panda/SConscript')
  uses_gitversion = any('GITVERSION' in _read(p) for p in ('panda/board/main_comms.h', 'panda/board/flasher.h'))
  if uses_gitversion:
    assert '-DGITVERSION=' in src, 'ファームが GITVERSION マクロを読むのに SConscript が -D で渡していない'
  if (REPO_ROOT / 'panda/board/stm32h7/self_test.s').exists():
    assert 'env.Object("./board/stm32h7/self_test.s")' in src, 'self_test.s がリンク対象に無い (cpu_test / fpu_test が未定義参照)'
  if '.bss.safety_a' in _read('panda/board/stm32h7/stm32h7x5_flash.ld'):
    assert '"-fdata-sections"' in src, 'リンカスクリプトが名前付きセクションを集めるのに -fdata-sections が無い (ASSERT で落ちる)'


def test_pln1_7_extra_stop_distance_survives():
  """PLN-1_7: 停止時だけ x_obstacle を手前に引いて前車への詰めすぎを直す。

  STOP_DISTANCE がコンパイル時定数で動かせないための runtime 側の等価操作。
  ⚠ 前車速度でフェードするのが仕様 (常時掛けると巡航の車間まで伸びる)。
  ⚠ 11-13: 2.0 -> 1.0。PLN-14 (止まり際は MPC を実速度から解く) で止まる位置が遠くなる分を戻した = PLN-14 と対
     (test_pln14_stop_plans_from_real_speed が組み合わせを見張る)。
  """
  assert _literal(LONG_MPC_PY, 'EXTRA_STOP_DISTANCE') == 1.0
  assert _literal(LONG_MPC_PY, 'EXTRA_STOP_DISTANCE_BP') == [1.0, 3.0]
  src = _read(LONG_MPC_PY)
  assert 'def get_extra_stop_distance' in src, 'get_extra_stop_distance が消えている'
  # 実際に x_obstacle から引かれているか (定数だけ残って適用が落ちる追従事故を防ぐ)
  assert src.count('- get_extra_stop_distance(') == 2, \
    'lead_0_obstacle / lead_1_obstacle の両方から引かれていない'
  # 10-10: 上乗せは「走ってきて止まる」ときだけ (停止から少し進むだけなら 0 = 停止目標 6m)。
  # ⚠ 今の自車速度ではなく「止まってからの最高速」で判定すること (今の速度だと走ってきた停止も 0.5m 縮む)。
  assert _literal(LONG_MPC_PY, 'EXTRA_STOP_EGO_BP') == [2.0, 4.0]
  assert src.count('get_extra_stop_distance(lead_xv_0[:,1], self.v_max_since_stop)') == 1, \
    '止まってからの最高速が渡っていない = 少し進んで止まり直すと 7-8m 空く挙動に戻る'
  assert src.count('get_extra_stop_distance(lead_xv_1[:,1], self.v_max_since_stop)') == 1
  assert 'self.v_max_since_stop = 0.0 if v_ego < EXTRA_STOP_STANDSTILL_V' in src, '停止で最高速を戻していない'
  assert 'PLN-1_7' in src, 'PLN-1_7 の由来コメントが消えている'


def test_chestnut_model_catalog_url_survives():
  """chestnut のモデルカタログは **v25** 以上であること (09-06 に GS 側で先行 → 09-07 の追従で上流に吸収)。

  ⚠⚠ v24 は 09-05 に「Update after recompiling model」→ Revert を 5 回繰り返した末に放棄され、
  上流は v25 を作って master #1993 でそちらへ移した。**追従で v23/v24 に戻ると
  Cinque Terre Model がカタログから消える**。カタログに無い bundle を選ぶと選択が error になり、
  **chestnut スロットが空のまま残って stock supercombo まで落ちる**
  (`get_active_bundle()` に cross-slot fallback が無い。09-06 に実車で踏んだ)。
  ⚠ 上流が v26 以降を出したら**上げる**のは歓迎。**下げてはいけない**。
  ⇒ **版を固定で照合しない** (09-19 に v26 へ上げてこのテストが落ちた)。見るのは下限だけ。
  09-19 時点 = **v26** (上流はまだ v25。CTMv3 = `CTV3M` を降ろすために GS 側で先行している)。
  """
  m = re.search(r'driving_models_chestnut_v(\d+)\.json', _read(FETCHER_PY))
  assert m, 'chestnut のカタログ URL が消えている (CTM が選べなくなる)'
  assert int(m.group(1)) >= 25, \
    f'chestnut のカタログが v{m.group(1)} = 追従で古い catalog に戻った疑い (CTM が選べなくなる)'


# ===========================================================================
# 3) 横制御
# ===========================================================================

def test_headroom_stage9_kp_table_survives():
  """Stage 9: 速度別 Kp。⚠ 実走で詰めたテーブルなので、長さと値の両方を守る。"""
  speeds = _literal(TORQUE_EXT_BASE_PY, 'KP_TQ_SPEEDS')
  kp = _literal(TORQUE_EXT_BASE_PY, 'KP_TQ_INTERP')
  assert speeds == [1, 1.5, 2.0, 3.0, 5, 7.5, 10, 15, 30]
  assert kp == [2.01, 2.33, 2.41, 2.83, 3.54, 3.69, 3.21, 1.97, 0.80]
  assert len(speeds) == len(kp), 'Kp テーブルの長さが噛み合っていない = interp が壊れる'


def test_nnlc_settled_trim_survives():
  """NNLC の落ち着き判定 + FF trim。"""
  assert _literal(NNLC_PY, 'SETTLED_LA_MIN') == 0.5
  # 09-20: [1.0, 2.5] -> [0.5, 1.5] へ短縮。旧値ではテーブルが滞在時間の 98% に届いていなかった
  # (ramp=1 の滞在率 0-6% / 実効 trim の中央値がほぼ 0.0%)。根拠 = _lat_postdrive.py の §8c / §8c-3b。
  # ⚠ [0.3, 1.0] まで詰めると入り (turn-in) への干渉が倍増するので、ここで止めている。
  assert _literal(NNLC_PY, 'SETTLED_RAMP_X') == [0.5, 1.5]
  assert _literal(NNLC_PY, 'SETTLED_RAMP_Y') == [0.0, 1.0]
  trim_la = _literal(NNLC_PY, 'SETTLED_TRIM_LA')
  trim_v = _literal(NNLC_PY, 'SETTLED_TRIM_V')
  tbl = _literal(NNLC_PY, 'SETTLED_TRIM_TBL')
  assert len(tbl) == len(trim_v), 'trim テーブルの行数が速度ブレークポイントと合っていない'
  assert all(len(row) == len(trim_la) for row in tbl), 'trim テーブルの列数が横 G ブレークポイントと合っていない'


def test_gs_f_nnlc_model_is_present():
  """GS 450h 用の NNLC モデル。⚠ 無いと NNLC が車種既定にフォールバックする。"""
  path = REPO_ROOT / 'openpilot/sunnypilot/neural_network_data/neural_network_lateral_control/LEXUS_GS_F.json'
  assert path.exists(), 'LEXUS_GS_F.json が無い = NNLC が GS 用モデルを使えない'
  assert path.stat().st_size > 0


# ===========================================================================
# 4) modeld (chestnut / eGPU)
# ===========================================================================

def test_egpu_load_timeout_survives():
  """chestnut の cold load は実測 80.3s。upstream 既定の 60s では必ず timeout する。

  ⚠ 12-04: ロック競合の再試行 (5 回 x 3 秒) は外した。1 回で落ちて manager の再起動 (restart_on_crash) が再試行を兼ねる。
  """
  assert _literal(MODELD_PY, 'BIG_MODEL_TIMEOUT') == 150
  assert 'loader.join(BIG_MODEL_TIMEOUT)' in _read(MODELD_PY), 'big のロード待ちが BIG_MODEL_TIMEOUT でなくなった'


def test_upstream_power_cap_is_what_we_rely_on():
  """パッケージ電力の上限は上流の既定 (100W) に任せている。GS 独自の制限 (09-16 の 80W) は 12-04 に外した。

  ⚠ 上限が無い stock は実測 **170W** で、GPU の定常が 48-50W なのに入力へ瞬間 116W を要求する
  = PD 充電器の定格 (20V/5A) 超え ⇒ 給電が落ちて `Device hang detected` になる (上流 #2023 が同型機で
  「無制限は 46s で毎回 hang / 60W cap で 0 件」を実測)。
  外した根拠: route 162-171 (13 時間) の `chestnutState.powerLimitW` は上流の 100W で、hang は 0 件だった。
  ⚠⚠ ここが落ちたら **上流が既定を外したか値を変えた**。GS 側に制限を戻すかを判断すること
  (戻すなら 12-04 の取り込みコミット 1b6289cec0 までは `chestnut_power_limit.py` とその呼び出しがある)。
  ⚠ c4 上の `/data/params_fork/d/ChestnutPowerLimit` はもう誰も読まない (残っていても無害)。
  """
  assert re.search(r"os\.environ\.setdefault\('AM_POWER_LIMIT', '100'\)", _read(STOCK_MODELD_PY)), \
    '上流の電力上限の既定が消えた / 値が変わった'
  # 既定は stock modeld の import で入る。modeld_v2 がそのモジュールを import しなくなると上限なしで走る
  assert 'from openpilot.selfdrive.modeld.modeld import' in _read(MODELD_PY), \
    'modeld_v2 が stock modeld を import しなくなった (AM_POWER_LIMIT の既定が入らない)'
  assert re.search(r'getenv\("AM_POWER_LIMIT", 0\.0\)\) > 0: self\.smu\.set_power_limit\(max_power\)', _read(TINYGRAD_AMDEV_PY)), \
    'tinygrad がデバイス初期化で AM_POWER_LIMIT を掛けなくなった'


def test_crash_exit_skips_tinygrad_finalize():
  """09-24: crash したプロセスが 4 分 50 秒死なず、その間 big が戻らなかった (実車 2 回)。

  普通に raise すると atexit の tinygrad `Device.finalize()` が、ハングした / 直前に reset した GPU に
  timeout 待ちを積み上げる。manager は exitcode が出るまで再起動できない ⇒ eGPU を開いていたら
  例外の記録と reset の **後で** `os._exit` する。⚠ 順序が逆だと traceback と USB reset を失う。
  ⚠ 12-04: 落ちる直前のスナップショット (stdio / dmesg / chestnut) は外した。
  12-06: reset と即終了は chestnut_recover.exit_after_crash にまとめ、modeld.py からは 1 行で呼ぶ。
  """
  src = _read(MODELD_PY)
  main = src[src.index('if __name__ == "__main__":'):]
  # ⚠ 10-08 追従: 上流が sentry を廃止したので、crash の記録は cloudlog.exception に変わった
  assert main.index('cloudlog.exception("modeld exception")') < main.index('exit_after_crash()') < main.rindex('raise'), \
    'crash の記録 → exit_after_crash → raise の順が崩れた (記録を失う / eGPU を開いていないときに落ちなくなる)'
  rec = _read(CHESTNUT_RECOVER_PY)
  body = rec[rec.index('def exit_after_crash('):]
  assert '"AMD" in Device._opened_devices' in body and 'os._exit(1)' in body, \
    'crash 時に interpreter の後始末を飛ばしていない (終了に ~5 分かかり big が戻らない)'
  for step in ('reset_chestnut()', 'traceback.print_exc()'):
    assert body.index(step) < body.index('os._exit(1)'), f'{step} より先に os._exit している (記録/復帰を失う)'


def test_long_smooth_cap_survives():
  """big model が積む long='.3' の頭打ち。⚠ 無いと縦が「ふんわり」になる。"""
  assert _literal(MODELD_PY, 'LONG_SMOOTH_SECONDS_MAX') == 0.15


def test_long_smooth_cap_is_actually_applied():
  """定数が在るだけでは足りない。**実際に効かせている**ことまで見る。

  ⚠ 追従で定数だけ cherry-pick され、使用箇所が upstream 版に戻る落ち方をする。
  """
  assert re.search(r'min\s*\(.*LONG_SMOOTH_SECONDS_MAX', _read(MODELD_PY)), \
    'LONG_SMOOTH_SECONDS_MAX が min() で使われていない = 定数はあるが効いていない'


# ===========================================================================
# 5) UI (mici)
# ===========================================================================

def test_model_selector_shows_every_folder():
  """⚠ ホワイトリスト方式に戻ると 77 本中 59 本が画面から消える (2026 Deep RL Models が丸ごと落ちる)。

  chestnut 接続時の TT / IDM / HBM が選べなくなるので、eGPU 運用が成立しなくなる。
  """
  src = _read(MICI_MODELS_PY)
  assert '"release models"' not in src and "'release models'" not in src, \
    'models 画面がフォルダのホワイトリストに戻っている = 大半のモデルが選べない'


def test_lane_centering_stays_removed():
  """11-22: Lane Centering (StarPilot 由来の幾何補正) は削除した (user「Blendful が優秀だからもういらない」、c4 でも OFF だった)。

  追従の衝突解決で配線だけ戻ると、消した module を import して controlsd / UI が起動時に落ちる。
  """
  for rel in ('openpilot/selfdrive/controls/controlsd.py', MICI_TOGGLES_PY, 'openpilot/selfdrive/ui/sunnypilot/ui_state.py'):
    src = _read(rel)
    assert 'lane_centering' not in src and 'centering_exclusive' not in src, f'{rel} に Lane Centering の配線が戻っている'
  for rel in ('openpilot/sunnypilot/selfdrive/controls/lib/lane_centering.py',
              'openpilot/sunnypilot/selfdrive/controls/lib/lane_centering_params.py',
              'openpilot/selfdrive/ui/mici/widgets/lane_centering.py'):
    assert not (REPO_ROOT / rel).exists(), f'{rel} が戻っている'


# ===========================================================================
# 7) 上流 API の契約 (GS 側が依存しているもの)
# ===========================================================================

UPSTREAM_CONTRACT = [
  (
    'openpilot/sunnypilot/models/helpers.py',
    ['get_active_bundle', 'get_active_source', 'ACTIVE_BUNDLE_KEYS'],
    'chestnut 有無で active bundle のスロットを選ぶ。GS 側の restore_big_bundle を捨てた代替がこれ',
  ),
  (
    'openpilot/selfdrive/modeld/helpers.py',
    ['chestnut_present'],
    'chestnut が挿さっているかの判定。modeld と UI の両方が使う',
  ),
  (
    BLENDFUL_UI_PY,
    ['BlendfulRenderer', 'BLENDFUL_COLOR'],
    'GS の Blendful の表示 (blendful_readout.py) が継承する描画クラスと色',
  ),
  (
    BLENDFUL_PY,
    ['LOOKAHEAD_TIME', 'MIN_LOOKAHEAD'],
    'GS の Blendful の表示が、寄せ量 [m] を出すのに使う先読みの定数',
  ),
]


@pytest.mark.parametrize(('rel', 'names', 'why'), UPSTREAM_CONTRACT)
def test_upstream_api_that_gs_depends_on_still_exists(rel, names, why):
  missing = [n for n in names if n not in _toplevel_names(rel)]
  assert not missing, f"{rel} から {missing} が消えた。GS 改造の前提が崩れている ({why})"


# ⚠ 2026-08-27 に上流のスロット分離へ寄せて捨てた GS 独自関数。
#   定義だけ消して呼び出し元が残ると、実車で modeld が起動時に落ちる。
REMOVED_GS_HELPERS = ['active_bundle_is_big', 'restore_big_bundle']


@pytest.mark.parametrize('name', REMOVED_GS_HELPERS)
def test_no_leftover_reference_to_removed_gs_helpers(name):
  hits = []
  for path in (REPO_ROOT / 'openpilot').rglob('*.py'):
    if '__pycache__' in path.parts or path.resolve() == Path(__file__).resolve():
      continue
    try:
      if name in path.read_text(encoding='utf-8'):
        hits.append(str(path.relative_to(REPO_ROOT)))
    except (OSError, UnicodeDecodeError):
      continue
  assert not hits, f"捨てたはずの {name} への参照が残っている: {hits}"


# ===========================================================================
# 8) 追従そのものの事故 (cherry-pick の取りこぼし)
# ===========================================================================

GS_TOUCHED_FILES = [
  TOYOTA_COMMUNITY_DBC,
  VALUES_PY, INTERFACE_PY, CARCONTROLLER_PY,
  LONGCONTROL_PY, DRIVE_HELPERS_PY, LONG_MPC_PY,
  MODELD_PY, NNLC_PY, TORQUE_EXT_BASE_PY,
  # 12-06: SCC Vision / SCC Map (vision_controller.py・map_controller.py) と osm_map_data.py は外した。c4 は 12-04 から両方 OFF で、
  # カーブは上流のカーブ減速 (PLN-16) が受け持つ。3 つとも上流と同一に戻した (GS の調整 PLN-6 / PLN-1_3 は 6748ed8653 にある)
  MICI_MODELS_PY, MICI_TOGGLES_PY,
  'openpilot/selfdrive/controls/controlsd.py',
  'openpilot/selfdrive/controls/lib/latcontrol_torque.py',
  # 12-04: latcontrol_torque_ext.py は外した。上流 #2125 が NNL-8 と同じ「base の PID を渡さない」を入れたので、上流と同一になった
  PANDAD_CC, SPI_CC,
  # 09-03 追加
  # 12-06: selfdrive/modeld/helpers.py は外した。eGPU の復帰 (reset_chestnut ほか) を chestnut_recover.py へ出し、上流と同一に戻した
  CARSTATE_PY, CAR_EVENTS_PY, LONG_PLANNER_PY, SELFDRIVED_PY, CHESTNUT_RECOVER_PY, ALERT_DEBOUNCE_PY,
  'openpilot/selfdrive/controls/lib/lead_creep.py',  # 12-07 PLN-17: 止まった列で前車に付いていく (GS 専用の新規ファイル)
  RESUME_GATE_PY,  # 12-09 PLN-3: 発進の門 (longcontrol.py から出した GS 専用の新規ファイル)
  BLENDFUL_READOUT_PY, MICI_MODEL_RENDERER_SP_PY,  # 12-09: Blendful の数字と矢印の表示を残す (上流 #2172 が削除)
  GS_READOUT_MODE_PY,  # 12-13: LKA スイッチで走行画面の表示を切り替える
  PROCESS_PY, PROCESS_CONFIG_PY,
  MICI_SOFTWARE_PY, MICI_BUTTON_PY, TG_SYSTEM_PY, TG_USB_PY,
]


@pytest.mark.parametrize('rel', GS_TOUCHED_FILES)
def test_gs_touched_files_parse_and_have_no_conflict_markers(rel):
  src = _read(rel)
  for marker in ('<<<<<<<', '>>>>>>>'):
    assert marker not in src, f"{rel} に merge conflict marker `{marker}` が残っている"
  if rel.endswith('.py'):
    try:
      ast.parse(src, filename=rel)
    except SyntaxError as e:
      pytest.fail(f"{rel} が構文エラー: line {e.lineno}: {e.msg}")


def test_pln1_6_creep_fade_keeps_braking_compensation():
  """PLN-1_6: creep 帯フェードは「ゼロ付近の要求を保持したとき」だけに効かせる。

  フェードだけだと v<0.5 で PCM 補償を丸ごと落とすので、停止接近 (要求 -0.45) でも補償が消えて
  最後の ~1m をじりじり進む。⚠ この門が消えると停止がまた緩む。⚠ フェード自体を消すと
  低速の前後脈動が戻る。**両方必要**。
  """
  src = _read(CARCONTROLLER_PY)
  assert 'PLN-1_6' in src, 'PLN-1_6 の由来コメントが消えている (なぜ門があるかが失われる)'
  m = re.search(r'elif self\.CP\.carFingerprint == CAR\.LEXUS_GS_F:(.*?)\n        else:',
                src, re.DOTALL)
  assert m, 'carcontroller.py の GS_F creep フェード分岐が見つからない'
  body = m.group(1)
  assert '_comp_frac' in body, 'creep 帯フェードが落ちている (07-15 の脈動対策)'
  assert re.search(r'actuators\.accel\s*<\s*-0\.2', body), \
      'PLN-1_6 の「明確に減速中なら補償を残す」門が落ちている'


def test_pandad_binary_carries_the_send_priority_patch():
  """⚠⚠ E2 (SPI 送信優先) は C++ なので、**ソースだけ直っていても実機には効かない**。

  release は SConstruct を落としているので c4 では scons が走らず、配られた prebuilt が
  そのまま動く。c4 の実機で焼いても `updated` の finalize が working tree を git の内容に
  戻す (焼いた翌日には消えていた) ため、**焼いたバイナリを fork に置く以外に E2 を車載し続ける手段が無い**。

  ⇒ 追従で上流の prebuilt に戻ったらここで落ちる。落ちたら c4 で焼き直して差し替えること:
     `archive/probes/_c4_scons_build.ps1 -Pandad -Apply -KeepDefs -AcceptBaseline`
     → `scp comma@<c4>:/data/openpilot/openpilot/selfdrive/pandad/pandad` → この位置に置く
  ⚠ 上流が pandad を再ビルドした追従では、**古い依存でリンクされた fork のバイナリを残さない**こと
    (バイナリで競合するので気付ける)。機序と実測は memory `project_gs_steer_fault_pandad_jitter`。
  """
  for rel in (PANDAD_CC, SPI_CC):
    assert 'panda_send_pending' in _read(rel), f'{rel} の E2 パッチ (送信優先フラグ) が落ちている'

  blob = (REPO_ROOT / PANDAD_BIN).read_bytes()
  assert b'panda_send_pending' in blob, (
    'pandad のバイナリが上流の配布版に戻っている = ソースが直っていても実機では E2 が効かない。' +
    'c4 で焼き直してこのファイルを差し替えること (手順は docstring)'
  )


def test_panda_firmware_carries_the_gs_steer_limits():
  """⚠⚠ GS のステア上限 (toyota.h の TOYOTA_GS_F_TORQUE_STEERING_LIMITS) は panda のファームに焼かれて初めて効く。

  pandad と同じで、release は prebuilt の `panda/board/obj/*` を配る。追従で上流の配布版に戻ると、car 側 (values.py) は GS の値
  (立ち上げ 17・戻し 45-50・誤差 900) でステア指令を出し続けるのに、ファームは上流の上限 (15 / 25 / 350) で判定するので、
  超えた指令が全部 TX でブロックされる = **ステアが効かない状態で配ることになる**。
  10-19 の追従ではこれを「1 段目は上流ファームで通信だけ戻し、2 段目で焼き直すまで走行しない」と口約束で運用した。
  12-04 の追従まで、pandad には上の目印があるのにファームには無かった (参照の横断照合で指摘された)。

  見分け方: ファームの ELF (-g 付き) には変数名が残る。GS のソースで焼いた ELF には下の 2 つの名前が入り、上流の配布版には
  入らない (10-19 の GS 焼きと 11-25 / 12-03 の上流版で確認)。⚠ bin の中の版数文字列は GS 焼きでも `DEV-unknown-DEBUG` で、
  見分けに使えない。
  ⇒ 落ちたら c4 で焼き直し、`panda/board/obj/` の一式 (panda_h7.bin.signed・panda_h7/main.bin・main.elf、body も) をまとめて
     差し替えること。ELF だけ・bin だけを替えない。`panda/SConscript` が今のソース構成でビルドできるかは
     test_panda_sconscript_builds_the_current_firmware_layout が見ている。
  """
  elf = (REPO_ROOT / 'panda/board/obj/panda_h7/main.elf').read_bytes()
  for name in (b'TOYOTA_GS_F_TORQUE_STEERING_LIMITS', b'toyota_raised_steer_limits'):
    assert name in elf, (
      'panda のファームが上流の配布版に戻っている = GS のステア上限が焼かれていない。このまま配ると GS のステア指令が' +
      'ブロックされる。c4 で焼き直して panda/board/obj の一式を差し替えること (手順は docstring)'
    )


# ===========================================================================
# 9) 09-03 棚卸しで追加 — 追従 8 回目まで「テストが見ていなかった」改造
# ===========================================================================

def test_pln1_8_e2e_path_floor_survives():
  """PLN-1_8 (08-29): e2e の action ヘッドが -2.67 で飽和する壁を、同じモデルの経路 min で補う。

  ⚠ 一律オフセット/スケールは却下済み (誤発火し床は門にならない)。門 `action < -2.0` と床 -3.0 の組。
  """
  assert _literal(LONG_PLANNER_PY, 'E2E_ACCEL_PATH_GATE') == -2.0
  assert _literal(LONG_PLANNER_PY, 'E2E_ACCEL_PATH_FLOOR') == -3.0
  assert _literal(LONG_PLANNER_PY, 'E2E_ACCEL_PATH_N') == 9
  assert _literal(LONG_PLANNER_PY, 'E2E_ACCEL_PATH_RC') == 0.15
  assert re.search(r'max\s*\(\s*min\s*\(\s*output_a_target_e2e\s*,.*E2E_ACCEL_PATH_FLOOR\s*\)', _read(LONG_PLANNER_PY)), \
    '経路 min を e2e 目標に当てる行が無い = 定数だけ載って補強が効いていない'


def test_pln5_cruise_decel_floor_survives():
  """PLN-5 (09-06): 巡航の減速要求を摩擦ブレーキに入らない深さまでに制限する (09-06 は -0.5、PLN-12 で -0.3)。

  上流の既定は -1.2。戻ると **設定速度を下げただけでブレーキを踏んで合わせに行く**挙動に戻り、
  後続から見てブレーキランプが点く (ACC_BRAKING は aTarget -0.5 より深い帯で点灯率 1.000)。
  ⚠ 本当に制動が要る場面 = 前車追従 (MPC 経路) と e2e はこの定数を通らないので、
    ここを緩めても追従性能は変わらない。根拠 = archive/probes/_acc_brake_threshold.py
  """
  assert _literal(LONG_PLANNER_PY, 'A_CRUISE_MIN') == -0.3, 'PLN-12 (10-20) で -0.3 (上流は -0.5)'
  ns = _load_cruise_law()
  tgt = ns['get_cruise_target']
  # 設定速度を 10km/h 下げただけ / 0 まで下げた: どちらも -0.3 で止まる (深さは挙動で見る。12-08 までは clip の行の文字列を見ていた)
  assert tgt(20.0 - 2.8, 20.0) == -0.3 and tgt(0.0, 20.0) == -0.3, '巡航の減速要求が A_CRUISE_MIN で止まっていない'
  # 設定速度まで余裕があれば上限表どおり (72km/h で 0.93)、カーブ減速 (PLN-16) は目標から最大 0.5 引くが -0.3 より下げない
  assert abs(tgt(30.0, 20.0) - 0.9333) < 1e-3 and abs(tgt(30.0, 20.0, curve_offset=-0.5) - 0.4333) < 1e-3
  assert tgt(20.1, 20.0, curve_offset=-0.5) == -0.3


def _load_cruise_law():
  """planner を import せず (PC では cereal / acados が無い) 巡航候補の関数と、それが読む定数だけを取り出して実行する。

  ⚠ numpy も使わない (この CI は pytest しか入れない。12-08 に numpy を import して CI だけ落ちた)。
    3 つの関数が呼ぶのはスカラーの np.interp / np.clip / np.sqrt だけなので、同じ結果になる小さな代用品を渡す。
  """
  import math
  import types

  def interp(x, xp, fp):
    if x <= xp[0]:
      return fp[0]
    for i in range(1, len(xp)):
      if x <= xp[i]:
        return fp[i - 1] + (fp[i] - fp[i - 1]) * (x - xp[i - 1]) / (xp[i] - xp[i - 1])
    return fp[-1]

  np = types.SimpleNamespace(interp=interp, clip=lambda x, lo, hi: min(max(x, lo), hi), sqrt=math.sqrt)
  tree = ast.parse(_read(LONG_PLANNER_PY))
  want = {'J_CRUISE_VALS', 'J_CRUISE_BP', 'A_CRUISE_MIN', 'A_FORCE_DECEL_MIN', 'A_CRUISE_MAX_VALS', 'A_CRUISE_MAX_BP',
          'MORE_AGGRESSIVE_ACCEL_SCALE_BP', 'MORE_AGGRESSIVE_ACCEL_SCALE_V', '_A_TOTAL_MAX_V', '_A_TOTAL_MAX_BP',
          'get_max_accel', 'get_cruise_target', 'get_cruise_accel'}
  nodes = [n for n in tree.body if (isinstance(n, ast.FunctionDef) and n.name in want) or
           (isinstance(n, ast.Assign) and any(isinstance(t, ast.Name) and t.id in want for t in n.targets))]
  assert len(nodes) == len(want), '巡航候補の関数 / 定数がモジュール直下に無い'
  personality = types.SimpleNamespace(aggressive=0, standard=1, relaxed=2, moreAggressive=3)
  ns = {'np': np, 'log': types.SimpleNamespace(LongitudinalPersonality=personality), 'ACCEL_MAX': 2.0}
  exec(compile(ast.Module(body=nodes, type_ignores=[]), LONG_PLANNER_PY, 'exec'), ns)
  return ns


def test_force_decel_keeps_shallow_cruise_floor():
  """user 12-08「まえのまま」: 警告で op が降りる途中 / ドライバーが反応しないとき (forceDecel) の減速も、巡航と同じ -0.3 まで。

  上流 #39574 (12-08 追従で入ってきた) は forceDecel のときだけ巡航の下限を -1.2 に戻した。GS は 09-06 (PLN-5) から forceDecel も
  浅いままで走っていて、user は「lagging が起きるとブレーキが掛かる」のを嫌って前のままを選んだ。
  下限を通す形 (a_cruise_min -> a_min) は上流と同じにしてあるので、追従で値だけ -1.2 に戻ると気付けるようにここで見る。
  ⚠ 居眠りで止めに行く減速も浅いまま。居眠りのときだけ深くする案 (softDisabling でない forceDecel を見分ける) は planner のコメント。
  """
  ns = _load_cruise_law()
  assert ns['A_FORCE_DECEL_MIN'] == ns['A_CRUISE_MIN'] == -0.3, \
    'forceDecel の下限が巡航と違う = 警告で降りる途中に強く減速する (上流は -1.2。替えるなら user に確認)'
  tgt, law = ns['get_cruise_target'], ns['get_cruise_accel']
  # 設定速度 0 で止めに行く目標も、2 秒たった巡航候補も -0.3
  assert tgt(0.0, 20.0, a_min=ns['A_FORCE_DECEL_MIN']) == -0.3
  a = 0.0
  for _ in range(40):
    a = law(0.0, 20.0, a, a, 0.05, a_min=ns['A_FORCE_DECEL_MIN'])
  assert abs(a - -0.3) < 1e-6, f'forceDecel の減速が 2 秒で {a:.2f}'
  # 下限を渡す仕組みそのものは生きている (上流どおりの値を渡せば深くなり、カーブ減速の床 -0.3 が浅くしない)
  assert tgt(0.0, 20.0, a_min=-1.2) == -1.2 and tgt(0.0, 20.0, curve_offset=-0.5, a_min=-1.2) == -1.2
  src = _read(LONG_PLANNER_PY)
  assert re.search(r"a_cruise_min = A_CRUISE_MIN\n\s+if sm\['controlsState'\]\.forceDecel:\n\s+v_cruise = 0\.0\n\s+a_cruise_min = A_FORCE_DECEL_MIN\n", src), \
    'forceDecel のときだけ下限を替える上流の形でない (ふだんの巡航に A_FORCE_DECEL_MIN が掛かると、値を替えたとき設定速度を下げただけで深く減速する)'


def test_pln12_shallow_decel_not_deepened_by_compensation():
  """PLN-12 (10-20 user 判断「-0.3」): lead なしの減速は -0.3 まで、かつ浅い要求を carcontroller の補正で深くしない。

  車に送った指令 (carOutput) で測ると ACC_BRAKING (制動灯側) は -0.25..-0.3 で 23%・-0.4 前後 50%・-0.5..-0.6 94%
  (0f6-0f9)。PLN-5 の「-0.5 なら点かない」は目標 aTarget で測った誤り。GS の carcontroller は目標と実測の差を PID で
  足すので、下り坂では目標 -0.18 が指令 -0.45 になって 5.5s 立ちっぱなしだった (0f7 seg 7)。
  ⚠ 出力だけ切ると積分が溜まり続け、深い要求が来た瞬間に一気に効く = 積分も同じ床で止める (anti-windup)。
  """
  cc = _read(CARCONTROLLER_PY)
  assert _literal(CARCONTROLLER_PY, 'GS_SHALLOW_DECEL_FLOOR') == _literal(LONG_PLANNER_PY, 'A_CRUISE_MIN'), \
    'planner の巡航下限と carcontroller の床がずれている'
  # ⚠ 10-29: 浅いかはレート制限後・ピッチ補償前の指令 (self.prev_accel) で見る。planner の要求 (actuators.accel) で見ると、
  #   停止保持 (-2.0) から出る瞬間 (レート制限で指令はまだ -1.8) に床が積分を +1.5 まで持ち上げ、発進で +0.9-1.0 上乗せ・
  #   次の減速に +0.3-0.6 残る = 渋滞のトラックの後ろで止まるたびに車間が詰まった (10e t1285-2620)。
  #   ピッチ補償込み (long_pid.f) で見ると下り坂で床が外れる (0f7 で 8.1s 深くなる)
  assert 'self.prev_accel >= GS_SHALLOW_DECEL_FLOOR' in cc, '浅い要求だけに効かせる条件が落ちた (前車への減速まで浅くなる)'
  assert 'actuators.accel >= GS_SHALLOW_DECEL_FLOOR' not in cc, \
    '床の判定が planner の要求に戻っている (停止からの発進で積分が持ち上がる)'
  assert 'not stopping and self.prev_accel >= GS_SHALLOW_DECEL_FLOOR' in cc, '停止 (stopping) まで床で止めている'
  # self.prev_accel はレート制限の直後 (ピッチ補償の前) に更新される値であること
  assert re.search(r'pcm_accel_cmd = rate_limit\(pcm_accel_cmd, self\.prev_accel.*\n\s*self\.prev_accel = pcm_accel_cmd', cc), \
    'self.prev_accel がレート制限後の指令でなくなっている (PLN-12 の判定がずれる)'
  assert 'self.long_pid.i = max(self.long_pid.i, GS_SHALLOW_DECEL_FLOOR' in cc, '積分を止めていない = 床を外れた瞬間に溜まった分が一気に効く'
  # 補正 (PID) の後に置く。前に置くと PID が床を下回る値を作り直す
  assert cc.index('pcm_accel_cmd = self.long_pid.update(') < cc.index('pcm_accel_cmd = GS_SHALLOW_DECEL_FLOOR')


def test_carstate_gs_set_speed_and_precollision_timeout_survive():
  """carstate の GS 分岐 2 つ。

  ① set 速度 = メーター読みに合わせる逆変換 (1.029v + 2.5km/h、07-12 高速実測で再較正)。
     落ちると「set 100 で実速 100」になり純正より速く走る。
  ② smartDSU の PRE_COLLISION (0x283) は active 32Hz / idle 2Hz で切替送信するので
     timeout を 1.0s に固定 (freq=10)。落ちると起動直後に canError 0x283 が再発する。
  """
  src = _read(CARSTATE_PY)
  assert re.search(r'ret\.cruiseState\.speed\s*=\s*\(ret\.cruiseState\.speed\s*-\s*2\.5\s*\*\s*CV\.KPH_TO_MS\)\s*/\s*1\.029', src), \
    'GS の set 速度逆変換 (÷1.029, -2.5km/h) が落ちている'
  assert re.search(r'ret\.cruiseState\.speedCluster\s*=\s*ret\.cruiseState\.speed', src), \
    'speedCluster を DSU_CRUISE 由来の値に鏡写しする行が落ちている'
  assert re.search(r'LEXUS_GS_F.*SMART_DSU[\s\S]{0,200}\(\s*"PRE_COLLISION"\s*,\s*10\s*\)', src), \
    'PRE_COLLISION の timeout 固定 (freq=10) が落ちている = canError 0x283 が再発する'


def test_speed_too_high_debounce_survives():
  """speedTooHigh の 0.5s デバウンス。vEgo の瞬間スパイクで解除されるのを防ぐ。"""
  src = _read(CAR_EVENTS_PY)
  assert 'speed_too_high_cnt' in src, 'デバウンス用カウンタが落ちている'
  assert re.search(r'speed_too_high_cnt\s*>=\s*int\s*\(\s*0\.5\s*/\s*DT_CTRL\s*\)', src), \
    'デバウンス幅 0.5s が落ちている (上流の即時判定に戻っている)'


def test_selfdrived_big_model_warmup_gate_survives():
  """08-29/09-01: big model ロード完了後の warmup 窓で engage できてしまう穴と、Ready 音の位置。

  ⚠ upstream はロード中しか NO_ENTRY を出さず、warmup の数秒は安全チェックだけが死んでいる
  (08-29 に 125km/h で engage でき op_tq -1147)。GS は ①窓の間も NO_ENTRY ②免除は非 engage 時のみ
  ③Ready 音は窓が閉じてから。
  """
  src = _read(SELFDRIVED_PY)
  assert _literal(ALERT_DEBOUNCE_PY, 'BIG_MODEL_WARMUP') == 5.0
  assert 'warmup_sec = 5.' not in src, 'upstream のローカル定数に戻っている = GS の窓が消えた'
  assert re.search(r'big_model_settling\s*=\s*warming_up\s+and\s+not\s+self\.enabled', src), \
    '安全チェック免除が engage 中にも効いてしまう (not self.enabled が落ちた) か、NO_ENTRY の窓と別式になっている'
  # 11-21 Fable review: self.enabled は縦だけ。MADS 横のみで modeld が落ちると、big_failed の立ち上がりで窓が張り直され
  # commIssue も model_unavailable も黙ったまま凍った desiredCurvature で横が走る
  assert re.search(r'big_model_settling\s*=\s*warming_up\s+and\s+not\s+self\.enabled\s+and\s+not\s+self\.mads\.active', src), \
    'MADS の横だけ engage 中にも安全チェックが免除される'
  assert re.search(r'warming_up\s*=\s*self\.big_model_loading\s+or\s+time\.monotonic\(\)\s*<\s*self\.big_model_ready_t\s*\+\s*BIG_MODEL_WARMUP', src), \
    'warmup 窓の NO_ENTRY (bigModelLoading の延長) が落ちている'
  # Ready 音: ロード完了の瞬間 (upstream) ではなく、announced フラグ付きの elif で鳴らす
  # ⚠ 条件は増えることがある (09-15 に modelV2 の alive を追加) ので、elif と announced フラグだけを見る
  ready_after_window = (r'elif self\.big_model_ready_t and not self\.big_model_announced[^:\n]*:\s*\n' +
                        r'(?:\s*#.*\n)*\s*self\.events_sp\.add\(custom\.OnroadEventSP\.EventName\.bigModelReady\)')
  assert re.search(ready_after_window, src), 'Ready 音が warmup 窓の前に戻っている (「Ready と言われたのに準備中」が再発する)'
  assert not re.search(r'self\.big_model_ready_t = time\.monotonic\(\)\s*\n\s*self\.events_sp\.add\(.*bigModelReady', src), \
    'upstream の「ロード完了と同時に Ready」が残っている'
  # 09-15: Ready と Big Model Failed が同じフレームで両方出るのを潰した分 (user が実機で訴え、
  # onroadEvents の実測で bigModelFailed が毎フレーム出ているのを確認した)。
  # ⚠ ChestnutActive=True を書いてから最初の modelV2 publish までは alive=False なので、
  #   この 2 つが落ちると model_unavailable が真になり Ready と Failed が同じフレームで両方出る。
  assert re.search(r'not self\.big_model_announced and self\.sm\.alive\[.modelV2.\]', src), \
    'Ready 音が modelV2 の alive を待たなくなっている (Ready と Failed が同時に出る)'
  assert re.search(r'not self\.sm\.alive\[.modelV2.\]\s*\n?\s*and not warming_up', src), \
    'warmup 中の「まだ流れていないだけ」を Failed 扱いに戻している'


def test_selfdrived_localization_debounce_survives():
  """PLN-7 (09-14): localization 系の一過性 NG で警告音を鳴らさないためのデバウンス。

  ⚠ modeld が 1 フレーム落とすと cameraOdometry が valid=0 で publish され、locationd の
  `sm.all_valid()` が 1 メッセージだけ落ちて `inputsOK=0` になる。upstream はこれを即
  `ET.SOFT_DISABLE` で拾うので **softDisabling に入り warningSoft が鳴る**が、次のメッセージで
  復帰するため実際の解除には至らない = 音と表示だけの偽アラート (実測 7h で 6 件)。
  ⇒ GS は **窓を超えて続いたときだけ**イベントを上げる。本物 (起動直後の 0.5s 以上) は素通しする。
  根拠と実測 = archive/probes/_alert_sound_trace.py / _locationd_invalid_window.py
  12-09: 連続フレーム数は alert_debounce.py の LocalizationDebounce が持つ。selfdrived.py は上流の条件式を over() で包むだけ。
  """
  ns = _load_alert_debounce()
  window = ns['LOCALIZATION_DEBOUNCE_FRAMES']
  # 定義は `int(0.6 / DT_CTRL)` = 100Hz で 60 フレーム (c4 の実値も 60)
  assert window == 60, \
    f'デバウンス窓が {window} フレーム = 0.6 秒でなくなっている (実測の最長 0.47s = extrinsicsCalibration 巻き込み分を割れなくなる)'

  # 窓までは黙り、窓を超えたフレームで上がり、NG が続く間は上がったまま
  d = ns['LocalizationDebounce']()
  outs = [d.over('locationd', True) for _ in range(window + 5)]
  assert not any(outs[:window]) and all(outs[window:]), '「窓ちょうどまで黙り、超えたら上がる」になっていない'
  # 一過性 (実測の最長 0.47 秒) は何度来ても上がらない = NG が途切れたら数え直す
  d = ns['LocalizationDebounce']()
  for _ in range(20):
    outs = [d.over('locationd', True) for _ in range(47)]
    assert not any(outs), '0.47 秒の一過性 NG で上がった (偽アラートが戻る)'
    assert not d.over('locationd', False)
  # 3 つのイベントは別々に数える
  d = ns['LocalizationDebounce']()
  for _ in range(window + 1):
    d.over('posenet', True)
  assert not d.over('paramsd', True), '別のイベントと連続フレーム数を共有している'
  assert d.over('posenet', True)
  # ⚠ 免除 (big_model_settling) 中に戻さないと、免除が明けた瞬間に溜まった分で即発火して意味が無くなる
  d.reset()
  assert not d.over('posenet', True), 'reset() で連続フレーム数が戻っていない'
  # 12-09 まで selfdrived.py に直接書いていた数え方 (NG なら +1、そうでなければ 0、窓を超えたら上げる) と、乱れた入力でも同じ答えになる
  import random
  rng = random.Random(7)
  d, count, fired = ns['LocalizationDebounce'](), 0, 0
  for _ in range(20000):
    bad = rng.random() < 0.985   # 窓 (59 フレーム) を超える連続が何度も出る割合
    count = count + 1 if bad else 0
    fired += count > window
    assert d.over('locationd', bad) == (count > window), '連続フレーム数の数え方が変わった'
  assert fired > 100, 'この入力では窓を超える場面が出ていない = 数え方を試せていない'

  # selfdrived.py 側の形: 3 つとも上流の条件 (一度も受信していないメッセージは seen で守る) を over() で包み、免除中は戻す
  src = _read(SELFDRIVED_PY)
  seen_dm = r"self\.sm\.seen\['deviceMotion'\] and not self\.sm\['deviceMotion'\]"
  for name, cond, ev in (('posenet', seen_dm + r'\.posenetOK', 'posenetInvalid'),
                         ('locationd', seen_dm + r'\.inputsOK', 'locationdTemporaryError'),
                         ('paramsd', r"self\.sm\.seen\['vehicleParameters'\] and not self\.sm\['vehicleParameters'\]\.valid and[^:]*",
                          'paramsdTemporaryError')):
    assert re.search(rf"if self\.loc_debounce\.over\('{name}', {cond}\):\s*\n\s*self\.events\.add\(EventName\.{ev}\)", src), \
      f'{ev} が窓を通さず即上がる形に戻っている (upstream の素の if に戻った疑い)'
  assert 'self.loc_debounce = LocalizationDebounce()' in src, 'SelfdriveD がデバウンスのカウンタを作っていない'
  assert re.search(r'else:\s*\n\s*self\.loc_debounce\.reset\(\)', src), \
    '免除中のカウンタリセットが無い = 免除が明けた瞬間に溜まった分で即発火する'


def _load_alert_debounce():
  """alert_debounce を import せず (PC では cereal が無い) 定数・comm_issue_event・LocalizationDebounce だけを取り出して実行する。"""
  import ast
  import types
  tree = ast.parse(_read(ALERT_DEBOUNCE_PY))
  want = {'LOCALIZATION_DEBOUNCE_FRAMES', 'LocalizationDebounce',
          'COMM_INVALID_DEBOUNCE_SERVICES', 'COMM_INVALID_DEBOUNCE_FRAMES', 'comm_issue_event'}
  nodes = [n for n in tree.body if (isinstance(n, (ast.FunctionDef, ast.ClassDef)) and n.name in want) or
           (isinstance(n, ast.Assign) and any(isinstance(t, ast.Name) and t.id in want for t in n.targets))]
  assert len(nodes) == len(want), 'alert_debounce.py の定数 / comm_issue_event / LocalizationDebounce がモジュール直下に揃っていない'
  ns = {'EventName': types.SimpleNamespace(commIssue='commIssue', commIssueAvgFreq='commIssueAvgFreq'), 'DT_CTRL': 0.01}
  exec(compile(ast.Module(body=nodes, type_ignores=[]), ALERT_DEBOUNCE_PY, 'exec'), ns)
  return ns


def test_selfdrived_comm_issue_invalid_debounce_survives():
  """PLN-15 (11-21): 1 フレーム欠けの波及で valid だけ落ちた commIssue を窓で握りつぶす。

  ⚠ modeld が 1 フレーム落とす (exec スパイク / `frames out of sync`) と cameraOdometry →
  extrinsicsCalibration / driverMonitoringState / lateralDelay / vehicleParameters / lateralTorqueParameters
  が valid=0 になり、upstream の catch-all が即 commIssue (softDisabling + warningSoft 約 2 秒) を出す。
  engage は戻るので音と表示だけの偽アラート (route 155/156/157 で実測)。
  ⚠ 4Hz の 3 段連鎖なので最悪 0.75 秒 (実測最大 708ms、route 14c) ⇒ 窓は 0.8 秒。PLN-7 の 0.6 秒では漏れる。
  ⇒ alive / 周期 / 集合外の invalid は即、集合内の valid だけの NG は窓を超えたときだけ上げる。
  """
  ns = _load_alert_debounce()
  f, window, chain = ns['comm_issue_event'], ns['COMM_INVALID_DEBOUNCE_FRAMES'], ns['COMM_INVALID_DEBOUNCE_SERVICES']
  assert window >= 76, f'窓 {window} フレームは 4Hz 3 段連鎖の最悪 0.75 秒より短い'
  assert window <= 100, f'窓 {window} フレームは長すぎる (soft disable の 3 秒に食い込む)'
  assert chain == {'extrinsicsCalibration', 'lateralDelay', 'lateralTorqueParameters', 'deviceMotion',
                   'vehicleParameters', 'driverMonitoringState'}, '対象集合が変わった。広げるなら安全側を見直すこと'

  # 集合内だけの NG: window フレームまでは黙り、window + 1 で発火
  frames = 0
  for _ in range(window):
    ev, frames = f(True, True, {'extrinsicsCalibration', 'lateralDelay'}, frames)
    assert ev is None
  ev, frames = f(True, True, {'lateralDelay'}, frames)
  assert ev == 'commIssue'

  # alive / 周期 / 集合外は即発火
  assert f(False, True, set(), 0)[0] == 'commIssue'
  assert f(True, False, set(), 0)[0] == 'commIssueAvgFreq'
  assert f(True, True, {'pandaStates'}, 0)[0] == 'commIssue', 'panda の comms_healthy 落ちまで遅らせている'
  assert f(True, True, {'lateralDelay', 'longitudinalPlan'}, 0)[0] == 'commIssue'

  # alive 異常から復帰して valid だけ残っても、窓を数え直さず鳴り続ける (アラートに穴を開けない)
  _, frames = f(False, True, {'lateralDelay'}, 0)
  assert f(True, True, {'lateralDelay'}, frames)[0] == 'commIssue'

  src = _read(SELFDRIVED_PY)
  assert 'from openpilot.selfdrive.selfdrived.alert_debounce import BIG_MODEL_WARMUP, LocalizationDebounce, comm_issue_event' in src, \
    'selfdrived.py が窓の定数と判定を alert_debounce から取っていない'
  assert re.search(r'comm_event, self\.comm_invalid_frames = comm_issue_event\(', src), '本体から comm_issue_event を呼んでいない'
  assert re.search(r'if comm_ok or big_model_settling:\s*\n\s*self\.comm_invalid_frames = 0', src), \
    'カウンタのリセット条件が変わった (他の disable イベント中に 0 に戻すと窓の分だけ穴が開く)'
  assert "'suppressed': comm_event is None" in src, 'swaglog の commIssue に suppressed が無い (発火の変化がログに出ない)'


def test_modeld_restart_on_crash_survives():
  """08-29/08-30: chestnut の GPU ハングで modeld が落ちたら manager が再起動する (big のまま復帰)。

  ⚠⚠ 回数で諦めてはいけない — 08-30 実車: 30-60s 間隔は 10 連続 `no pcie`、4 分 28 秒空けた 1 回で復帰。
  効くのは待ち時間なので、倍々 backoff + 上限 300s + 「生きられたら忘れる」の 3 点セット。
  """
  cfg = _read(PROCESS_CONFIG_PY)
  assert re.search(r'NativeProcess\("modeld_tinygrad".*restart_on_crash=True', cfg), \
    'modeld_tinygrad に restart_on_crash=True が付いていない = ハング後 1 走行まるごと無モデル'
  assert _class_literal(PROCESS_PY, 'ManagerProcess', 'RESTART_BACKOFF') == 10.0
  assert _class_literal(PROCESS_PY, 'ManagerProcess', 'RESTART_BACKOFF_MAX') == 300.0
  assert _class_literal(PROCESS_PY, 'ManagerProcess', 'CRASH_FORGET') == 300.0
  src = _read(PROCESS_PY)
  assert re.search(r'def reap_if_crashed\(self\)', src), 'reap_if_crashed が落ちている'
  assert re.search(r'\n\s+self\.reap_if_crashed\(\)\s*\n\s+if self\.proc is not None:', src), \
    'NativeProcess.start() が reap_if_crashed を呼んでいない = 定義だけ残って再起動しない'
  assert re.search(r'RESTART_BACKOFF\s*\*\s*\(\s*2\s*\*\*\s*self\.crash_count\s*\)', src), '倍々 backoff が落ちている'
  assert re.search(r'now - self\.last_start_t > self\.CRASH_FORGET', src), \
    '忘却の基準が「生きられた時間」でなくなっている (最後のクラッシュ基準だと待ちが伸びない)'
  # 11-21 Fable review: PythonProcess.start() が起動時刻を残さず、Python プロセス (locationd など) では忘却が一度も成立しなかった
  assert len(re.findall(r'self\.proc\.start\(\)\s*\n(?:\s*#.*\n)*\s*self\.last_start_t = time\.monotonic\(\)', src)) >= 2, \
    'NativeProcess / PythonProcess のどちらかが start() で last_start_t を更新していない'


def test_modeld_nonfinite_output_is_capped():
  """11-21 Fable review: 非有限の出力は 1 フレーム捨てて走り続ける (09-01) が、連続したら落ちて再起動に任せる。

  上限が無いと、毎フレーム NaN になったとき modeld は生きたまま何も publish しない (manager からは正常に見える)。
  """
  assert 2 <= _literal(MODELD_PY, 'NONFINITE_MAX_FRAMES') <= 20, '上限が 1 (= 上流の即 raise) か、1 秒超 (= 無言の時間が長い)'
  src = _read(MODELD_PY)
  capped = (r'self\.nonfinite_frames \+= 1\s*\n\s*if self\.nonfinite_frames >= NONFINITE_MAX_FRAMES:\s*\n\s*raise RuntimeError' +
            r'[\s\S]{0,200}?return None\s*\n\s*self\.nonfinite_frames = 0')
  assert re.search(capped, src), '非有限フレームの連続上限 (数える → 上限で raise → 有限なら 0 に戻す) が崩れた'


def test_modeld_keeps_raise_and_restart_instead_of_small_fallback():
  """09-01 user 判断: 上流の「big 失敗 → small へ降格して走り続ける」は採らない。

  big と small の実力差が大きい。ロード失敗 = reset_chestnut + **raise** → manager が
  再起動 (上のテスト) で big のまま復帰する。⚠ 追従で上流の降格経路が戻ると raise しないので気付けない劣化。

  ⚠ 12-04 に絞った: route 159-171 (約 20 時間) で 1 度も動いていなかったロードの再試行・自己復旧 (c4 の自動再起動)・
  落ちる直前のスナップショットを外した。残しているのは「降格しない」本体と、hang 後に big へ戻るための
  USB リセット・即死 (`os._exit`)・非有限の 1 枚捨て。
  """
  src = _read(MODELD_PY)
  assert re.search(r'raise RuntimeError\(f"eGPU model load failed', src), \
    'ロード失敗で raise していない = 上流の small 降格に戻っている (黙って small で走る)'
  assert 'fall back to small' not in src, '上流の「走行中に small へ降格」が残っている'
  assert 'falling back to small' not in src, '走行中の small 降格 (上流の cloudlog) が戻っている'
  assert 'small_model' not in src, '降格先の small_model が復活している = 路線が戻った'
  # ⚠ 09-07 追従: 上流 (#1993) は ChestnutModelError を降格経路から切り離し、
  # 「big のロードに失敗した」フラグとして put/remove するようになった (stock modeld.py も同型)。
  # GS も raise する前に立てるので路線とは矛盾しない ⇒ param 名を見張りに使うのはやめ、
  # 降格の実体 (small_model / falling back) で判定する。
  # ロード失敗: USB をリセットしてから落ちる (ハングした GPU は殺し直すだけでは戻らない)
  load_fail = src[src.index('if model is None:'):]
  load_fail = load_fail[:load_fail.index('raise RuntimeError(f"eGPU model load failed')]
  assert 'reset_chestnut()' in load_fail, 'ロード失敗で USB リセットをせずに落ちている (再ロードしても戻らない)'
  # 上流の「onroad を 1 回入れ直して再試行」は GS では使わない (manager の再起動が兼ねる)。混ざると二重になる
  assert 'params.put_bool("ChestnutRetry"' not in src and 'params.put_bool("OnroadCycleRequested"' not in src, \
    '上流の onroad 入れ直し経路が混ざった'
  # 走行中の例外を握る try が model.run の周りに戻っていないこと (上流はここで握って降格する)
  assert re.search(r'\n    send_chestnut = \(chestnut_state is not None and[^\n]*\n[^\n]*\n    model_output = model\.run\(', src), \
    'model.run が例外を握る try の中に戻った / 呼び出しの形が変わった'


GS_CHESTNUT_RECOVER = ['chestnut_device_path', 'reset_chestnut', 'exit_after_crash', 'USBDEVFS_RESET']


@pytest.mark.parametrize('name', GS_CHESTNUT_RECOVER)
def test_gs_chestnut_recover_survives(name):
  """eGPU が固まったあとの復帰 (GS 追加分)。12-06 に上流の helpers.py から chestnut_recover.py へ出した。"""
  assert name in _toplevel_names(CHESTNUT_RECOVER_PY), f'{CHESTNUT_RECOVER_PY} から {name} が消えた'


def test_chestnut_recover_finds_device_like_upstream():
  """chestnut_recover.chestnut_device_path は、上流の helpers.chestnut_present と同じ見分け方を写して持っている
  (上流は bool しか返さないので、リセットに要る sysfs のディレクトリは自前で探す)。

  ⚠ 上流が見分け方を変えたらここが落ちる → chestnut_recover.py も同じに直す。直さないと USB リセットが黙って空振りする。
  """
  rule = 'if is_chestnut_usb_id(*usb_id) and product == CHESTNUT_USB_PRODUCT:'
  assert rule in _read(MODELD_HELPERS_PY), '上流の chestnut の見分け方が変わった (chestnut_recover.py を合わせる)'
  assert rule in _read(CHESTNUT_RECOVER_PY), 'chestnut_recover.py の見分け方が上流と違う'
  # modeld.py は GS の後始末を chestnut_recover から取る (helpers.py は上流のまま)
  assert 'from openpilot.sunnypilot.modeld_v2.chestnut_recover import reset_chestnut, exit_after_crash' in _read(MODELD_PY)


def test_blendful_wide_lane_guard_survives():
  """11-02: Blendful (upstream #2073) は左右の線の真ん中を目標にするので、センターラインの無い対面通行で
  両側の外側線を自分の車線と見ると道路の真ん中へ寄せる (user 指摘)。線の間隔が 4.0-4.4m で効きを落とし、モデルの左寄りに任せる。

  ⚠ blendful.py は sunnypilot 本家のファイル。追従で本家版に戻るとガードが黙って消え、対面通行で真ん中へ寄る癖が戻る。
  """
  assert _literal(BLENDFUL_PY, 'WIDE_LANE_FADE') == (4.0, 4.4), '幅ガードの帯が変わった (実測の根拠は blendful.py のコメント)'
  src = _read(BLENDFUL_PY)
  assert 'lane_trust *= wide_scale' in src, 'trust に幅ガードを掛けていない'
  assert re.search(r'if wide_scale >= 1\.0:.*\n\s*self\.lane_width\.update', src), '広い道の幅を車線幅として覚えないガードが消えた'


def test_blendful_heading_damping_survives():
  """11-03: Blendful ON で新東名 (105-127km/h) に 4-5 秒周期の緩い蛇行 (OFF 比で揺れ +30%、user 指摘)。中心のずれだけを見て
  寄せると線の見え方の揺らぎを追いかけるので、車線に対する向き (線の傾き) に逆らう項を足した。シミュレーションの根拠は blendful.py のコメント。

  ⚠ blendful.py は sunnypilot 本家のファイル。追従で本家版に戻ると黙って消え、高速の蛇行が戻る。
  """
  assert _literal(BLENDFUL_PY, 'HEADING_DAMP') == 0.6, '向きの項の強さが変わった'
  assert _literal(BLENDFUL_PY, 'HEADING_SPEED') == (22.2, 27.8), '向きの項を効かせる速度帯が変わった (確かめたのは高速だけ)'
  src = _read(BLENDFUL_PY)
  assert re.search(r'self\.smooth = self\.smooth \+ .*\n\s*target \+= self\.heading', src), \
    '向きの項を中心寄せのなましの後で足していない (なますと遅れて揺れを押す側に回る)'
  assert re.search(r'self\.heading = float\(self\.trust \*', src), '向きの項を信頼度で落としていない (車線変更・回避で邪魔をする)'
  # 傾きの揺らぎは 22-66m 先の中心のずれになって効くので、高速の直線では寄せ量 (dk) をなます。trust には掛けない
  assert _literal(BLENDFUL_PY, 'DK_SLOW_TAU') == 2.0, '寄せ量のなましの時定数が変わった'
  assert 'return float(self.trust * self.dk_slow)' in src, '寄せ量のなましを出力に使っていない'


def test_blendful_min_speed_survives():
  """12-04: Blendful の中心寄せの下限を上流の 5.0 m/s (18km/h) から 2.0 m/s (7km/h) に下げた
  (user「渋滞で偏りが治らないから下げたかった」)。渋滞・徐行でも車線の真ん中へ寄せる。

  根拠は blendful.py のコメント (実走の白線データに blendful.py を当てた再計算)。
  ⚠ blendful.py は sunnypilot 本家のファイル。追従で本家版に戻ると黙って 18km/h に戻り、渋滞で寄せなくなる。
  ⚠ 値は実走で決める途中 (下げるほど渋滞で効くが、極低速でハンドルを大きく動かす時間が増える)。
  """
  assert _literal(BLENDFUL_PY, 'MIN_SPEED') == 2.0, \
    '中心寄せの下限が変わった (値は user 判断。上げると渋滞で効かず、下げると極低速でハンドルが大きく動く。blendful.py のコメント)'
  src = _read(BLENDFUL_PY)
  assert 'fading = not active or v_ego < MIN_SPEED' in src, '下限未満で補正を抜く条件が変わった'
  # 上流のテストが下限を数字で持つと、下限を動かしたときに黙って意味が変わる (4.0 m/s は今は「効いている」速度)
  tests = _read('openpilot/sunnypilot/modeld_v2/tests/test_blendful.py')
  assert 'MIN_SPEED - 0.5' in tests and 'def test_lets_go_before_a_stop' in tests, \
    'Blendful のテストが下限を定数から取っていない / 止まるまでに補正を抜くテストが落ちた'


def _class_def(rel: str, cls: str) -> ast.ClassDef:
  for node in ast.parse(_read(rel), filename=rel).body:
    if isinstance(node, ast.ClassDef) and node.name == cls:
      return node
  pytest.fail(f"{rel} に class {cls} が無い")


def _method_args(cls: ast.ClassDef, name: str) -> list[str] | None:
  for node in cls.body:
    if isinstance(node, ast.FunctionDef) and node.name == name:
      return [a.arg for a in node.args.args] + ([f"*{node.args.vararg.arg}"] if node.args.vararg else [])
  return None


def test_blendful_readout_survives():
  """12-09: 走行画面の上中央に出る Blendful の表示 (寄せている量の数字・向きの矢印・バー) を GS 側に残している。
  上流は sunnypilot #2172「ui: remove blendful pill」で描画ごと削除した。user「表示は維持したい いまのところ。
  これを退けて他のを入れてきたら考える」。

  置き方 = blendful_readout.py (GS 専用) が上流の BlendfulRenderer を継承し、mici の ModelRendererSP は import を 1 行差し替えるだけ。
  ⚠ mici の model_renderer.py は sunnypilot 本家のファイル。追従で本家版に戻ると import が元に戻り、表示が黙って消える。
  ⚠ 上流が別の形の表示を入れてきたら (下の最後の assert が落ちる)、user に伝えて GS の表示を外すか聞く。
  """
  mici = _read(MICI_MODEL_RENDERER_SP_PY)
  assert 'from openpilot.selfdrive.ui.sunnypilot.onroad.blendful_readout import BlendfulReadoutRenderer as BlendfulRenderer' in mici, \
    'mici の走行画面が GS の表示つきの描画クラスを使っていない (追従で import が上流版に戻った)。Blendful の数字と矢印が消える'
  assert 'BlendfulRenderer(rect_relative=True)' in mici, 'mici の走行画面の Blendful 描画の作り方が変わった (表示の位置がずれる)'

  readout = _class_def(BLENDFUL_READOUT_PY, 'BlendfulReadoutRenderer')
  assert [b.id for b in readout.bases if isinstance(b, ast.Name)] == ['BlendfulRenderer'], '表示のクラスが上流の描画クラスを継承していない'
  assert _method_args(readout, '_draw_readout') == ['self', 'rect'], '表示を描く処理が消えた'
  src = _read(BLENDFUL_READOUT_PY)
  assert 'super().update(renderer, max_idx, *map_args)' in src and 'super().draw(rect)' in src, \
    '表示のクラスが上流の update / draw を呼んでいない (青い中心線が消える)'
  assert 'blendful.blendfulCurvature * lookahead ** 2 / 2' in src, '表示する寄せ量の式が変わった (曲率 x 先読み距離^2 / 2 = 横の寄せ量 [m])'

  # 継承の前提: 上流の描画クラスの形。変わると c4 の UI が走行画面に入った瞬間に落ちる
  base = _class_def(BLENDFUL_UI_PY, 'BlendfulRenderer')
  assert _method_args(base, 'update') == ['self', 'renderer', 'max_idx', '*map_args'], '上流の BlendfulRenderer.update の引数が変わった'
  assert _method_args(base, 'draw') == ['self', 'rect'], '上流の BlendfulRenderer.draw の引数が変わった'
  assert _method_args(base, '_color') == ['self', 'rgb', 'alpha'], '上流の BlendfulRenderer._color が変わった (表示の色と透明度に使う)'
  base_src = ast.get_source_segment(_read(BLENDFUL_UI_PY), base)
  for attr in ('self._center_points', 'self._trust', 'self._alpha'):
    assert attr in base_src, f'上流の BlendfulRenderer から {attr} が消えた (GS の表示が読んでいる)'

  assert 'draw_text' not in _read(BLENDFUL_UI_PY) and 'measure_text' not in _read(BLENDFUL_UI_PY), \
    '上流が Blendful の描画に文字の表示を入れてきた。GS の表示 (blendful_readout.py) と二重になるので、user に伝えてどちらを残すか聞く'


def _gs_readout_mode(monkeypatch, tmp_path):
  """gs_readout_mode.py を、openpilot の hardware を偽物に差し替えて読み込む (Windows でも動かすため)。"""
  import importlib.util
  import sys
  import types
  hw_pkg = types.ModuleType('openpilot.common.hardware')
  hw_pkg.PC = True
  hw_mod = types.ModuleType('openpilot.common.hardware.hw')
  hw_mod.Paths = types.SimpleNamespace(comma_home=lambda: str(tmp_path / 'home'))
  monkeypatch.setitem(sys.modules, 'openpilot.common.hardware', hw_pkg)
  monkeypatch.setitem(sys.modules, 'openpilot.common.hardware.hw', hw_mod)
  monkeypatch.delenv('GS_READOUT_MODE_PATH', raising=False)
  spec = importlib.util.spec_from_file_location('gs_readout_mode_t', REPO_ROOT / GS_READOUT_MODE_PY)
  mod = importlib.util.module_from_spec(spec)
  spec.loader.exec_module(mod)
  return mod


def test_distance_button_toggles_readout_not_personality(monkeypatch, tmp_path):
  """12-13 user「more aggressive でしか使わないし車間取りたいほど op が危ういわけではない」
  「車間ボタンだから Blendful の表示場所にさっきの内容 (先行車の距離と速度) を入れてトグル」。

  同日「車間じゃなくて lka を表示切り替えに。車間は車の画面の車間選択も動くから」。
  LKA スイッチ (bus1 0x160 byte4 bit7、carstate が altButton2 で出す) を離したら走行画面の上中央の表示を
  Blendful <-> 先行車で切り替える。車間ボタン (gapAdjustCruise) は何もしない (personality も回さない)。
  selfdrived が小さなファイルに書き、UI (blendful_readout.py) が 0.5 秒ごとに読む
  (Params のキーを足すと params_keys.h = C++ の作り直しが要るため)。
  ⚠ 追従で selfdrived が上流版に戻ると、ボタンでまた personality が回る (今の moreAggressive から 1 回で relaxed に飛ぶ)。
  """
  src = _read(SELFDRIVED_PY)
  m = re.search(r"if any\(not be\.pressed and be\.type == ButtonType\.altButton2 for be in CS\.buttonEvents\):\n(\s+)(.+)\n", src)
  assert m, 'LKA スイッチ (altButton2) を見る所が無くなった'
  assert m.group(2).strip() == 'gs_readout_mode.toggle()', 'LKA スイッチで表示を切り替えていない'
  assert 'ButtonType.gapAdjustCruise' not in src, '車間ボタンを何かに使っている (上流版に戻って personality を回している?)'
  assert "self.params.put('LongitudinalPersonality'" not in src, 'selfdrived が personality を書いている = 車間ボタンでまた回る'
  assert 'from openpilot.common import gs_readout_mode' in src

  mod = _gs_readout_mode(monkeypatch, tmp_path)
  assert mod.read() == mod.BLENDFUL, 'ファイルが無いときは Blendful (これまでどおり)'
  assert mod.toggle() == mod.LEAD and mod.read() == mod.LEAD
  assert mod.toggle() == mod.BLENDFUL and mod.read() == mod.BLENDFUL
  (tmp_path / 'home' / 'gs_readout_mode').write_text('garbage')
  assert mod.read() == mod.BLENDFUL, '読めない中身は Blendful'
  monkeypatch.setenv('GS_READOUT_MODE_PATH', str(tmp_path / 'file_not_dir' / 'x'))
  (tmp_path / 'file_not_dir').write_text('')
  mod.toggle()  # 書けなくても例外を出さない (selfdrived を止めない)

  ui = _read(BLENDFUL_READOUT_PY)
  readout = _class_def(BLENDFUL_READOUT_PY, 'BlendfulReadoutRenderer')
  assert _method_args(readout, '_draw_lead') == ['self', 'rect'], '先行車の表示を描く処理が消えた'
  assert 'gs_readout_mode.read()' in ui and 'self._mode == gs_readout_mode.LEAD' in ui, 'UI が LKA スイッチの切り替えを読んでいない'
  assert "ui_state.sm['radarState'].leadOne" in ui and 'lead.dRel' in ui and 'lead.vLead' in ui, \
    '先行車の表示が planner と同じ radarState.leadOne の距離・速度を見ていない'


def test_tinygrad_flock_self_contention_fix_survives():
  """08-31/09-01: chestnut ハング後の再ロードが「自分の持つ flock」で永久に EBUSY になる自家中毒 (決着 11286f3991)。

  同じプロセスからの再取得は既存 fd を返し、失敗時は fd を閉じる。⚠ tinygrad 総入れ替え (09-02 上流) で
  上流の system.py は flock に触れていない = 吸収されていないので維持が要る。
  """
  src = _read(TG_SYSTEM_PY)
  assert re.search(r'def _held_locks\(self\)', src), '_held_locks が落ちている'
  assert re.search(r'if \(cached:=self\._held_locks\.get\(name\)\) is not None: return cached', src), \
    '同一プロセスからの再取得が既存 fd を返していない (自家中毒が再発する)'
  assert re.search(r'except OSError:\s*\n\s*os\.close\(fd\)', src), '取得失敗時に fd を閉じていない (leak して次回も衝突)'
  assert re.search(r'self\._held_locks\[name\] = self\.lock_fd = fd', src), '取得した fd を記録していない'


def test_tinygrad_usb_reload_v3_survives():
  """09-01/09-02: eGPU 再ロード時の EBUSY 対策 (claim 手放し + v3 の raw release + 診断ログ)。

  ① libusb の detach/reset が自分で claim した iface 0 を set_configuration の前に release する (09-01)
  ② v3: raw ioctl で release し、前後の所有 fd/driver を `[usb-v3]` で stderr に残す (09-02)。
  ⚠ 判定材料 (次のハングでの `[usb-v3]` ログ) がまだ出ていない = 消すな。順序も見る。
  """
  src = _read(TG_USB_PY)
  assert _literal(TG_USB_PY, '_USBDEVFS_RELEASEINTF') == 0x80045510
  assert _literal(TG_USB_PY, '_USBDEVFS_GETDRIVER') == 0x41045508
  for name in ('_gs_devnode', '_gs_own_fds', '_gs_getdriver', '_gs_log', '_gs_raw_release'):
    assert name in _toplevel_names(TG_USB_PY), f'{name} が落ちている'
  i_reset = src.find('libusb_reset_device)(self.handle)')
  i_release = src.find('libusb.libusb_release_interface(self.handle, 0)')
  i_raw = src.find('_gs_raw_release(self.handle, 0)')
  i_setcfg = src.find('libusb_set_configuration)(self.handle, 1)')
  assert -1 not in (i_reset, i_release, i_raw, i_setcfg), f'呼び出しが見つからない: {(i_reset, i_release, i_raw, i_setcfg)}'
  assert i_reset < i_release < i_raw < i_setcfg, \
    'reset_device → release_interface → _gs_raw_release → set_configuration の順が崩れている'


def test_mici_update_hash_first_survives():
  """更新ボタンの表示 = hash を先頭に (version/branch は滅多に変わらず、更新の区別は hash)。

  ⚠ 上流 master (09-01) が software.py と button.py の同じ行を触っている = 次の追従で実競合する。
  """
  assert re.search(r'value = f"\{desc\[2\]\} - \{desc\[0\]\} \(\{desc\[1\]\}\)"', _read(MICI_SOFTWARE_PY)), \
    'install update の表示が upstream (version 先頭) に戻っている'
  assert re.search(r'InstallUpdateButton[\s\S]{0,400}scroll_value=True', _read(MICI_SOFTWARE_PY)), \
    'InstallUpdateButton が scroll_value=True を渡していない'
  src = _read(MICI_BUTTON_PY)
  # ⚠ 10-08 追従: 上流が BigButton に kw-only の description / description_icon を足したので、scroll_value の後ろは `)` か `, *,`
  assert re.search(r'def __init__\(self, text: str, value: str = "", icon: .*scroll: bool = False,\s*\n\s*scroll_value: bool \| None = None(\)|, \*,)', src), \
    'BigButton.__init__ の scroll_value 引数が落ちている (software.py 側が TypeError で落ちる)'
  assert re.search(r'if self\._scroll or self\._scroll_value:', src), 'value 行のスクロール背景が落ちている'


CLOCK_KICK_PY = REPO_ROOT / 'openpilot/system/hardware/clock_kick.py'
HARDWARED_PY = REPO_ROOT / 'openpilot/system/hardware/hardwared.py'

# route 189 (2026-12-04、big core の実クロックが出なかった走行) で selfdrivedLagging が出始めた時刻 [走り出しからの秒]
_LAG_189 = (31.4, 64.9, 70.7, 72.5, 75.4, 77.0, 83.5, 110.7, 112.8, 116.7, 118.6, 120.6, 125.4, 127.2, 136.7, 140.6, 144.6, 146.7, 148.5, 150.6)


def _load_clock_kick():
  """clock_kick.py は重い import を関数の中に置いてあるので、デバイス側のスタックなしでそのまま読める。"""
  import importlib.util
  spec = importlib.util.spec_from_file_location('gs_clock_kick', CLOCK_KICK_PY)
  mod = importlib.util.module_from_spec(spec)
  spec.loader.exec_module(mod)
  return mod


def test_clock_kick_policy_fires_on_first_lagging():
  """big core の実クロックが出ない状態からの自動復旧 (12-04): lagging を 1 回見たら 1 段下げて戻す、まだ続けば次は上げて戻す。

  c4 の big core は走り出しにまれに「表示は 1689.6MHz、実際は 700-750MHz」になり、core 4 の運転系が 100Hz を割って
  System Lagging が出続ける (11-02 route 122、12-04 route 189)。周波数の上限を 1 段動かして戻すと再起動なしで治る。
  user 12-04「lagging 1 回で発動させてもいいかもね」: 正常な走行では selfdrivedLagging は 1 回も出ず、蹴りは 0.3 秒ほどで終わる。
  """
  ck = _load_clock_kick()
  assert ck.MIN_SLOTS == 1
  assert ck.COOLDOWN > ck.WINDOW, '蹴りが効くまでの間に出ていた lagging で、次の蹴りが入ってしまう'
  p = ck.ClockKickPolicy()
  p.reset(1000.0)
  fired = [(s, d) for s in _LAG_189 if (d := p.update(1000.0 + s, True)) is not None]
  # route 189 の時刻列: 最初の 31.4 秒で下げる。効かなかったとして 20 秒あけた次の lagging で上げる、また下げる、…
  assert fired == [(31.4, 'down'), (64.9, 'up'), (110.7, 'down'), (136.7, 'up')], fired

  # 走り出し 20 秒は数えない (起動直後は別の理由でも出る)
  p.reset(0.0)
  assert all(p.update(t, True) is None for t in (5.0, 7.0, 9.0, 11.0, 13.0, 15.0, 17.0, 19.0))
  assert p.update(20.0, True) == 'down'

  # 蹴りが効くまでの 1〜2 秒に出ていた lagging では、20 秒たっても次は入らない (直っている)
  assert [p.update(t, True) for t in (20.5, 21.0, 21.5)] == [None, None, None]
  assert all(p.update(21.5 + k, False) is None for k in range(1, 200))
  assert p.kicks == 1

  # 効いていない (20 秒の間も出続けた) ときは、明けた最初のメッセージで逆向きを試す。そのメッセージ自体は lagging でなくてもよい
  p.reset(0.0)
  assert p.update(30.0, True) == 'down'
  assert all(p.update(30.0 + k, True) is None for k in range(1, 19))
  assert p.update(50.0, False) == 'up'


def test_clock_kick_policy_is_bounded():
  """lagging が止まらなくても蹴るのは 1 走行 6 回まで・20 秒以上あける (別の原因の lagging で周波数を動かし続けない)。"""
  ck = _load_clock_kick()
  p = ck.ClockKickPolicy()
  p.reset(0.0)
  fired = [(t, d) for t in range(20, 620) if (d := p.update(float(t), True)) is not None]
  assert [d for _, d in fired] == ['down', 'up', 'down', 'up', 'down', 'up'], fired
  gaps = [b[0] - a[0] for a, b in pairwise(fired)]
  assert min(gaps) >= ck.COOLDOWN, gaps
  # 次の走行では数え直す
  p.reset(1000.0)
  assert p.kicks == 0 and not p.slots and p.last_kick_t is None


def test_clock_kick_moves_cap_one_step_and_back(tmp_path):
  """蹴り = big cluster (policy4) の scaling_max_freq を隣の周波数にして 0.2 秒後に必ず元へ戻す。"""
  ck = _load_clock_kick()
  avail = [825600, 902400, 979200, 1056000, 1209600, 1286400, 1363200, 1459200, 1536000, 1612800, 1689600, 1766400, 1843200]
  assert ck.neighbour_freq(1689600, avail, 'down') == 1612800
  assert ck.neighbour_freq(1689600, avail, 'up') == 1766400
  assert ck.neighbour_freq(825600, avail, 'down') is None
  assert ck.neighbour_freq(1843200, avail, 'up') is None
  assert ck.neighbour_freq(1700000, avail, 'down') is None, '表に無い上限は触らない'

  ck.POLICY_DIR = str(tmp_path).replace('\\', '/')
  (tmp_path / 'scaling_max_freq').write_text('1689600\n')
  (tmp_path / 'scaling_available_frequencies').write_text(' '.join(str(f) for f in avail) + ' \n')
  cap = f'{ck.POLICY_DIR}/scaling_max_freq'
  calls, sleeps = [], []

  def write(val, path):
    calls.append((val, path))

  assert ck.kick('down', write=write, sleep=sleeps.append) == (1689600, 1612800)
  assert calls == [('1612800', cap), ('1689600', cap)] and sleeps == [ck.HOLD]
  calls.clear()
  assert ck.kick('up', write=write, sleep=sleeps.append) == (1689600, 1766400)
  assert calls == [('1766400', cap), ('1689600', cap)]

  # 途中で失敗しても上限は元に戻す
  calls.clear()

  def boom(_):
    raise RuntimeError('interrupted')
  with pytest.raises(RuntimeError):
    ck.kick('down', write=write, sleep=boom)
  assert calls[-1] == ('1689600', cap), calls

  # 隣が無ければ何も書かない
  (tmp_path / 'scaling_max_freq').write_text('825600\n')
  calls.clear()
  assert ck.kick('down', write=write, sleep=sleeps.append) is None and calls == []


def test_clock_kick_probe_kicks_before_any_lagging():
  """12-05: 警告を待たず、走り出しに big core の速さを測って遅ければすぐ蹴る。

  長距離 (12-04 夜〜12-05) で自動復旧が 2 回発動した (route 18d・18f)。どちらも 1 回で治ったが、selfdrivedLagging が出るまで
  83〜97 秒かかり、出た瞬間に赤い「TAKE CONTROL IMMEDIATELY」が約 2 秒出た。AGNOS 20.6 になってから 13 走行で 3 回と頻度も上がった。
  同じ計算を小 core と big core で回した CPU 時間の比は、正常 0.38〜0.41 (12-05 に c4 の上で 300 回測った。offroad)。
  悪い状態はこのループでは未測定で、route 189 の実クロック (表示の 0.42〜0.45 倍) から 0.9 前後の見込み。0.60 を境に分ける。
  ⚠ 走行中 (高負荷) の正常値は未測定。配布後の最初の走行で swaglog の big_core_clock_probe を見る。
  """
  ck = _load_clock_kick()
  assert 0.41 * 1.4 < ck.SLOW_RATIO < 0.9 / 1.3, '境目が正常値か悪い状態の値に近すぎる'
  assert 4 not in ck.PROBE_BIG, 'core 4 は card / controlsd / selfdrived が RT で使っている'
  assert ck.PROBE_AT < ck.WARMUP, 'lagging を数え始める前に測り終える'

  # 正常: 走り出し 8 秒で 1 回測って終わり。以後は測らない (lagging だけが引き金)
  p = ck.ClockKickPolicy()
  p.reset(100.0)
  assert not p.probe_due(100.0 + ck.PROBE_AT - 0.1) and p.probe_due(100.0 + ck.PROBE_AT)
  assert p.on_probe(108.0, False) is None
  assert not any(p.probe_due(108.0 + k) for k in range(1, 3600)) and p.kicks == 0

  # 悪い状態: 測った時点ですぐ下げる (走り出し 20 秒の待ちは関係ない)。1 秒後に測り直して、治っていれば終わり
  p.reset(0.0)
  assert p.on_probe(8.0, True) == 'down'
  assert not p.probe_due(8.5) and p.probe_due(8.0 + ck.PROBE_RECHECK)
  assert p.on_probe(9.0, False) is None and not p.probe_due(100.0) and p.kicks == 1
  # 蹴った直後に残っていた lagging では、20 秒の間は蹴らない
  assert all(p.update(9.0 + k, True) is None for k in range(19))

  # 治っていなければ、測り直すたびに向きを替えて 6 回まで
  p.reset(0.0)
  t, fired = 8.0, []
  while p.probe_due(t):
    d = p.on_probe(t, True)
    fired.append(d)
    t += ck.PROBE_RECHECK
  assert fired == ['down', 'up', 'down', 'up', 'down', 'up', None], fired
  assert p.kicks == ck.MAX_KICKS and p.update(500.0, True) is None

  # lagging で蹴ったあとも 1 秒後に測り直す。まだ遅ければ 20 秒待たずに逆向き
  p.reset(0.0)
  assert p.on_probe(8.0, False) is None
  assert p.update(40.0, True) == 'down'
  assert p.probe_due(40.0 + ck.PROBE_RECHECK)
  assert p.on_probe(41.0, True) == 'up'
  assert p.on_probe(42.0, False) is None and p.kicks == 2

  # 測れない (big core がまだ offline) ときは 5 秒おきに 6 回まで試してやめる
  p.reset(0.0)
  t, tries = 8.0, 0
  while p.probe_due(t):
    assert p.on_probe(t, None) is None
    tries += 1
    t += ck.PROBE_RETRY
  assert tries == ck.PROBE_TRIES and p.kicks == 0
  # 途中で測れたら数え直す
  p.reset(0.0)
  assert p.on_probe(8.0, None) is None and p.on_probe(13.0, None) is None
  assert p.on_probe(18.0, True) == 'down' and p.probe_fails == 0


def test_clock_kick_probe_measures_ratio_and_restores_affinity():
  """測定 = このスレッドだけ小 core → big core に移して同じループの CPU 時間を取り、必ず元の core へ戻す。"""
  ck = _load_clock_kick()
  moves = []
  now = [0.0]
  cost = {frozenset(ck.PROBE_LITTLE): 0.0100, frozenset(ck.PROBE_BIG): 0.0040}   # c4 の実測に近い値 (小 5.2ms / big 2.1ms)
  cur = [None]

  def setaffinity(pid, cpus):
    assert pid == 0, '動かすのは呼んだスレッドだけ'
    moves.append(frozenset(cpus))
    cur[0] = frozenset(cpus)

  def clock():
    # 呼ばれるたびに、今いる cluster の cost の半分だけ進む = 1 サンプル (t0 → t1) の長さは cost / 2
    now[0] += cost.get(cur[0], 0.0) / 2
    return now[0]

  home = frozenset({0, 1, 2, 3, 4, 5, 6, 7})
  r = ck.probe(setaffinity=setaffinity, getaffinity=lambda pid: set(home), clock=clock)
  assert r is not None
  ratio, big_ms, little_ms = r
  assert abs(ratio - 0.40) < 0.01 and abs(big_ms - 2.0) < 0.01 and abs(little_ms - 5.0) < 0.01, r
  assert ratio < ck.SLOW_RATIO
  assert moves == [frozenset(ck.PROBE_LITTLE), frozenset(ck.PROBE_BIG), home], moves

  # 悪い状態の数字 (big が小 core より少し遅い) は境目を越える
  cost[frozenset(ck.PROBE_BIG)] = 0.0090
  moves.clear()
  assert ck.probe(setaffinity=setaffinity, getaffinity=lambda pid: set(home), clock=clock)[0] > ck.SLOW_RATIO

  # big core が 1 個も online でない (省電力中) → 測れない。それでも元の core へ戻す
  moves.clear()

  def offline(pid, cpus):
    moves.append(frozenset(cpus))
    if frozenset(cpus) == frozenset(ck.PROBE_BIG):
      raise OSError(22, 'Invalid argument')
  assert ck.probe(setaffinity=offline, getaffinity=lambda pid: set(home), clock=clock) is None
  assert moves[-1] == home, moves

  src = _read(CLOCK_KICK_PY)
  assert 'clock=time.thread_time' in src, '壁時計で測ると、RT プロセスに割り込まれた時間まで数えてしまう'
  assert src.count('do_kick(direction,') == 2 and "do_kick(direction, 'probe', now)" in src and "do_kick(direction, 'lagging', now)" in src


def test_clock_kick_thread_registered_and_never_kills_hardwared(monkeypatch):
  """hardwared はスレッドが 1 本でも死ぬと全体が終わる。復旧スレッドは中で何が起きても死なない。"""
  import sys
  import threading
  import types

  src = _read(HARDWARED_PY)
  assert 'from openpilot.system.hardware.clock_kick import clock_kick_thread' in src, 'hardwared から復旧スレッドの import が落ちている'
  assert 'threading.Thread(target=clock_kick_thread, args=(end_event,))' in src, 'hardwared が復旧スレッドを起動していない'

  logged = []
  fake_log = types.SimpleNamespace(exception=logged.append, event=lambda *a, **k: None)
  for name in ('openpilot', 'openpilot.common'):
    monkeypatch.setitem(sys.modules, name, sys.modules.get(name) or types.ModuleType(name))
  monkeypatch.setitem(sys.modules, 'openpilot.common.swaglog', types.SimpleNamespace(cloudlog=fake_log))

  ck = _load_clock_kick()

  def boom(_end_event):
    raise RuntimeError('socket failed')
  ck._run = boom
  ev = threading.Event()
  ev.set()
  ck.clock_kick_thread(ev)   # 例外を外へ出さず、end_event まで待って戻る
  assert logged == ['clock_kick_thread stopped']
  assert "str(e.name) == 'selfdrivedLagging'" in _read(CLOCK_KICK_PY), 'modeldLagging など別の lagging では動かさない'


# ===========================================================================
# PLN-17 (12-07): 止まった列で前車に付いていく (lead_creep.py)
# ===========================================================================

LEAD_CREEP_PY = 'openpilot/selfdrive/controls/lib/lead_creep.py'


def _lead_creep():
  """lead_creep.py は標準ライブラリだけで書いてある (openpilot を import しない) ので、そのまま読み込んで動かす。"""
  import importlib.util
  spec = importlib.util.spec_from_file_location('gs_lead_creep', REPO_ROOT / LEAD_CREEP_PY)
  mod = importlib.util.module_from_spec(spec)
  spec.loader.exec_module(mod)
  return mod


def _creep_run(mod, frames, creep=None, big=True):
  """frames = (車間 or None, 前車速度, 止まっているか, v_ego, ウインカー, モデルの止まれ, MPC の止まれ) の列。フレームごとの戻り値を返す。"""
  import types
  creep = creep or mod.LeadCreep(0.05)
  out = []
  for d, vl, still, v, blink, e2e_stop, mpc_stop in frames:
    lead = types.SimpleNamespace(present=d is not None, dRel=d or 0.0, vLead=vl)
    cs = types.SimpleNamespace(standstill=still, leftBlinker=blink, rightBlinker=False)
    out.append(creep.update(lead, cs, v, big, e2e_stop, mpc_stop))
  return out, creep


def _lead_pulls_away(d0=4.5, v=1.2, n=80, blink=False, e2e_stop=True, mpc_stop=False):
  """止まっている自車の前で、前車が v [m/s] で前へ進んでいく (20Hz)。既定はモデルが止まれのまま・MPC は出ろ。"""
  return [(d0 + v * 0.05 * i, v, True, 0.0, blink, e2e_stop, mpc_stop) for i in range(n)]


def test_pln17_lead_creep_releases_when_tracked_lead_moves_away():
  """12-04 route 189 seg1 の形: 前車が詰めていくのにモデルの止まれが下りない → 前車が 3m 進んだ所で外す。"""
  mod = _lead_creep()
  out, _ = _creep_run(mod, _lead_pulls_away())
  first = out.index(True)
  travelled = 1.2 * 0.05 * first
  assert 3.0 < travelled < 3.3, f'外すのが {travelled:.2f}m 進んだ所になった (3m の少し先のはず)'
  assert all(out[first:]), '外したあと、止まったまま前車が動いている間は保つ'


def test_pln17_lead_creep_ignores_short_shuffle_and_stationary_lead():
  mod = _lead_creep()
  # 前車が 2m だけ詰めて止まる = 付き合わない
  frames = _lead_pulls_away(n=34) + [(4.5 + 2.0, 0.0, True, 0.0, False, True, False)] * 200
  assert not any(_creep_run(mod, frames)[0])
  # 動かない前車
  assert not any(_creep_run(mod, [(5.3, 0.0, True, 0.0, False, True, False)] * 400)[0])
  # 車間は 3m 超まで開いたが、前車の速度が「止まっている」のまま (vision の車間だけがずれた形。11-09 route 133 seg16 の後半)
  frames = [(9.0 + 0.01 * i, 0.05, True, 0.0, False, True, False) for i in range(400)]
  assert not any(_creep_run(mod, frames)[0]), '前車が動いていないのに外した'


def test_pln17_lead_creep_restarts_count_when_lead_is_lost_or_jumps():
  """11-09 route 133 seg16: 5.3m 前の前車の lead が消え、遠くの別の止まった物が lead になる。MPC は巡航加速を出すので、ここで外すと追突する。"""
  mod = _lead_creep()
  lost = ([(5.3, 0.0, True, 0.0, False, True, False)] * 60 + [(None, 0.0, True, 0.0, False, True, False)] * 100
          + [(13.6, 0.0, True, 0.0, False, True, False)] * 200)
  assert not any(_creep_run(mod, lost)[0]), 'lead を見失ったあと、遠くの止まった物で外した'
  # 消えずに 1 フレームで別の物へ乗り換える (車間が飛ぶ)
  jump = [(5.3, 0.0, True, 0.0, False, True, False)] * 60 + [(11.0, 0.0, True, 0.0, False, True, False)] * 200
  assert not any(_creep_run(mod, jump)[0]), '車間が飛んだ先の止まった物で外した'
  # 2.9m 進んだ所で 1 フレーム消える → 数え直し。そのあと 2m 進んだだけでは外さない
  frames = _lead_pulls_away(n=49) + [(None, 0.0, True, 0.0, False, True, False)]
  frames += [(4.5 + 2.9 + 1.2 * 0.05 * i, 1.2, True, 0.0, False, True, False) for i in range(34)]
  assert not any(_creep_run(mod, frames)[0]), '見失う前に進んだ分を持ち越した'


def test_pln17_lead_creep_ignores_far_lead_at_red_light():
  """12-11 route 1a6 seg18: 赤信号で止まり、交差点の向こうを走り去る車 (18.9m から 4m/s) を lead にして外し、発進 → 運転者がブレーキ。"""
  mod = _lead_creep()
  assert not any(_creep_run(mod, _lead_pulls_away(d0=18.9, v=4.0))[0]), '遠くの走り去る車で外した (赤信号でフライングする)'
  # 境目: 近い前車 (列で詰める形) はこれまでどおり外す。12-07〜12-12 でうまく外れた 18 回は d0 が 10.6m 以下
  assert any(_creep_run(mod, _lead_pulls_away(d0=10.6, v=1.4))[0]), '近い前車で外さなくなった (列に取り残される)'
  # 乗り換えで遠くから数え直した場合も同じ (1a6 seg18 は 22.6m -> 18.9m に飛んだ所から数え直した)
  frames = [(22.6, 0.25, True, 0.0, False, True, False)] * 5 + _lead_pulls_away(d0=18.9, v=4.0)
  assert not any(_creep_run(mod, frames)[0])


def test_pln17_lead_creep_needs_model_stop_mpc_go_no_blinker_and_big_model():
  mod = _lead_creep()
  assert not any(_creep_run(mod, _lead_pulls_away(blink=True))[0]), '右左折待ち (ウインカー中) に外した'
  assert not any(_creep_run(mod, _lead_pulls_away(mpc_stop=True))[0]), 'MPC も止まれなのに外した'
  assert not any(_creep_run(mod, _lead_pulls_away(e2e_stop=False))[0]), 'モデルが止まれを出していないのに True を返した (普通の発進に手を出さない)'
  assert not any(_creep_run(mod, _lead_pulls_away(), big=False)[0]), 'small モデルで外した (検証したのは big だけ)'


def test_pln17_lead_creep_ends_on_restop_timeout_speed_and_lost_lead():
  mod = _lead_creep()
  out, creep = _creep_run(mod, _lead_pulls_away())
  assert out[-1]
  d = 4.5 + 1.2 * 0.05 * 80
  # 動き出す。発進直後は radar と vision の乗り換えで車間が飛ぶが、そこでは取り消さない
  moving = [(d, 1.5, False, 0.8, False, True, False), (d + 2.5, 1.5, False, 1.0, False, True, False), (d + 2.4, 1.5, False, 1.2, False, True, False)]
  out2, _ = _creep_run(mod, moving, creep)
  assert all(out2), '動き出した直後の車間の飛びで取り消した (止まれが戻ってぎくしゃくする)'
  # 止まり直したら終わり。そのまま前車が止まっていれば戻らない (停止保持はモデルの止まれに返す。11-11 route 138 seg94)
  out3, _ = _creep_run(mod, [(5.0, 0.0, True, 0.0, False, True, False)] * 100, creep)
  assert not any(out3), '止まり直したあとも外したまま (じりじり進む)'

  # 外したのに動き出さない → GO_TIMEOUT で取り消す
  out, creep = _creep_run(mod, _lead_pulls_away())
  held, _ = _creep_run(mod, [(d, 0.0, True, 0.0, False, True, False)] * int(mod.GO_TIMEOUT / 0.05 + 5), creep)
  assert held[0] and not held[-1], '動き出さないまま外しっぱなし'

  # MAX_V を超えたら通常に戻す / lead が消えたら戻す
  out, creep = _creep_run(mod, _lead_pulls_away())
  assert not _creep_run(mod, [(d + 3, 3.0, False, mod.MAX_V, False, True, False)], creep)[0][0]
  out, creep = _creep_run(mod, _lead_pulls_away())
  assert not _creep_run(mod, [(None, 0.0, False, 1.0, False, True, False)], creep)[0][0]


def test_pln17_planner_calls_lead_creep_and_constants_stay_safe():
  mod = _lead_creep()
  assert mod.LEAD_TRAVEL >= 3.0, '133 seg16 は vision の車間が 1.98m まで動く。2m 台に下げると余裕が無い'
  assert mod.LEAD_MIN_V >= 0.3 and mod.LEAD_MOVING_T >= 0.3, '「前車が今も動いている」の条件が緩い (止まった物への乗り換えを通す)'
  assert mod.MAX_V <= 3.0, 'ここを上げると、走行中にモデルの止まれを無視する範囲が広がる'
  assert mod.LEAD_MAX_D0 <= 12.0, '遠くの前車まで追うと、赤信号で交差点の向こうの車に付いて出る (12-11 route 1a6 seg18)'
  src = _read(LONG_PLANNER_PY)
  pat = (r"if self\.lead_creep\.update\(sm\['radarState'\]\.leadOne, sm\['carState'\], v_ego, sm\['modelV2'\]\.big, " +
         r"output_should_stop_e2e, output_should_stop_mpc\):\n\s+output_should_stop_e2e = False\n" +
         r"\s+output_a_target_e2e = max\(output_a_target_e2e, output_a_target_mpc\)\n")
  call = re.search(pat, src)
  assert call, 'planner から lead_creep の呼び出しが消えた / 形が変わった'
  assert 'self.lead_creep = LeadCreep(dt)' in src and 'self.lead_creep.reset()' in src, '生成か、縦が外れたときの reset が消えた'
  # 呼ぶ場所: MPC とモデルの止まれが出そろったあと・PLN-9 (e2e を候補に入れるかの判定) より前
  assert src.index('output_should_stop_mpc = should_stop(') < call.start() < src.index('if e2e_wants_decel('), 'lead_creep を呼ぶ位置がずれた'
  assert LEAD_CREEP_PY in GS_TOUCHED_FILES


# ===========================================================================
# 12) 走りを決める純関数を動かして見る (12-09: 文字列の見張りだけだった所に足した)
#     上流ファイルの中の「呼び出しの形」は上の各テストが見る。ここは値と分岐を実際に計算させる。
# ===========================================================================

def test_pln9_e2e_candidate_gate_behaves():
  """PLN-9 / PLN-11b の門 (e2e_wants_decel): e2e を min の候補に入れるのは、モデルが減速・停止したい場面だけ。

  上流 (Autospeed) は常に入れるので、門が落ちると lead なしの加速がモデル任せに戻る (36-54km/h で aTarget p50 0.09)。
  """
  want = {'E2E_DECEL_GATE', 'E2E_LOW_V', 'E2E_LOW_GO_MARGIN', 'E2E_SLOWDOWN_N', 'E2E_SLOWDOWN_FRAC', 'PLAN_GO_IDX', 'e2e_wants_decel'}
  gate = _exec_parts(LONG_PLANNER_PY, want, {'np': _scalar_np()})['e2e_wants_decel']

  def flat(v):
    return [v] * 33

  # 止まれと、はっきりした減速 (-0.3 より深い) は速度によらず入れる
  assert gate(20.0, 0.5, True, flat(20.0)), '止まれが立っているのに e2e が候補に入らない (停止に必須)'
  assert gate(20.0, -0.4, False, flat(20.0)), 'モデルが -0.4 で減速したいのに e2e が候補に入らない'
  # 床 (A_CRUISE_MIN = -0.3) に揃えた値は「-0.3 より深い」に入らない。planner が門に揃える前の値を渡すのはこのため (12-09)
  assert not gate(20.0, -0.3, False, flat(20.0)) and gate(20.0, -0.31, False, flat(20.0)), '門の境目が -0.3 でなくなった'
  # 巡航中: 計画速度が約 4 秒先までに 0.85 倍を下回る = 減速するつもり。変わらなければ入れない (加速は巡航候補で決める)
  assert not gate(15.0, 0.2, False, flat(15.0)), '減速するつもりのない場面で e2e が候補に入った = lead なしの加速がモデル任せに戻る'
  assert gate(15.0, 0.2, False, [15.0 - 0.2 * i for i in range(33)]), '計画が 4 秒先で 0.73 倍まで落ちるのに e2e が入らない'
  assert not gate(15.0, 0.2, False, [15.0 - 0.05 * i for i in range(33)]), '計画が 0.93 倍に落ちるだけで e2e が入った (0.85 倍が境目)'
  # 低速 (18km/h 未満): 計画が加速を描いていない限り入れる (前車なしの赤信号で巡航候補が加速しないように)
  assert gate(2.0, 0.0, False, flat(2.0)), '低速で e2e が外れた = 前車なしの赤信号で巡航候補が加速を出す'
  go = [2.0 + 0.05 * i for i in range(33)]   # 約 2.2 秒先 (PLAN_GO_IDX) で v + 0.75
  assert not gate(2.0, 0.0, False, go), '低速で計画が加速を描いても e2e が残る = 発進後 25km/h までモデルの弱い加速になる (PLN-11b)'
  assert gate(2.0, 0.0, True, go), '止まれが立っているのに低速で e2e が外れた = 赤で巡航候補が加速する'
  assert gate(2.0, 0.0, False, flat(2.0 + 0.3)), '計画が v + 0.3 ちょうどで外れた (超えたときだけ)'
  # 計画が読めない (短い) ときは上流どおり入れる (安全側)
  assert gate(15.0, 0.2, False, [15.0] * 5) and gate(2.0, 0.0, False, [])


def test_pln1_7_extra_stop_distance_behaves():
  """PLN-1_7 の上乗せ量: 前車が止まっているときだけ全量、動いていれば抜ける。停止から少し進むだけのときは上乗せしない (10-10)。"""
  want = {'EXTRA_STOP_DISTANCE', 'EXTRA_STOP_DISTANCE_BP', 'EXTRA_STOP_EGO_BP', 'get_extra_stop_distance'}
  extra = _exec_parts(LONG_MPC_PY, want, {'np': _scalar_np()})['get_extra_stop_distance']
  assert extra(0.0) == 1.0 and extra(1.0) == 1.0, '前車が止まっているのに上乗せが全量でない (PLN-14 と対の 1.0m)'
  assert extra(2.0) == 0.5 and extra(3.0) == 0.0 and extra(15.0) == 0.0, '前車が動いているのに上乗せが残る = 巡航の車間まで伸びる'
  # 止まってからの自車の最高速: 2 m/s までは上乗せなし (停止目標 6m)、4 m/s 以上で全量 (走ってきた停止は今までどおり)
  assert extra(0.0, 2.0) == 0.0 and extra(0.0, 3.0) == 0.5 and extra(0.0, 4.0) == 1.0 and extra(0.0, 30.0) == 1.0, \
    '止まってからの最高速によるフェードが変わった = 少し進んで止まり直すと 7-8m 空く挙動に戻る'


def test_pln14_v_desired_rc_behaves():
  """PLN-14 の時定数: 減速を計画している間の低速だけ 0.2 秒 (実速度へ速く寄せる)。加速・発進と 29km/h 以上は上流の 2.0 秒。"""
  want = {'V_DESIRED_RC', 'V_DESIRED_RC_DECEL', 'V_DESIRED_RC_DECEL_BP', 'get_v_desired_rc'}
  rc = _exec_parts(LONG_PLANNER_PY, want, {'np': _scalar_np()})['get_v_desired_rc']
  assert rc(3.0, 0.5) == 2.0 and rc(3.0, 0.0) == 2.0, '加速・発進 (前回の目標 >= 0) まで実速度寄りになっている (sim で評価していない)'
  assert rc(3.0, -0.5) == 0.2 and rc(5.0, -0.5) == 0.2, '止まり際 (18km/h 以下の減速) の時定数が 0.2 秒でない'
  assert abs(rc(6.5, -0.5) - 1.1) < 1e-9, '18-29km/h の間が直線でつながっていない'
  assert rc(8.0, -0.5) == 2.0 and rc(20.0, -0.5) == 2.0, '29km/h 以上の減速まで実速度寄りになっている (sim で評価していない)'


def test_more_aggressive_personality_values_behave():
  """4 段目の personality (moreAggressive、GS 追加) を、personality で分岐する関数に実際に渡して見る。

  11-06: 上流が 3 段だけの関数を足し、moreAggressive の c4 で plannerd が起動直後に落ちた (engage 不可)。
  test_every_personality_switch_handles_more_aggressive は分岐の数を文字列で数える。ここは値まで見る。
  """
  log = _fake_log()
  p = log.LongitudinalPersonality
  mpc = _exec_parts(LONG_MPC_PY, {'get_jerk_factor', 'get_T_FOLLOW'}, {'log': log})
  boost = _exec_parts('openpilot/selfdrive/controls/lib/accel_boost.py', {'get_accel_boost'}, {'log': log})['get_accel_boost']
  t_follow, jerk = mpc['get_T_FOLLOW'], mpc['get_jerk_factor']
  assert [t_follow(x) for x in (p.relaxed, p.standard, p.aggressive, p.moreAggressive)] == [1.45, 1.45, 1.25, 1.0], \
    '車間時間が変わった (moreAggressive は 1.0 秒 = aggressive より 100km/h で約 7m 近い)'
  assert [jerk(x) for x in (p.relaxed, p.standard, p.aggressive, p.moreAggressive)] == [1.0, 1.0, 0.5, 0.5], \
    '加減速の硬さが変わった (moreAggressive は aggressive と同じ)'
  assert [boost(x) for x in (p.relaxed, p.standard, p.aggressive, p.moreAggressive)] == [(0.0, 0.0), (0.15, 0.1), (0.3, 0.2), (0.3, 0.2)], \
    '上流の加速ブーストの値が変わった (moreAggressive は aggressive と同じ)'
  for f in (t_follow, jerk, boost):
    with pytest.raises(NotImplementedError):
      f(9)
  # 巡航候補の加速上限: 停止では表のまま (1.6)、108km/h では moreAggressive だけ 1.2 倍 (12-04 user 判断)
  max_accel = _load_cruise_law()['get_max_accel']
  assert all(max_accel(0.0, x) == 1.6 for x in (p.relaxed, p.standard, p.aggressive, p.moreAggressive)), '停止時の加速上限が 1.6 でない'
  assert abs(max_accel(30.0, p.standard) - 0.7333) < 1e-3 and abs(max_accel(30.0, p.moreAggressive) - 0.88) < 1e-3, \
    '108km/h の加速上限が変わった (標準 0.73、moreAggressive はその 1.2 倍 = 0.88)'


def test_readout_lead_fields_exist_in_schema():
  """12-13: UI-7 の初版が radarState.leadOne の `status` (今の schema では `present`) を読んで、
  走り出した瞬間に UI が落ちた (engage 不可 = processNotRunning)。PC の文字列テストでは通ってしまうので、
  blendful_readout.py が lead から読む項目が log.capnp の LeadData に全部あることを確かめる。"""
  import re
  capnp = _read('openpilot/cereal/log.capnp')
  body = capnp[capnp.index('struct LeadData {'):]
  body = body[:body.index('deprecated :group')]
  fields = set(re.findall(r'^\s*(\w+)\s+@\d+', body, re.M))
  used = set(re.findall(r'\blead\.(\w+)', _read(BLENDFUL_READOUT_PY)))
  assert used and used <= fields, used - fields
  assert 'lead.present' in _read(BLENDFUL_READOUT_PY)


def test_sdsu_distance_button_reads_byte2_bit0():
  """12-13: 車間ボタンが c4 に届かなかった。GS の sdsu ファーム (IS v13.25 系) は 0x2FF の byte2 bit0 で
  ボタンを送る (byte0 は VERSION 0x01 固定) のに、上流の DBC は byte0 bit7 を読んでいた。
  route 1ae の rlog で byte2 bit0 に押した記録 108 回・byte0 bit7 は 0 回。追従で DBC が上流に戻ると
  また UI-7 (車間ボタンで表示の切り替え) が効かなくなる。"""
  src = _read(TOYOTA_COMMUNITY_DBC)
  assert 'SG_ FD_BUTTON : 16|1@0+' in src
  assert 'SG_ FD_BUTTON : 7|1@0+' not in src


def test_gs_lka_switch_read_from_bus1_as_alt_button():
  """12-13: GS の LKA スイッチは bus1 の 0x160 byte4 bit7 に出る (route 1b1 で 車間→LKA→車間 の連打と一致、user 確認)。
  上流は TSS2 の LKAS_HUD しか読まないので GS では無反応だった。MADS (mads.py) が反応する lkas ではなく、
  どこも使っていない altButton2 として出す。bus1 の parser は nan = 受信チェックの対象外 (0x160 が途切れても canValid を落とさない)。"""
  dbc = _read(TOYOTA_COMMUNITY_DBC)
  assert 'BO_ 352 GS_STEERING_SW: 8 XXX' in dbc and 'SG_ LKA_BUTTON : 39|1@0+' in dbc
  cs = _read(CARSTATE_PY)
  assert 'parsers[Bus.alt] = CANParser(DBC[CP.carFingerprint][Bus.pt], [("GS_STEERING_SW", float(\'nan\'))], 1)' in cs, \
    'bus1 の parser が無い / nan でない (途切れると op が切れる)'
  assert 'CP.carFingerprint == CAR.LEXUS_GS_F and CP_SP.flags & ToyotaFlagsSP.SMART_DSU.value' in cs
  assert '{1: ButtonType.altButton2}' in cs and 'ButtonType.lkas}' not in cs.split('GS_STEERING_SW')[1], \
    'LKA スイッチを lkas で出している = MADS の横が ON/OFF してしまう'
  assert 'ButtonType.altButton2' not in _read('openpilot/sunnypilot/mads/mads.py')


def test_gs_enhanced_bsm_sides_swapped():
  """12-15: Enhanced BSM (上流 #2069) は 0x41 を左・0x42 を右として出すが、GS (日本の右ハンドル) では
  左右が逆に出た (user「bsm動いてるけど左右逆」)。0x41 / 0x42 は左右ではなく運転席側 / 助手席側らしい。
  GS だけ carState に入れる前に入れ替える。上流が右ハンドルの扱いを入れたら二重に入れ替わるので外す。"""
  bsm = _read(TOYOTA_ENHANCED_BSM_PY)
  assert 'LEFT_SIDE = 0x41' in bsm and 'RIGHT_SIDE = 0x42' in bsm, '上流が左右の番号を変えた = GS の入れ替えが要るか見直す'
  assert 'return self._hold[LEFT_SIDE] > 0, self._hold[RIGHT_SIDE] > 0' in bsm
  ext = _read(TOYOTA_CARSTATE_EXT_PY)
  i = ext.index('left_blindspot, right_blindspot = self.enhanced_bsm.update(cp)')
  tail = ext[i:i + 400]
  assert 'if self.CP.carFingerprint == "LEXUS_GS_F":' in tail
  assert 'left_blindspot, right_blindspot = right_blindspot, left_blindspot' in tail
  assert tail.index('right_blindspot, left_blindspot') < tail.index('ret.leftBlindspot |= left_blindspot'), '入れ替えが carState に入れた後にある'
  assert 'LEXUS_GS_F = PlatformConfig(' in _read('opendbc_repo/opendbc/car/toyota/values.py'), '車名の文字列が変わった = 比べている名前が合わない'
