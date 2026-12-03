import datetime
import fcntl
import os
import subprocess
import sys
import time
from pathlib import Path

from openpilot.common.hardware import AGNOS
from openpilot.common.hardware.usb import CHESTNUT_USB_PRODUCT, USB_DEVICES_PATH, is_chestnut_usb_id
from openpilot.common.hardware.usb import read_int
from openpilot.common.hardware.hw import Paths
from openpilot.common.swaglog import cloudlog

MODELS_DIR = Path(__file__).resolve().parent / 'models'

# スナップショット置き場 (sentry の crash ログと同じ)。テストから差し替える。
# ⚠ 使うのは hardwared の stall watchdog だけ (modeld が落ちるときのスナップショットは 12-04 に外した)。
CRASH_DIR = Path(Paths.crash_log_root())  # c4 では /data/community/crashes (PC では ~/.comma/community/crashes)


def modeld_pkl_path(chestnut: bool):
  prefix = 'big_' if chestnut else ''
  return MODELS_DIR / f'{prefix}driving_tinygrad.pkl'

def load_oob(path, chestnut=False):
  from tinygrad import Context
  device = 'USB+AMD:LLVM' if chestnut else 'QCOM' if AGNOS else 'METAL' if sys.platform == 'darwin' else 'CPU:LLVM'
  with Context(DEV=device):
    from tinygrad_repo.examples.openpilot.helpers import load_pickle
    return load_pickle(path, out_of_band=True)

def chestnut_device_path() -> Path | None:
  """chestnut (eGPU) の sysfs デバイスディレクトリ。見つからなければ None。"""
  for d in USB_DEVICES_PATH.glob("*"):
    try:
      usb_id = (int((d / "idVendor").read_text(), 16), int((d / "idProduct").read_text(), 16))
      product = (d / "product").read_text().strip()
      if is_chestnut_usb_id(*usb_id) and product == CHESTNUT_USB_PRODUCT:
        return d
    except Exception:
      pass
  return None


def chestnut_present() -> bool:
  return chestnut_device_path() is not None


# _IO('U', 20)。openpilot/system/hardware/chestnut/flash.py と同じ値 (import すると CI の _toplevel_names に
# 載らないので代入で持つ)。devnode に対して効くので comma ユーザーのままで ioctl できる (sysfs の authorized と違う)。
USBDEVFS_RESET = 0x5514


def _chestnut_devnode(d: Path) -> Path | None:
  bus, dev = read_int(d / "busnum"), read_int(d / "devnum")
  return Path(f"/dev/bus/usb/{bus:03d}/{dev:03d}") if bus and dev else None


def _write_crash_file(kind: str, tag: str, text: str, note: str = "") -> Path:
  CRASH_DIR.mkdir(parents=True, exist_ok=True)
  ts = datetime.datetime.now().strftime("%Y-%m-%d--%H-%M-%S")
  path = CRASH_DIR / f"{kind}-{ts}{tag}.log"
  path.write_text(text + "\n")
  cloudlog.warning(f"save_{kind}_snapshot: {path}{note}")
  return path


def save_dmesg_snapshot(tag: str = "") -> Path | None:
  """カーネルログを crash ログの隣に残す (GS450h 追加)。呼ぶのは hardwared の stall watchdog。

  ⚠ journald は永続化されていないので再起動で dmesg は消える。
  ⚠ 例外は投げない。保存できなくても呼び出し元を止めない。
  """
  try:
    out = subprocess.run(["dmesg", "-T"], capture_output=True, text=True, timeout=10).stdout
    # c4 の dmesg は wlan のビーコン処理ログでほぼ埋まり USB / GPU の行が押し出されるので落とす。
    return _write_crash_file("dmesg", tag, "\n".join(ln for ln in out.splitlines() if "wlan:" not in ln)[-200000:])
  except Exception:
    cloudlog.exception("save_dmesg_snapshot failed")
    return None


def reset_chestnut(settle: float = 1.0) -> bool:
  """chestnut (eGPU) を USBDEVFS_RESET で軽くリセットする (GS450h 追加)。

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

def wait_for_chestnut(timeout: float = 10.) -> None:
  # the cable is detected before chestnut enumerates
  st = time.monotonic()
  while not chestnut_present():
    if time.monotonic() - st > timeout:
      raise TimeoutError("chestnut did not enumerate")
    time.sleep(0.1)

def chestnut_compiled() -> bool:
  path = modeld_pkl_path(chestnut=True)
  # the big model is only built for releases, in a dev checkout it's a git LFS pointer
  return path.is_file() and path.stat().st_size > 1024 and all(
    (MODELS_DIR / f'big_driving_warp_{size}_tinygrad.pkl').is_file() for size in ('1344x760', '1928x1208'))
