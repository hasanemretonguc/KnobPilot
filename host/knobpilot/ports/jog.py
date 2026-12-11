"""Jog Dial: injects the input for the knob's `jog` messages (macOS, Quartz CGEvent).

Knob -> host: {"t":"jog","mode":"scroll_v","d":3,"x":4}. `d` = notches (+ clockwise), `x` = speed multiplier
the knob computed for scroll modes (1/2/4/7/12, default 1). Modes: scroll_v, scroll_h, zoom (Cmd+= / Cmd+-),
frames (Right / Left arrow), volume (the daemon's volume path). Needs Accessibility for the app that runs the
daemon (/Applications/KnobPilot.app); without it events are dropped with one clear log line.
"""
from __future__ import annotations

import ctypes
import logging
from typing import Optional

log = logging.getLogger("jog")

MAX_KEYS = 8        # key presses per message
MAX_WHEEL = 127     # CGEvent line units per wheel axis
VOLUME_STEP = 2     # percent per notch, as the Home page
VK_EQUAL, VK_MINUS, VK_LEFT, VK_RIGHT = 0x18, 0x1B, 0x7B, 0x7C   # ANSI virtual key codes

_AX = None
_warned = False


def trusted() -> Optional[bool]:
    """Accessibility permission of this process (None when it cannot be asked, e.g. not macOS)."""
    global _AX
    try:
        if _AX is None:
            _AX = ctypes.CDLL("/System/Library/Frameworks/ApplicationServices.framework/ApplicationServices")
            _AX.AXIsProcessTrusted.restype = ctypes.c_bool
        return bool(_AX.AXIsProcessTrusted())
    except (OSError, AttributeError):
        return None


def plan(m: dict) -> list[tuple]:
    """Maps one `jog` message to actions: ("wheel", v, h) · ("key", vk, cmd, count) · ("volume", delta)."""
    try:
        d = int(m.get("d", 0))
        x = int(m.get("x", 1))
    except (TypeError, ValueError):
        return []
    if not d:
        return []
    mode = m.get("mode")
    x = max(1, min(12, x))
    n = min(abs(d), MAX_KEYS)
    up = d > 0
    clamp = lambda v: max(-MAX_WHEEL, min(MAX_WHEEL, v))
    if mode == "scroll_v":   # clockwise = further down the page (wheel + = up)
        return [("wheel", clamp(-d * x), 0)]
    if mode == "scroll_h":   # clockwise = right (wheel2 + = left)
        return [("wheel", 0, clamp(-d * x))]
    if mode == "zoom":
        return [("key", VK_EQUAL if up else VK_MINUS, True, n)]
    if mode == "frames":
        return [("key", VK_RIGHT if up else VK_LEFT, False, n)]
    if mode == "volume":
        return [("volume", d * VOLUME_STEP)]
    return []


class Injector:
    """Posts the planned actions as Quartz events."""

    def __init__(self) -> None:
        import Quartz
        self.q = Quartz

    def wheel(self, v: int, h: int) -> None:
        q = self.q
        e = q.CGEventCreateScrollWheelEvent(None, q.kCGScrollEventUnitLine, 2, v, h)
        if e is not None:
            q.CGEventPost(q.kCGHIDEventTap, e)

    def key(self, vk: int, cmd: bool, count: int) -> None:
        q = self.q
        src = q.CGEventSourceCreate(q.kCGEventSourceStateHIDSystemState)
        for _ in range(count):
            for down in (True, False):
                e = q.CGEventCreateKeyboardEvent(src, vk, down)
                if e is None:
                    continue
                q.CGEventSetFlags(e, q.kCGEventFlagMaskCommand if cmd else 0)
                q.CGEventPost(q.kCGHIDEventTap, e)


_inj: Optional[Injector] = None


def handle(m: dict, daemon, injector=None, is_trusted=None) -> None:
    """Entry for a `jog` message from the knob. `daemon` provides jog_volume(delta)."""
    global _inj, _warned
    actions = plan(m)
    if not actions:
        return
    if all(a[0] == "volume" for a in actions):   # volume does not need Accessibility
        for a in actions:
            daemon.jog_volume(a[1])
        return
    if (is_trusted or trusted)() is False:
        if not _warned:
            _warned = True
            log.error("jog ignored: Accessibility permission missing. System Settings > Privacy & Security > "
                      "Accessibility: add /Applications/KnobPilot.app (restart the daemon after granting)")
        return
    _warned = False
    if injector is None:
        try:
            _inj = _inj or Injector()
        except ImportError:
            log.error("jog needs pyobjc-framework-Quartz (macOS only)")
            return
        injector = _inj
    for a in actions:
        if a[0] == "wheel":
            injector.wheel(a[1], a[2])
        elif a[0] == "key":
            injector.key(a[1], a[2], a[3])
        elif a[0] == "volume":
            daemon.jog_volume(a[1])


def status() -> dict:
    return {"accessibility": trusted()}
