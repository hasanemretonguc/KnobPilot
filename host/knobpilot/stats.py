"""System stats for the System page."""
from __future__ import annotations

import sys
import time

import psutil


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
        return {
            "t": "stats",
            "gauges": [
                {"l": "CPU", "v": round(cpu)},
                {"l": "RAM", "v": round(mem)},
                {"l": "DISK", "v": round(disk)},
            ],
            "net": f" {_rate(down)}    {_rate(up)}",
        }
