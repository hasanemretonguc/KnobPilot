"""macOS actions: volume, media keys, key combos, scroll, now playing.

Media keys, key combos and scrolling post synthetic events; macOS asks once for
Accessibility permission for the app that runs the daemon (Terminal, iTerm, ...).
"""
from __future__ import annotations

import logging
import subprocess
from typing import Optional

log = logging.getLogger("macos")

try:
    import Quartz
    from AppKit import NSEvent

    HAVE_QUARTZ = True
except ImportError:  # pragma: no cover
    HAVE_QUARTZ = False
    log.warning("pyobjc not available: media keys, shortcuts and scrolling disabled")


def osascript(script: str, timeout: float = 3.0) -> str:
    try:
        r = subprocess.run(["osascript", "-e", script], capture_output=True, text=True, timeout=timeout)
        return r.stdout.strip()
    except subprocess.TimeoutExpired:
        return ""


# ---------- volume ----------
def get_volume() -> tuple[int, bool]:
    out = osascript("set s to get volume settings\nreturn (output volume of s as text) & \",\" & (output muted of s as text)")
    try:
        v, m = out.split(",")
        return int(v), m.strip() == "true"
    except ValueError:
        return 0, False


def set_volume(v: int) -> None:
    v = max(0, min(100, int(v)))
    osascript(f"set volume output volume {v} without output muted")


def toggle_mute() -> None:
    osascript("set volume output muted (not (output muted of (get volume settings)))")


_saved_input_volume: Optional[int] = None


def toggle_mic() -> bool:
    """Mutes/unmutes the default input by zeroing its volume. Returns True if now muted."""
    global _saved_input_volume
    cur = osascript("input volume of (get volume settings)")
    try:
        cur_v = int(cur)
    except ValueError:
        return False
    if cur_v > 0:
        _saved_input_volume = cur_v
        osascript("set volume input volume 0")
        return True
    osascript(f"set volume input volume {_saved_input_volume or 75}")
    return False


# ---------- media keys ----------
NX_KEYTYPE = {"playpause": 16, "next": 17, "prev": 18, "vol_up": 0, "vol_down": 1, "mute": 7}


_MC_COMMANDS = {"playpause": "toggle-play-pause", "next": "next-track", "prev": "previous-track"}


def media_key(name: str) -> None:
    # Prefer media-control: talks to the system Now Playing app directly, no Accessibility permission.
    mc = globals().get("_MEDIA_CONTROL")
    if mc and name in _MC_COMMANDS:
        # Commands go to the app macOS considers active (--bundle-id only applies to reads).
        subprocess.run([mc, _MC_COMMANDS[name]], capture_output=True, timeout=3)
        return
    if not HAVE_QUARTZ:
        return
    key = NX_KEYTYPE[name]
    for down in (True, False):
        flags = 0xA00 if down else 0xB00
        data1 = (key << 16) | ((0xA if down else 0xB) << 8)
        ev = NSEvent.otherEventWithType_location_modifierFlags_timestamp_windowNumber_context_subtype_data1_data2_(
            14, (0, 0), flags, 0, 0, None, 8, data1, -1
        )
        Quartz.CGEventPost(Quartz.kCGHIDEventTap, ev.CGEvent())


# ---------- key combos ----------
KEYCODES = {
    **{c: k for c, k in zip("asdfhgzxcv", [0, 1, 2, 3, 4, 5, 6, 7, 8, 9])},
    "b": 11, "q": 12, "w": 13, "e": 14, "r": 15, "y": 16, "t": 17, "1": 18, "2": 19, "3": 20, "4": 21,
    "6": 22, "5": 23, "=": 24, "9": 25, "7": 26, "-": 27, "8": 28, "0": 29, "]": 30, "o": 31, "u": 32,
    "[": 33, "i": 34, "p": 35, "return": 36, "l": 37, "j": 38, "'": 39, "k": 40, ";": 41, "\\": 42,
    ",": 43, "/": 44, "n": 45, "m": 46, ".": 47, "tab": 48, "space": 49, "`": 50, "delete": 51,
    "escape": 53, "esc": 53, "f1": 122, "f2": 120, "f3": 99, "f4": 118, "f5": 96, "f6": 97, "f7": 98,
    "f8": 100, "f9": 101, "f10": 109, "f11": 103, "f12": 111, "left": 123, "right": 124, "down": 125,
    "up": 126, "home": 115, "end": 119, "pageup": 116, "pagedown": 121,
}
MODIFIERS = {}
if HAVE_QUARTZ:
    MODIFIERS = {
        "cmd": Quartz.kCGEventFlagMaskCommand,
        "shift": Quartz.kCGEventFlagMaskShift,
        "alt": Quartz.kCGEventFlagMaskAlternate,
        "opt": Quartz.kCGEventFlagMaskAlternate,
        "ctrl": Quartz.kCGEventFlagMaskControl,
        "fn": Quartz.kCGEventFlagMaskSecondaryFn,
    }


def key_combo(combo: str) -> None:
    """combo like 'cmd+shift+4' or 'ctrl+up'."""
    if not HAVE_QUARTZ:
        return
    parts = [p.strip().lower() for p in combo.split("+") if p.strip()]
    flags = 0
    key = None
    for p in parts:
        if p in MODIFIERS:
            flags |= MODIFIERS[p]
        elif p in KEYCODES:
            key = KEYCODES[p]
        else:
            log.warning("unknown key %r in %r", p, combo)
            return
    if key is None:
        return
    for down in (True, False):
        ev = Quartz.CGEventCreateKeyboardEvent(None, key, down)
        Quartz.CGEventSetFlags(ev, flags)
        Quartz.CGEventPost(Quartz.kCGHIDEventTap, ev)


def scroll(lines: int) -> None:
    if not HAVE_QUARTZ or not lines:
        return
    ev = Quartz.CGEventCreateScrollWheelEvent(None, Quartz.kCGScrollEventUnitLine, 1, int(lines))
    Quartz.CGEventPost(Quartz.kCGHIDEventTap, ev)


# ---------- now playing (Spotify / Music, without launching them) ----------
_PLAYER_BLOCK = """
if application "{app}" is running then
    tell application "{app}"
        if player state is not stopped then
            set st to "0"
            if player state is playing then set st to "1"
            return st & tab & (name of current track) & tab & (artist of current track) & tab & "{app}" & tab & (album of current track)
        end if
    end tell
end if
"""


def _installed(app: str) -> bool:
    # Only reference installed players: compiling `tell application "X"` for a missing app
    # pops a "Where is X?" dialog.
    from pathlib import Path

    return any(Path(d, f"{app}.app").exists() for d in ("/Applications", "/System/Applications", str(Path.home() / "Applications")))


_now_playing_script: Optional[str] = None


_MEDIA_CONTROL = next((p for p in ("/opt/homebrew/bin/media-control", "/usr/local/bin/media-control")
                       if __import__("os").path.exists(p)), None)


# Players queried directly when the system Now Playing slot holds something paused
# (e.g. a paused YouTube tab hides music playing in Sonora).
PREFERRED_PLAYERS = ["dev.nolight.sonora", "com.spotify.client", "com.apple.Music"]


def _mc_get(bundle: Optional[str] = None) -> Optional[dict]:
    import json as _json

    cmd = [_MEDIA_CONTROL, "get"] + ([f"--bundle-id={bundle}"] if bundle else [])
    try:
        r = subprocess.run(cmd, capture_output=True, text=True, timeout=3)
        d = _json.loads(r.stdout or "null")
    except (subprocess.TimeoutExpired, OSError, ValueError):
        return None
    if isinstance(d, list):
        d = next((x for x in d if isinstance(x, dict)), None)
    return d if isinstance(d, dict) else None


def _system_now_playing() -> Optional[dict]:
    """Now Playing for any app (browsers included) via the user-installed `media-control` CLI."""
    # A music app that is playing wins over the system slot (often a browser tab).
    d = None
    for bundle in PREFERRED_PLAYERS:
        alt = _mc_get(bundle)
        if alt and alt.get("playing") and alt.get("title"):
            d = alt
            break
    if d is None:
        d = _mc_get()
    if not d or not d.get("title"):
        return {"title": "", "artist": "", "playing": False, "source": "", "album": ""}
    return {
        "playing": bool(d.get("playing")),
        "title": d.get("title", ""),
        "artist": d.get("artist", ""),
        "album": d.get("album", ""),
        "source": "system:" + str(d.get("bundleIdentifier", "")),
        "bundle": str(d.get("bundleIdentifier", "")),
        "art_b64": d.get("artworkData") or "",
    }


_last_bundle = ""


def now_playing() -> dict:
    global _last_bundle
    if _MEDIA_CONTROL:
        np = _system_now_playing()
        if np is not None:
            _last_bundle = np.pop("bundle", "")
            return np
    return _applescript_now_playing()


def _applescript_now_playing() -> dict:
    global _now_playing_script
    if _now_playing_script is None:
        blocks = [_PLAYER_BLOCK.format(app=a) for a in ("Spotify", "Music") if _installed(a)]
        _now_playing_script = "".join(blocks) + 'return ""'
    out = osascript(_now_playing_script, timeout=2.0)
    if not out:
        return {"title": "", "artist": "", "playing": False}
    parts = out.split("\t")
    while len(parts) < 5:
        parts.append("")
    return {"playing": parts[0] == "1", "title": parts[1], "artist": parts[2], "source": parts[3], "album": parts[4]}


def run_shell(cmd: str) -> None:
    subprocess.Popen(cmd, shell=True, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def open_app(name: str) -> None:
    subprocess.Popen(["open", "-a", name], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)


def queue():
    return None   # no playlist source on macOS yet


def play_queue_item(track_id: str) -> None:
    pass


# ---------- peripheral batteries ----------
def parse_bt_profile(data: dict) -> list[dict]:
    """`system_profiler SPBluetoothDataType -json` -> connected devices with a battery level."""
    out = []
    for block in data.get("SPBluetoothDataType", []):
        for entry in block.get("device_connected", []):
            for name, info in entry.items():
                levels = [int(str(v).rstrip("%")) for k, v in info.items()
                          if k.startswith("device_batteryLevel") and str(v).rstrip("%").isdigit()]
                if levels:
                    out.append({"n": name, "p": min(min(levels), 100), "chg": False})
    return sorted(out, key=lambda d: d["n"].lower())


def battery_devices() -> list[dict]:
    import json
    try:
        r = subprocess.run(["system_profiler", "SPBluetoothDataType", "-json"], capture_output=True, text=True, timeout=10)
        return parse_bt_profile(json.loads(r.stdout))
    except (OSError, subprocess.TimeoutExpired, ValueError):
        return []
