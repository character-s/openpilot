"""GS450h: 走行画面の上中央の表示を LKA スイッチで切り替える (user 12-13)。

  0 = Blendful (中心へ寄せている量・向きの矢印・バー。blendful_readout.py)
  1 = 先行車 (radar の leadOne の距離と速度。トラックのメーターにある「前の車との距離と速さ」)

user 12-13「more aggressive でしか使わないし、車間を取りたいほど op が危ういわけではない。
車間ボタンだから Blendful の表示場所にさっきの内容を入れてトグル」。
⇒ 車間ボタンは personality を回さない (selfdrived)。personality は設定画面で変える。
同日 user「車間じゃなくて lka を表示切り替えに。車間は車の画面の車間選択も動くから」
⇒ 切り替えは LKA スイッチ (bus1 0x160、carstate が altButton2 で出す)。車間ボタンは何もしない (今日より前と同じ)。

selfdrived が LKA スイッチで書き、UI (blendful_readout.py) が読む。Params のキーを足すと params_keys.h (C++) の
作り直し = c4 でのビルドが要るので、小さなファイル 1 つで渡す。再起動しても選んだ方のまま。
"""
import os
from openpilot.common.hardware import PC
from openpilot.common.hardware.hw import Paths

BLENDFUL, LEAD = 0, 1


def path() -> str:
  if os.environ.get('GS_READOUT_MODE_PATH'):
    return os.environ['GS_READOUT_MODE_PATH']
  return os.path.join(Paths.comma_home(), 'gs_readout_mode') if PC else '/data/gs_readout_mode'


def read() -> int:
  try:
    with open(path()) as f:
      return LEAD if f.read().strip() == str(LEAD) else BLENDFUL
  except OSError:
    return BLENDFUL


def toggle() -> int:
  """切り替えて新しい方を返す。書けなくても例外は出さない (selfdrived を止めない)。"""
  mode = BLENDFUL if read() == LEAD else LEAD
  p = path()
  try:
    os.makedirs(os.path.dirname(p), exist_ok=True)
    tmp = p + '.tmp'
    with open(tmp, 'w') as f:
      f.write(str(mode))
    os.replace(tmp, p)
  except OSError:
    pass
  return mode
