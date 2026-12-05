"""GS450h: chestnut (eGPU) が固まったあと、big モデルへ戻るための後始末。

modeld_v2/modeld.py から 2 か所で呼ぶ: ロードに失敗して落ちる直前 (reset_chestnut) と、例外で落ちる直前 (exit_after_crash)。
落ちたあとの作り直しは manager の restart_on_crash が受け持つ (system/manager/process.py の reap_if_crashed)。

上流の selfdrive/modeld/helpers.py には手を入れない。12-06 まではそこに足していて、追従のたびに衝突していた。
"""
import fcntl
import os
import sys
import time
import traceback
from pathlib import Path

from openpilot.common.hardware.usb import CHESTNUT_USB_PRODUCT, USB_DEVICES_PATH, is_chestnut_usb_id, read_int
from openpilot.common.params import Params
from openpilot.common.swaglog import cloudlog

# _IO('U', 20)。system/hardware/chestnut/flash.py と同じ値。
# devnode に対して効くので comma ユーザーのままで ioctl できる (sysfs の authorized と違う)。
USBDEVFS_RESET = 0x5514


def chestnut_device_path() -> Path | None:
  """chestnut の sysfs デバイスディレクトリ。見つからなければ None。

  見分け方は上流の helpers.chestnut_present と同じものを写している (上流は bool しか返さない)。
  上流が変えたら GS テストの test_chestnut_recover_finds_device_like_upstream が落ちる。
  """
  for d in USB_DEVICES_PATH.glob("*"):
    try:
      usb_id = (int((d / "idVendor").read_text(), 16), int((d / "idProduct").read_text(), 16))
      product = (d / "product").read_text().strip()
      if is_chestnut_usb_id(*usb_id) and product == CHESTNUT_USB_PRODUCT:
        return d
    except Exception:
      pass
  return None


def _chestnut_devnode(d: Path) -> Path | None:
  bus, dev = read_int(d / "busnum"), read_int(d / "devnum")
  return Path(f"/dev/bus/usb/{bus:03d}/{dev:03d}") if bus and dev else None


def reset_chestnut(settle: float = 1.0) -> bool:
  """chestnut を USBDEVFS_RESET で軽くリセットする。

  GPU ハング ("Wait timeout") 後は modeld を殺し直すだけでは復帰しないための保険。
  ⚠⚠ sysfs `authorized` 0->1 の再列挙は使わない: USB 越しの PCIe が張り直されず `no pcie` で
     二度とロードできなくなる。offroad の正常時テストで通っても、ハング後の PCIe 再確立は別。
  ⚠ ioctl はハング中でも成功を返すので戻り値は「叩けたか」であって「効いたか」ではない。
  ⚠ 例外は投げない。呼び出し元は次の手 (プロセス終了 -> manager 再起動) に進む。
  """
  d = chestnut_device_path()
  if d is None:
    cloudlog.warning("reset_chestnut: chestnut not found in sysfs, skipping")
    return False
  node = _chestnut_devnode(d)
  if node is None or not os.access(node, os.W_OK):
    return False
  try:
    fd = os.open(node, os.O_WRONLY)
    try:
      fcntl.ioctl(fd, USBDEVFS_RESET, 0)
    finally:
      os.close(fd)
    time.sleep(settle)
    cloudlog.warning(f"reset_chestnut: USBDEVFS_RESET on {node}")
    return True
  except Exception:
    cloudlog.exception(f"reset_chestnut: ioctl failed on {node}")
    return False


def exit_after_crash() -> None:
  """modeld が例外で落ちる直前に、except 節の中から呼ぶ。

  eGPU で走っていたなら USB をリセットし、eGPU を開いていたらその場でプロセスを終わらせる (戻らない)。
  開いていなければ何もせず戻るので、呼び出し元はそのまま raise する。
  """
  try:
    if Params().get_bool("ChestnutActive"):
      reset_chestnut()
  except Exception:
    cloudlog.exception("reset_chestnut on crash failed")
  # ⚠⚠ eGPU を開いていたら interpreter の後始末を飛ばして即座に死ぬ。
  # 普通に raise すると atexit の tinygrad `Device.finalize()` (fini・バッファ解放) が、ハングした / いま reset した
  # GPU に timeout 待ちを積み上げ、プロセスが約 5 分死なない。manager は exitcode が出るまで再起動できない
  # (reap_if_crashed) ので、その間 big は戻らない (09-24 実車で 2 回とも 4 分 50 秒)。
  # ⚠ 順序: 例外の記録 (呼び出し元の cloudlog.exception) と reset が先。os._exit のあとには何も動かない。
  from tinygrad.device import Device
  if "AMD" in Device._opened_devices:
    traceback.print_exc()  # except 節の中から呼ばれるので、いま処理中の例外が出る
    sys.stdout.flush()
    sys.stderr.flush()
    os._exit(1)
