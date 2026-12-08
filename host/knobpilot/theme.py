"""Knob colour palette: Omarchy's current theme on Linux, KnobPilot's own palette elsewhere.

config.json "theme":
  "auto"     Omarchy theme if one is active, else the default palette (default)
  "default"  KnobPilot palette
  "<path>"   an Omarchy theme directory, colors.toml or alacritty.toml (handy for previews)

The knob stores the palette and restarts once when it changes, so the daemon sends the same
message on every hello and only re-sends when the parsed palette's hash changes.
"""
from __future__ import annotations

import hashlib
import json
import logging
import os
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
    return pal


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


def current(setting: str = "auto") -> tuple[str, dict]:
    """Returns (name, palette). An empty palette means the knob's built-in default."""
    if setting and setting not in ("auto", "default"):
        got = load_path(Path(setting))
        if got:
            return got
        log.warning("theme %s not found; using default", setting)
    if setting == "auto":
        for d in CURRENT_DIRS:
            if d.exists():
                got = load_path(d)
                if got:
                    return got
    return "default", {}


def message(name: str, pal: dict) -> dict:
    return {"t": "theme", "name": name, "c": pal}


def signature(pal: dict) -> str:
    return hashlib.sha1(json.dumps(pal, sort_keys=True).encode()).hexdigest()
