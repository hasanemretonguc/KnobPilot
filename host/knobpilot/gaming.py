"""In-game performance (FPS, frame time, GPU load) from MangoHud's live CSV log.

MangoHud (`mangohud %command%` in Steam, `autostart_log=1` + `output_folder=` in MangoHud.conf)
appends one row per `log_interval` to ~/.cache/mangohud-logs/<game>_<date>.csv while a game runs. The
newest file that was written to in the last few seconds is the running game; no file = no game.
"""
from __future__ import annotations

import os
import re
import time
from typing import Optional

LOG_DIR = os.path.expanduser("~/.cache/mangohud-logs")
FRESH_S = 4.0   # a log older than this belongs to a game that has closed
_NAME = re.compile(r"^(?P<game>.+?)_(?P<at>\d{4}-\d{2}-\d{2}_\d{2}-\d{2}-\d{2})\.csv$")
GRACE_S = 6.0    # a loading stall longer than FRESH_S must not close and reopen game mode
NAME_MAX = 18    # the game face gives the name ~170 px


def _newest_live(log_dir: str) -> Optional[str]:
    best, best_m = None, 0.0
    try:
        with os.scandir(log_dir) as it:
            for e in it:
                if not e.name.endswith(".csv"):
                    continue
                m = e.stat().st_mtime
                if m > best_m:
                    best, best_m = e.path, m
    except OSError:
        return None
    return best if best and time.time() - best_m <= FRESH_S else None


def _read_header_and_tail(path: str) -> tuple[list[str], list[str]]:
    with open(path, "rb") as f:
        head = f.read(4096).decode("utf-8", "replace").splitlines()
        cols: list[str] = []
        for line in head:
            if line.startswith("fps,"):
                cols = line.split(",")
                break
        size = f.seek(0, os.SEEK_END)
        f.seek(max(0, size - 2048))
        lines = f.read().decode("utf-8", "replace").splitlines()
    # the last line may be half written: take the newest one with a full set of columns
    for line in reversed(lines):
        row = line.split(",")
        if cols and len(row) == len(cols) and not line.startswith("fps,"):
            return cols, row
    return cols, []


def sample(log_dir: str = LOG_DIR) -> Optional[dict]:
    """{"game", "fps", "frametime_ms", "gpu_load", "gpu_temp", "vram_gb", "started"} of the running game, else None."""
    path = _newest_live(log_dir)
    if not path:
        return None
    try:
        cols, row = _read_header_and_tail(path)
    except OSError:
        return None
    if not row:
        return None
    d = dict(zip(cols, row))

    def num(key: str) -> Optional[float]:
        try:
            return float(d[key])
        except (KeyError, ValueError):
            return None

    fps = num("fps")
    if fps is None:
        return None
    m = _NAME.match(os.path.basename(path))
    started = time.mktime(time.strptime(m.group("at"), "%Y-%m-%d_%H-%M-%S")) if m else None
    return {"game": m.group("game") if m else "game", "fps": round(fps), "started": started,
            "frametime_ms": num("frametime"), "gpu_load": num("gpu_load"),
            "gpu_temp": num("gpu_temp"), "vram_gb": num("gpu_vram_used")}


def short_name(name: str) -> str:
    name = name.removesuffix(".exe")
    return name if len(name) <= NAME_MAX else name[:NAME_MAX - 1] + "…"


def duration(seconds: float) -> str:
    m = int(seconds // 60)
    if m < 1:
        return "<1m"
    return f"{m // 60}h {m % 60}m" if m >= 60 else f"{m}m"


class Tracker:
    """Turns the per-second samples into "running" and a single "closed" event."""

    def __init__(self) -> None:
        self.game: Optional[dict] = None
        self._first = self._seen = 0.0

    def update(self, s: Optional[dict], now: float) -> tuple[Optional[dict], Optional[dict]]:
        """(running game or None, {"name","dur"} on the tick the game is considered closed)."""
        if s:
            if not self.game or self.game["game"] != s["game"]:
                self._first = s.get("started") or now
            self.game, self._seen = s, now
        elif self.game and now - self._seen > GRACE_S:
            closed = {"name": short_name(self.game["game"]), "dur": duration(self._seen - self._first)}
            self.game = None
            return None, closed
        return self.game, None
