"""Linux desktop backend (Omarchy: Arch + Hyprland + PipeWire + mako).

Same API as macos.py. Tools: wpctl (volume), playerctl (MPRIS now playing / media keys),
wtype (key combos), hyprctl (focus). Parsers are pure functions so they can be tested off-Linux.
"""
from __future__ import annotations

import glob
import logging
import os
import re
import shlex
import shutil
import subprocess
from typing import Optional

log = logging.getLogger("linux")

SINK, SOURCE = "@DEFAULT_AUDIO_SINK@", "@DEFAULT_AUDIO_SOURCE@"


# ---------- environment (systemd user services may start without the Hyprland vars) ----------
def session_env() -> dict:
    env = dict(os.environ)
    rt = env.get("XDG_RUNTIME_DIR") or f"/run/user/{os.getuid()}"
    env.setdefault("XDG_RUNTIME_DIR", rt)
    if not env.get("HYPRLAND_INSTANCE_SIGNATURE"):
        socks = sorted(glob.glob(f"{rt}/hypr/*/.socket.sock"), key=os.path.getmtime, reverse=True)
        if socks:
            env["HYPRLAND_INSTANCE_SIGNATURE"] = os.path.basename(os.path.dirname(socks[0]))
    if not env.get("WAYLAND_DISPLAY"):
        ways = sorted(glob.glob(f"{rt}/wayland-[0-9]"))
        if ways:
            env["WAYLAND_DISPLAY"] = os.path.basename(ways[0])
    env.setdefault("DBUS_SESSION_BUS_ADDRESS", f"unix:path={rt}/bus")
    return env


def _run(args: list[str], timeout: float = 3.0) -> str:
    try:
        r = subprocess.run(args, capture_output=True, text=True, timeout=timeout, env=session_env())
        return r.stdout.strip()
    except FileNotFoundError:
        log.warning("%s not installed", args[0])
    except subprocess.TimeoutExpired:
        log.debug("%s timed out", args[0])
    return ""


def _spawn(args: list[str] | str, shell: bool = False) -> None:
    try:
        subprocess.Popen(args, shell=shell, env=session_env(), start_new_session=True,
                         stdin=subprocess.DEVNULL, stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL)
    except OSError as e:
        log.warning("spawn %s failed: %s", args, e)


# ---------- volume ----------
def parse_wpctl_volume(out: str) -> tuple[int, bool]:
    """'Volume: 0.45 [MUTED]' -> (45, True)."""
    parts = out.split()
    try:
        vol = round(float(parts[1]) * 100)
    except (IndexError, ValueError):
        vol = 0
    return max(0, min(vol, 100)), "[MUTED]" in out


def get_volume() -> tuple[int, bool]:
    return parse_wpctl_volume(_run(["wpctl", "get-volume", SINK]))


def _osd(percent: int, muted: bool) -> None:
    """The Omarchy on-screen volume bar, as the keyboard volume keys show it."""
    icon = "volume-muted" if muted or percent == 0 else "volume-high"
    _spawn(["omarchy-osd", "-i", icon, "-p", str(percent)])


def set_volume(v: int) -> None:
    v = max(0, min(int(v), 100))
    _run(["wpctl", "set-volume", "-l", "1.0", SINK, f"{v / 100:.2f}"])
    if v > 0:
        _run(["wpctl", "set-mute", SINK, "0"])
    _osd(v, False)


def toggle_mute() -> None:
    _run(["wpctl", "set-mute", SINK, "toggle"])
    _osd(*get_volume())


def toggle_mic() -> bool:
    _run(["wpctl", "set-mute", SOURCE, "toggle"])
    return parse_wpctl_volume(_run(["wpctl", "get-volume", SOURCE]))[1]


# ---------- now playing (MPRIS via playerctl) ----------
_FMT = "{{playerName}}\t{{status}}\t{{title}}\t{{artist}}\t{{album}}\t{{mpris:artUrl}}"
# Music apps win over browsers (a muted video tab must not steal the Home page).
PREFERRED = ("spotify", "spotube", "tidal", "cider", "elisa", "rhythmbox", "strawberry", "mpd", "mpv", "vlc")
BROWSERS = ("firefox", "chromium", "chrome", "brave", "zen", "vivaldi", "edge", "librewolf")


def parse_players(out: str) -> list[dict]:
    players = []
    for line in out.splitlines():
        f = line.split("\t")
        if len(f) < 6 or not f[0]:
            continue
        players.append({"player": f[0], "status": f[1], "title": f[2], "artist": f[3], "album": f[4], "art_url": f[5]})
    return players


def _rank(p: dict) -> tuple:
    name = p["player"].lower()
    pref = next((i for i, n in enumerate(PREFERRED) if name.startswith(n)), len(PREFERRED))
    browser = any(name.startswith(b) for b in BROWSERS)
    return (p["status"] != "Playing", browser, pref)


def pick_player(players: list[dict]) -> Optional[dict]:
    players = [p for p in players if p["title"]]
    return min(players, key=_rank) if players else None


_last_player = ""


def now_playing() -> dict:
    global _last_player
    p = pick_player(parse_players(_run(["playerctl", "-a", "metadata", "--format", _FMT])))
    if not p:
        return {"playing": False, "title": "", "artist": "", "album": "", "source": ""}
    _last_player = p["player"]
    return {"playing": p["status"] == "Playing", "title": p["title"], "artist": p["artist"], "album": p["album"],
            "source": f"mpris:{p['player']}", "art_url": p["art_url"]}


_PLAYERCTL = {"playpause": "play-pause", "next": "next", "prev": "previous"}


def media_key(name: str) -> None:
    if name in _PLAYERCTL:
        args = ["playerctl"] + (["-p", _last_player] if _last_player else []) + [_PLAYERCTL[name]]
        _run(args)
    elif name == "mute":
        toggle_mute()


# ---------- queue ("playlist" view on the knob) ----------
QUEUE_PREV = 5    # tracks shown before the playing one
QUEUE_ROWS = 20   # current track + upcoming; keeps the wire line well under the knob's 4 KB RX limit
_TRACK_LINKS = {
    "spotify": "https://open.spotify.com/track/{}",
    "youtube": "https://music.youtube.com/watch?v={}",
}


def parse_sonora_queue(out: str, provider: str = "") -> list[dict]:
    """`sonora --json queue` -> [{"u","t","a","id"}]: last played, the playing track (`c`=1), then what follows.
    `u` is the short row key the knob sends back; `id` (host only) builds the play link."""
    import json

    try:
        d = json.loads(out)
    except ValueError:
        return []
    prev = list(d.get("previous") or [])[-QUEUE_PREV:]
    cur = [d["current"]] if isinstance(d.get("current"), dict) else []
    rows = prev + cur + list(d.get("upcoming") or [])
    items = []
    for r in rows[:QUEUE_ROWS]:
        tr = r.get("track") or {}
        if not tr.get("title"):
            continue
        it = {"u": str(r.get("uid", ""))[-8:], "t": tr["title"][:40],
              "a": ", ".join(tr.get("artists") or [])[:30], "id": str(tr.get("id", ""))}
        if cur and r is cur[0]:
            it["c"] = 1
        items.append(it)
    return items


def queue() -> Optional[list[dict]]:
    """Queue of the Sonora player; None when Sonora is not installed or not the active player."""
    if not shutil.which("sonora") or not _last_player.startswith("sonora"):
        return None
    out = _run(["sonora", "--json", "queue"], timeout=4.0)
    return parse_sonora_queue(out) if out else None


def play_queue_item(track_id: str) -> None:
    import json

    provider = ""
    try:
        provider = json.loads(_run(["sonora", "--json", "current"])).get("provider", "")
    except ValueError:
        pass
    link = _TRACK_LINKS.get(provider)
    if link and track_id:
        _run(["sonora", "play", link.format(track_id)], timeout=6.0)
    else:
        log.warning("no track link for provider %r", provider)


# ---------- keyboard / pointer ----------
_MODS = {"cmd": "logo", "super": "logo", "win": "logo", "meta": "logo", "ctrl": "ctrl", "control": "ctrl",
         "alt": "alt", "opt": "alt", "option": "alt", "shift": "shift"}
_KEYS = {"up": "Up", "down": "Down", "left": "Left", "right": "Right", "space": "space", "enter": "Return",
         "return": "Return", "esc": "Escape", "escape": "Escape", "tab": "Tab", "print": "Print",
         "delete": "Delete", "backspace": "BackSpace"}


def wtype_args(combo: str) -> list[str]:
    """'super+shift+s' -> wtype -M logo -M shift -k s -m shift -m logo"""
    parts = [p.strip().lower() for p in combo.split("+") if p.strip()]
    mods = [_MODS[p] for p in parts if p in _MODS]
    keys = [p for p in parts if p not in _MODS]
    args = ["wtype"]
    for m in mods:
        args += ["-M", m]
    for k in keys:
        args += ["-k", _KEYS.get(k, k.upper() if k.startswith("f") and k[1:].isdigit() else k)]
    for m in reversed(mods):
        args += ["-m", m]
    return args


def key_combo(combo: str) -> None:
    _run(wtype_args(combo))


def scroll(lines: int) -> None:
    # Wayland has no portable synthetic scroll; ydotool works when its daemon runs.
    if shutil.which("ydotool"):
        _run(["ydotool", "mousemove", "-w", "--", "0", str(-lines)])


def run_shell(cmd: str) -> None:
    _spawn(cmd, shell=True)


def open_app(name: str) -> None:
    # Omarchy: focus the app if it already has a window, else launch it.
    if shutil.which("omarchy-launch-or-focus"):
        _spawn(["omarchy-launch-or-focus", name, name])
    elif shutil.which("gtk-launch"):
        _spawn(["gtk-launch", name])
    else:
        _spawn(shlex.split(name))


# ---------- Hyprland ----------
def hypr_clients() -> list[dict]:
    import json

    try:
        return json.loads(_run(["hyprctl", "clients", "-j"]) or "[]")
    except ValueError:
        return []


def focus_pid(pid: int) -> bool:
    return _run(["hyprctl", "dispatch", "focuswindow", f"pid:{pid}"]) == "ok"


# ---------- peripheral batteries (Bluetooth + wireless receivers) ----------
def parse_upower(out: str) -> Optional[dict]:
    """One `upower -i` block -> {"n": name, "p": percent}; None for the laptop's own battery / mains / empty."""
    f: dict[str, str] = {}
    for line in out.splitlines():
        if ":" in line:
            k, _, v = line.partition(":")
            f.setdefault(k.strip(), v.strip())
    pct = f.get("percentage", "").rstrip("%")
    if not pct.isdigit() or f.get("power supply") == "yes":
        return None
    name = f.get("model") or f.get("native-path") or ""
    if not name:
        return None
    # HID++ receivers report "fully-charged" / "pending-charge" while the cable is in: plugged in counts as charging.
    return {"n": name, "p": min(int(pct), 100), "chg": f.get("state") in ("charging", "pending-charge", "fully-charged"),
            "k": f.get("native-path", "") + " " + f.get("icon-name", "")}


def parse_bluetoothctl_info(out: str) -> Optional[dict]:
    """`bluetoothctl info <mac>` -> {"n","p"} for a connected device that reports a battery."""
    name, pct, connected, icon = "", None, False, ""
    for line in out.splitlines():
        line = line.strip()
        if line.startswith("Alias:") or (line.startswith("Name:") and not name):
            name = line.split(":", 1)[1].strip()
        elif line.startswith("Connected:"):
            connected = line.endswith("yes")
        elif line.startswith("Icon:"):
            icon = line.split(":", 1)[1].strip()
        elif line.startswith("Battery Percentage:"):
            m = re.search(r"\((\d+)\)", line)
            if m:
                pct = int(m.group(1))
    if not (connected and name and pct is not None):
        return None
    return {"n": name, "p": min(pct, 100), "chg": False, "k": icon}


_headset_last: dict[str, int] = {}   # last level seen per headset: some report -1 while charging


def parse_headsetcontrol(out: str) -> list[dict]:
    """`headsetcontrol -b -o json` -> wireless headsets (Corsair, SteelSeries, Logitech G...) with a battery."""
    import json
    try:
        data = json.loads(out)
    except ValueError:
        return []
    res = []
    for d in data.get("devices", []):
        b = d.get("battery") or {}
        name = d.get("device") or d.get("product") or "Headset"
        level = b.get("level") if isinstance(b.get("level"), int) else -1
        if b.get("status") == "BATTERY_AVAILABLE" and level >= 0:
            _headset_last[name] = min(level, 100)
            res.append({"n": name, "p": min(level, 100), "chg": False, "k": "headset"})
        elif b.get("status") == "BATTERY_CHARGING":
            if level >= 0:
                _headset_last[name] = min(level, 100)
            res.append({"n": name, "p": _headset_last.get(name, 0), "chg": True, "k": "headset"})
    return res


def battery_devices() -> list[dict]:
    """Battery level of every connected peripheral (headphones, mouse, keyboard...), lowest-name first."""
    devs: dict[str, dict] = {}
    for path in _run(["upower", "-e"]).splitlines():
        if "DisplayDevice" in path or "line_power" in path:
            continue
        d = parse_upower(_run(["upower", "-i", path]))
        if d:
            d["k"] += " " + path.rsplit("/", 1)[-1]
            devs[d["n"]] = d
    for line in _run(["bluetoothctl", "devices", "Connected"]).splitlines():
        parts = line.split()
        if len(parts) >= 2 and parts[0] == "Device":
            d = parse_bluetoothctl_info(_run(["bluetoothctl", "info", parts[1]]))
            if d:
                devs.setdefault(d["n"], d)
    if shutil.which("headsetcontrol"):
        for d in parse_headsetcontrol(_run(["headsetcontrol", "-b", "-o", "json"], timeout=5.0)):
            devs.setdefault(d["n"], d)
    return sorted(devs.values(), key=lambda d: d["n"].lower())
