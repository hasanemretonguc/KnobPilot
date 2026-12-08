"""Knob colour palette: Omarchy's current theme on Linux, KnobPilot's own palette elsewhere.

config.json "theme":
  "auto"     Omarchy theme if one is active; on macOS the system appearance (Dark: KnobPilot,
             Light: Catppuccin Latte); else the default palette (default)
  "default"  KnobPilot palette
  "<id>"     one of the stock themes in builtin_themes.py (e.g. "gruvbox")
  "<path>"   an Omarchy theme directory, colors.toml or alacritty.toml (handy for previews)

This is what the knob's "Auto" entry follows. The knob can also pin a theme of its own ("Manual",
picked on its Theme page); it then keeps the palette it has and only notes the name we send.
The knob recolours itself in place (no restart), so the daemon re-sends only when the hash changes.

Palettes go through `semantic()`: colours that carry a meaning on the knob (good FPS, volume, mail,
"a game is running", bad) fall back to KnobPilot's fixed tone when the theme's own colour is not of
that hue (Matte Black's "green" is yellow), and are darkened on light themes so they stay readable.
"""
from __future__ import annotations

import hashlib
import json
import logging
import colorsys
import os
import subprocess
import sys
from pathlib import Path
from typing import Optional

try:
    import tomllib
except ModuleNotFoundError:   # Python < 3.11
    tomllib = None

log = logging.getLogger("theme")

# Newer Omarchy keeps the active theme under ~/.local/state, older releases under ~/.config.
CURRENT_DIRS = (
    Path.home() / ".local/state/omarchy/current/theme",
    Path.home() / ".config/omarchy/current/theme",
)
NAME_FILES = (
    Path.home() / ".local/state/omarchy/current/theme.name",
    Path.home() / ".config/omarchy/current/theme.name",
)


def _hex(v) -> Optional[str]:
    if not isinstance(v, str):
        return None
    v = v.strip().lstrip("#").removeprefix("0x")
    if len(v) == 8:          # rrggbbaa
        v = v[:6]
    if len(v) == 3:
        v = "".join(c * 2 for c in v)
    try:
        int(v, 16)
    except ValueError:
        return None
    return v.lower() if len(v) == 6 else None


def _rgb(h: str) -> tuple[int, int, int]:
    return int(h[0:2], 16), int(h[2:4], 16), int(h[4:6], 16)


def mix(a: str, b: str, t: float) -> str:
    """t=0 -> a, t=1 -> b."""
    ra, rb = _rgb(a), _rgb(b)
    return "".join(f"{round(x + (y - x) * t):02x}" for x, y in zip(ra, rb))


def luminance(h: str) -> float:
    r, g, b = (c / 255 for c in _rgb(h))
    return 0.2126 * r + 0.7152 * g + 0.0722 * b


def contrast(a: str, b: str) -> float:
    """WCAG contrast ratio of two colours."""
    def lin(c: float) -> float:
        return c / 12.92 if c <= 0.03928 else ((c + 0.055) / 1.055) ** 2.4

    def rel(h: str) -> float:
        r, g, b = (lin(c / 255) for c in _rgb(h))
        return 0.2126 * r + 0.7152 * g + 0.0722 * b

    la, lb = sorted((rel(a), rel(b)), reverse=True)
    return (la + 0.05) / (lb + 0.05)


def _hue_sat(h: str) -> tuple[float, float]:
    hh, ll, ss = colorsys.rgb_to_hls(*(c / 255 for c in _rgb(h)))
    return hh * 360, ss


# Meaning colours: (palette key, source key, hue window in degrees, KnobPilot tone).
SEMANTIC = (
    ("green", "green", (60, 170), "3fcf7f"),     # good FPS, charged, done
    ("amber", "amber", (25, 65), "f2b35a"),      # volume, warnings
    ("red", "red", (335, 22), "f0545c"),         # bad FPS, errors
    ("mail", "blue", (185, 250), "6aa8ff"),      # messages
    ("game", "magenta", (250, 335), "b48cff"),   # a game is running
)


def _in_hue(h: str, win: tuple[int, int]) -> bool:
    hue, sat = _hue_sat(h)
    lo, hi = win
    inside = lo <= hue <= hi if lo < hi else (hue >= lo or hue <= hi)
    return inside and sat >= 0.25


def _readable(h: str, bg: str, need: float, toward: str) -> str:
    """Mixes `h` toward `toward` until it reaches `need`:1 contrast on `bg`."""
    for i in range(21):
        c = mix(h, toward, i / 20)
        if contrast(c, bg) >= need:
            return c
    return toward


def semantic(pal: dict) -> dict:
    """Adds game/mail/bar, fixes meaning colours and contrast. Idempotent."""
    pal = dict(pal)
    bg, fg = pal["bg"], pal["text"]
    light = luminance(bg) > 0.5
    for key, src, win, tone in SEMANTIC:
        c = pal.get(key) or pal.get(src)
        if not c or not _in_hue(c, win):
            c = tone
        # Graphics (rings, bars, big numbers) need 3:1; light themes get darker tones.
        pal[key] = _readable(c, bg, 3.0, "000000" if light else "ffffff")
    pal.pop("magenta", None)
    pal["dim"] = _readable(pal["dim"], bg, 4.5, fg)
    pal["bar"] = pal.get("bar") or mix(bg, fg, 0.55)
    return pal


def builtin(theme_id: str) -> Optional[tuple[str, dict]]:
    from .builtin_themes import BUILTIN

    got = BUILTIN.get(theme_id)
    return (theme_id, semantic(got[1])) if got else None


def _load_toml(path: Path) -> dict:
    if tomllib is None:
        raise RuntimeError("needs Python 3.11+ (tomllib)")
    with open(path, "rb") as f:
        return tomllib.load(f)


def _vivid(h: Optional[str]) -> Optional[str]:
    """The game colour has to stand out: a greyed-out theme "magenta" falls back to the knob's purple."""
    return h if h and max(_rgb(h)) - min(_rgb(h)) >= 60 else None


def from_colors_toml(d: dict) -> dict:
    """Omarchy colors.toml (semantic keys) -> knob palette."""
    g = lambda *keys: next((h for k in keys if (h := _hex(d.get(k)))), None)
    bg = g("background") or "0b0b0e"
    fg = g("bright_foreground", "foreground") or "f2f1ee"
    light = str(d.get("mode", "")).lower() == "light" or luminance(bg) > 0.5
    return _derive(bg, fg, light, {
        "surf": g("lighter_background", "lighter_bg") if not light else g("dark_background", "dark_bg"),
        # no "track": `selection` is a vivid accent in many themes (equal to `accent` here), which
        # made every ring look full. The empty part of a ring is a neutral bg/fg mix.
        "accent": g("accent", "blue"),
        "claude": g("orange", "bright_yellow", "red"),
        "amber": g("yellow"),
        "blue": g("blue"),
        "teal": g("cyan"),
        "green": g("green"),
        "red": g("red"),
        "game": _vivid(g("magenta", "purple", "bright_magenta")),
    })


def from_alacritty(d: dict) -> dict:
    """alacritty.toml shipped by older Omarchy themes."""
    c = d.get("colors", {})
    prim, norm, bright = c.get("primary", {}), c.get("normal", {}), c.get("bright", {})
    bg = _hex(prim.get("background")) or "0b0b0e"
    fg = _hex(prim.get("foreground")) or "f2f1ee"
    light = luminance(bg) > 0.5
    pick = lambda k: _hex(norm.get(k)) or _hex(bright.get(k))
    return _derive(bg, fg, light, {
        "accent": pick("blue"), "claude": _hex(bright.get("red")) or pick("yellow"), "amber": pick("yellow"),
        "blue": pick("blue"), "teal": pick("cyan"), "green": pick("green"), "red": pick("red"), "game": _vivid(pick("magenta")),
    })


def _derive(bg: str, fg: str, light: bool, given: dict) -> dict:
    pal = {
        "bg": bg,
        "text": fg,
        "surf": mix(bg, fg, 0.08),
        "surf2": mix(bg, fg, 0.16),
        "track": mix(bg, fg, 0.12),
        "dim": mix(fg, bg, 0.42),
    }
    pal.update({k: v for k, v in given.items() if v})
    if given.get("surf"):
        pal["surf2"] = mix(pal["surf"], fg, 0.10)
    return semantic(pal)


def _theme_name(path: Path) -> str:
    for f in NAME_FILES:
        try:
            return f.read_text().strip()
        except OSError:
            continue
    return path.resolve().name if path.is_dir() else path.resolve().parent.name


def load_path(path: Path) -> Optional[tuple[str, dict]]:
    """A theme dir, colors.toml or alacritty.toml -> (name, palette)."""
    path = path.expanduser()
    files = [path / "colors.toml", path / "alacritty.toml"] if path.is_dir() else [path]
    for f in files:
        if not f.is_file():
            continue
        try:
            d = _load_toml(f)
        except Exception as e:
            log.warning("theme %s unreadable: %s", f, e)
            continue
        pal = from_alacritty(d) if f.name == "alacritty.toml" or "colors" in d and "background" not in d else from_colors_toml(d)
        return _theme_name(path), pal
    return None


def macos_dark() -> Optional[bool]:
    """macOS appearance: True dark, False light, None when not on macOS."""
    if sys.platform != "darwin":
        return None
    try:
        r = subprocess.run(["defaults", "read", "-g", "AppleInterfaceStyle"], capture_output=True, text=True,
                           timeout=2)
    except (OSError, subprocess.TimeoutExpired):
        return True
    return "dark" in r.stdout.lower()


def current(setting: str = "auto") -> tuple[str, dict, str]:
    """Returns (name, palette, source). An empty palette means the knob's built-in default.
    source names what Auto follows on the knob: "Omarchy", "macOS", or "" (config/default)."""
    if setting and setting not in ("auto", "default"):
        got = builtin(setting) or load_path(Path(setting))
        if got:
            return got[0], got[1], ""
        log.warning("theme %s not found; using default", setting)
    if setting == "auto":
        for d in CURRENT_DIRS:
            if d.exists():
                got = load_path(d)
                if got:
                    return got[0], got[1], "Omarchy"
        dark = macos_dark()
        if dark is False:
            name, pal = builtin("catppuccin-latte")
            return name, pal, "macOS"
        if dark:
            return "knobpilot", {}, "macOS"
    return "default", {}, ""


def message(name: str, pal: dict, src: str = "") -> dict:
    m = {"t": "theme", "name": name, "c": pal}
    if src:
        m["src"] = src
    return m


def signature(pal: dict) -> str:
    return hashlib.sha1(json.dumps(pal, sort_keys=True).encode()).hexdigest()
