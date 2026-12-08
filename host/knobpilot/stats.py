"""System stats for the System page."""
from __future__ import annotations

import sys
import time

import psutil

from . import gaming


def _rate(n: float) -> str:
    for unit in ("B", "KB", "MB", "GB"):
        if n < 1000 or unit == "GB":
            return f"{n:.0f} {unit}/s" if unit in ("B", "KB") else f"{n:.1f} {unit}/s"
        n /= 1000
    return ""


# "/" is the sealed system volume on macOS; user data lives on the Data volume.
DISK_PATH = "/System/Volumes/Data" if sys.platform == "darwin" else "/"


class Stats:
    def __init__(self) -> None:
        psutil.cpu_percent(None)  # prime
        self._net = psutil.net_io_counters()
        self._t = time.monotonic()
        self._game = gaming.Tracker()
        self.game_msg: dict | None = None   # {"t":"game"} to send along with the last sample()

    def sample(self) -> dict:
        cpu = psutil.cpu_percent(None)
        mem = psutil.virtual_memory().percent
        disk = psutil.disk_usage(DISK_PATH).percent
        net = psutil.net_io_counters()
        now = time.monotonic()
        dt = max(now - self._t, 1e-3)
        down = (net.bytes_recv - self._net.bytes_recv) / dt
        up = (net.bytes_sent - self._net.bytes_sent) / dt
        self._net, self._t = net, now
        game, closed = self._game.update(gaming.sample(), time.time())
        self.game_msg = {"t": "game", "on": 0, **closed} if closed else None
        if game:
            self.game_msg = {
                "t": "game", "on": 1, "name": gaming.short_name(game["game"]), "fps": max(game["fps"], 1),
                "ms": f'{game["frametime_ms"]:.1f} ms' if game["frametime_ms"] else "",
                "cpu": round(cpu), "ram": round(mem),
                "gpu": -1 if game["gpu_load"] is None else round(game["gpu_load"]),
                "temp": round(game["gpu_temp"] or -1),
            }   # playing: GPU replaces DISK on the rings, FPS takes the middle, frame time/temp under it
            # Bottom line is ~190 px wide on the knob (<= ~24 chars): keep it short.
            bits = [f'{game["frametime_ms"]:.1f} ms'] if game["frametime_ms"] else []
            if game["gpu_temp"]:
                bits.append(f'{game["gpu_temp"]:.0f}°C')
            if game["vram_gb"]:
                bits.append(f'{game["vram_gb"]:.1f} GB')
            return {
                "t": "stats",
                "gauges": [
                    {"l": "CPU", "v": round(cpu)},
                    {"l": "GPU", "v": round(game["gpu_load"] or 0)},
                    {"l": "RAM", "v": round(mem)},
                ],
                "fps": max(game["fps"], 1),
                "net": " · ".join(bits),
            }
        return {
            "t": "stats",
            "gauges": [
                {"l": "CPU", "v": round(cpu)},
                {"l": "RAM", "v": round(mem)},
                {"l": "DISK", "v": round(disk)},
            ],
            "net": f" {_rate(down)}    {_rate(up)}",
        }
