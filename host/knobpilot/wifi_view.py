"""Text for the saved / nearby Wi-Fi networks, shared by the CLI and the Settings window (no AppKit)."""
from __future__ import annotations

import time
from typing import Optional


def signal_bars(rssi: int) -> int:
    """1..4 bars: >= -60 dBm 4, >= -70 3, >= -80 2, else 1."""
    return 4 if rssi >= -60 else 3 if rssi >= -70 else 2 if rssi >= -80 else 1


def bars_text(rssi: int) -> str:
    n = signal_bars(rssi)
    return "▮" * n + "▯" * (4 - n)


def saved_rows(r: dict) -> list[tuple[str, str]]:
    """(ssid, display line) for each saved network of a `wifi` reply. The current one reads
    '● Panteon – connected, -54 dBm'; while the knob is only connecting '● Panteon – connecting…'."""
    state = r.get("state")
    live = not r.get("nets_cached")   # a cached list says nothing about the present connection
    rows = []
    for n in r.get("nets") or []:
        ssid = n.get("ssid", "")
        if n.get("cur") and live:
            if state in ("up", "linked"):
                extra = "connected" + (", %s dBm" % r["rssi"] if r.get("rssi") else "")
            else:
                extra = "connecting…"
            rows.append((ssid, "● %s – %s" % (ssid, extra)))
        else:
            rows.append((ssid, "   " + ssid))
    return rows


def scan_rows(aps: list) -> list[tuple[str, str]]:
    rows = []
    for a in aps or []:
        ssid = a.get("ssid", "")
        rssi = int(a.get("rssi", -100))
        lock = "🔒" if a.get("auth", "open") != "open" else "  "
        rows.append((ssid, "%s  %s  %s   %d dBm%s" % (bars_text(rssi), lock, ssid, rssi,
                                                      "   saved" if a.get("saved") else "")))
    return rows


def cached_note(ts: Optional[float], now: Optional[float] = None) -> str:
    if not ts:
        return "last seen over USB"
    age = int((now if now is not None else time.time()) - ts)
    if age < 90:
        return "last seen over USB just now"
    if age < 5400:
        return "last seen over USB %d min ago" % (age // 60)
    if age < 172800:
        return "last seen over USB %d h ago" % (age // 3600)
    return "last seen over USB %d days ago" % (age // 86400)
