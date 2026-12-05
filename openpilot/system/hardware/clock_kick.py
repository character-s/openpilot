"""GS 450h (2026-12-04): get the big cores back when their real clock collapses.

On the comma four (SDM845) the big cluster sometimes ends up running at about 44% of the requested
clock right after going onroad. cpufreq, clk_measure and the OSM cycle counter all keep reporting
1689.6 MHz, but the PMU cycle counter shows 700-750 MHz: the cores flip between a full-speed and a
~2.3x slower state more than 10k times a second and spend 86-90% of the time in the slow one.
card / controlsd / selfdrived share core 4 and need about 8.5 ms of every 10 ms when healthy, so they
fall to ~89 Hz and selfdrived raises selfdrivedLagging for the rest of the drive
(route 122 on 2026-11-02, route 189 on 2026-12-04: 46 times in the first 6 minutes).

Moving the cluster to a neighbouring frequency once and back clears it without a reboot. On route 189,
1689.6 -> 1612.8 -> 1689.6 MHz took the real clock from 715 to 1676 MHz and card from 0.43 to 0.33 of a core.
Nothing the kernel exposes tells the two states apart (temperatures, cooling devices, LMh interrupts and
limits are all idle), so the trigger here is the symptom: selfdrivedLagging showing up. One sighting is enough
(user, 2026-12-04): healthy drives log no selfdrivedLagging at all, and a kick is over in about 0.3 s.

Only the step down is proven. Every other kick steps up instead, so the log shows whether that works too
(user request, 2026-12-04). Each kick is logged as `big_core_clock_kick`.

2026-12-05: on the first long trip the lagging trigger fired twice (routes 18d and 18f, 97 s and 83 s into the
drive) and one step down cleared it both times. Since AGNOS 20.6 the state shows up far more often (3 of 13
drives, before that once in about 570), and it took over 80 s of a slow core 4 before selfdrived complained,
with a red "TAKE CONTROL IMMEDIATELY" on screen when it did. So the cluster is now also measured directly a few
seconds into every drive: the same Python loop is timed (thread CPU time, so preemption does not count) on the
little and on the big cores. Healthy big cores need 0.40 of the little cores' time (0.38-0.41 over 300
measurements on the device, offroad). Collapsed ones were not measured with this loop; the real clock was 0.42-0.45
of the requested one on route 189 and another Python loop took 2.2-2.3 times as long, so about 0.9 is expected.
A slow reading kicks right away, and every kick is followed by another measurement that decides whether the other
direction is tried. Each measurement is logged as `big_core_clock_probe`.

Heavy imports stay inside the functions so the policy can be unit tested without the device stack.
"""
import os
import time
from collections import deque

POLICY_DIR = '/sys/devices/system/cpu/cpufreq/policy4'   # big cluster (cpu4-7)

WARMUP = 20.0       # [s] lagging right after going onroad is not counted (processes are still starting)
WINDOW = 15.0       # [s] lagging seen this recently still counts (also when it was seen during the cooldown)
SLOT = 0.5          # [s] lagging has to be seen in ...
MIN_SLOTS = 1       # ... this many distinct slots inside WINDOW. Route 189: fires 31 s into the drive (75 s when this was 4)
COOLDOWN = 20.0     # [s] time to see whether a kick worked before trying the other direction. Longer than WINDOW, so the
                    # lagging still reported while a kick takes effect cannot trigger the next one
MAX_KICKS = 6       # per drive; lagging that survives this many kicks has another cause
HOLD = 0.2          # [s] time spent on the neighbouring frequency
OFFROAD_GAP = 5.0   # [s] no onroadEvents for this long = the drive ended

PROBE_AT = 8.0          # [s] into the drive: first measurement (set_power_save has brought the big cores up by then)
PROBE_RETRY = 5.0       # [s] until the next try when it could not be measured (big cores still offline)
PROBE_TRIES = 6         # unmeasurable this many times in a row = no more measuring in this drive
PROBE_RECHECK = 1.0     # [s] after a kick: measure again
PROBE_LITTLE = (0, 1, 2, 3)
PROBE_BIG = (5, 6, 7)   # not core 4: card / controlsd / selfdrived run there with realtime priority
PROBE_LOOPS = 6000      # iterations of _spin per sample: about 2 ms on a healthy big core, 5 ms on a little one
PROBE_REPEATS = 5       # samples per cluster, the median is used
SLOW_RATIO = 0.60       # big / little CPU time above this = collapsed. Healthy 0.38-0.41 (measured), collapsed about 0.9 (expected)


class ClockKickPolicy:
  """Decides when to kick. Pure, time is passed in."""

  def __init__(self):
    self.reset(0.0)

  def reset(self, t: float) -> None:
    self.t_start = t
    self.slots: deque[int] = deque()
    self.last_kick_t: float | None = None
    self.kicks = 0
    self.next_probe_t: float | None = t + PROBE_AT
    self.probe_fails = 0

  def _kick(self, t: float) -> str:
    self.kicks += 1
    self.last_kick_t = t
    self.slots.clear()
    self.next_probe_t = t + PROBE_RECHECK   # the measurement tells whether it worked
    self.probe_fails = 0
    return 'down' if self.kicks % 2 == 1 else 'up'

  def probe_due(self, t: float) -> bool:
    return self.next_probe_t is not None and t >= self.next_probe_t

  def on_probe(self, t: float, slow: bool | None) -> str | None:
    """Takes a measurement (None = could not be measured). Returns 'down' or 'up' when the cluster should be kicked now."""
    if slow is None:
      self.probe_fails += 1
      self.next_probe_t = t + PROBE_RETRY if self.probe_fails < PROBE_TRIES else None
      return None
    self.probe_fails = 0
    if not slow or self.kicks >= MAX_KICKS:
      self.next_probe_t = None   # healthy, or nothing left to try: lagging is the only trigger from here on
      return None
    # measured directly, so neither the warmup nor the cooldown of the lagging trigger applies
    return self._kick(t)

  def update(self, t: float, lagging: bool) -> str | None:
    """Returns 'down' or 'up' when the cluster should be kicked now, else None."""
    if lagging and t - self.t_start >= WARMUP:
      slot = int(t / SLOT)
      if not self.slots or self.slots[-1] != slot:
        self.slots.append(slot)
    oldest = int((t - WINDOW) / SLOT)
    while self.slots and self.slots[0] < oldest:
      self.slots.popleft()

    if len(self.slots) < MIN_SLOTS or self.kicks >= MAX_KICKS:
      return None
    if self.last_kick_t is not None and t - self.last_kick_t < COOLDOWN:
      return None
    return self._kick(t)


def neighbour_freq(cur: int, available: list[int], direction: str) -> int | None:
  freqs = sorted(set(available))
  if cur not in freqs:
    return None
  i = freqs.index(cur) + (-1 if direction == 'down' else 1)
  return freqs[i] if 0 <= i < len(freqs) else None


def kick(direction: str, write=None, sleep=time.sleep) -> tuple[int, int] | None:
  """Moves the big cluster's frequency cap one step and back. Returns (cap, neighbour) or None if there is no neighbour."""
  if write is None:
    from openpilot.common.utils import sudo_write as write

  with open(f'{POLICY_DIR}/scaling_max_freq') as f:
    cur = int(f.read())
  with open(f'{POLICY_DIR}/scaling_available_frequencies') as f:
    available = [int(x) for x in f.read().split()]
  via = neighbour_freq(cur, available, direction)
  if via is None:
    return None
  try:
    write(str(via), f'{POLICY_DIR}/scaling_max_freq')
    sleep(HOLD)
  finally:
    write(str(cur), f'{POLICY_DIR}/scaling_max_freq')   # the cap always goes back, whatever happened in between
  return cur, via


def _spin(n: int) -> int:
  x = 1
  for _ in range(n):
    x = (x * 1103515245 + 12345) & 0x7fffffff
  return x


def cpu_time_on(cpus, setaffinity, clock) -> float:
  """Median thread CPU time [s] of the same loop while the calling thread is pinned to `cpus`."""
  setaffinity(0, set(cpus))
  samples = []
  for _ in range(PROBE_REPEATS):
    t0 = clock()
    _spin(PROBE_LOOPS)
    samples.append(clock() - t0)
  return sorted(samples)[len(samples) // 2]


def probe(setaffinity=None, getaffinity=None, clock=time.thread_time) -> tuple[float, float, float] | None:
  """Returns (big / little, big [ms], little [ms]) for the same loop, or None when it cannot be measured."""
  setaffinity = setaffinity or os.sched_setaffinity
  getaffinity = getaffinity or os.sched_getaffinity
  old = getaffinity(0)
  try:
    little = cpu_time_on(PROBE_LITTLE, setaffinity, clock)
    big = cpu_time_on(PROBE_BIG, setaffinity, clock)
  except OSError:
    return None   # no core of the cluster is online
  finally:
    setaffinity(0, old)   # only this thread moved, and it always goes back
  if little <= 0 or big <= 0:
    return None
  return big / little, big * 1e3, little * 1e3


def _run(end_event) -> None:
  import openpilot.cereal.messaging as messaging
  from openpilot.common.swaglog import cloudlog

  # every message is needed, not just the latest: a lagging episode can be a single message
  sock = messaging.sub_sock('onroadEvents', timeout=1000)
  policy = ClockKickPolicy()
  last_msg_t: float | None = None

  def do_kick(direction: str, why: str, now: float) -> None:
    try:
      freqs = kick(direction)
      cloudlog.event("big_core_clock_kick", direction=direction, kick=policy.kicks, freqs=freqs, why=why,
                     drive_t=round(now - policy.t_start, 1))
    except Exception:
      cloudlog.exception("big_core_clock_kick failed")

  while not end_event.is_set():
    msgs = messaging.drain_sock(sock, wait_for_one=True)
    now = time.monotonic()
    if not msgs:
      if last_msg_t is not None and now - last_msg_t > OFFROAD_GAP:
        last_msg_t = None
      continue
    if last_msg_t is None:
      policy.reset(now)   # first onroadEvents of a drive
    last_msg_t = now

    if policy.probe_due(now):
      try:
        r = probe()
      except Exception:
        cloudlog.exception("big_core_clock_probe failed")
        r = None
      slow = None if r is None else r[0] > SLOW_RATIO
      cloudlog.event("big_core_clock_probe", slow=slow, ratio=None if r is None else round(r[0], 3),
                     big_ms=None if r is None else round(r[1], 2), little_ms=None if r is None else round(r[2], 2),
                     kicks=policy.kicks, drive_t=round(now - policy.t_start, 1))
      direction = policy.on_probe(now, slow)
      if direction is not None:
        do_kick(direction, 'probe', now)

    lagging = any(str(e.name) == 'selfdrivedLagging' for m in msgs for e in m.onroadEvents)
    direction = policy.update(now, lagging)
    if direction is not None:
      do_kick(direction, 'lagging', now)


def clock_kick_thread(end_event) -> None:
  from openpilot.common.swaglog import cloudlog

  try:
    _run(end_event)
  except Exception:
    cloudlog.exception("clock_kick_thread stopped")
  # hardwared exits when any of its threads dies. This one is optional, so it never does
  end_event.wait()
