"""Last list of saved Wi-Fi networks the knob reported over USB (names only, never passwords).
Kept so the Settings window and `knobpilot wifi list` can still show it while the knob is on Wi-Fi."""
from __future__ import annotations

import json
import os
import time
from pathlib import Path
from typing import Optional

from . import paths


def clean_nets(nets) -> list[dict]:
    """Keeps {ssid, cur?} entries only; anything else the firmware might add is dropped."""
    out = []
    for n in nets if isinstance(nets, list) else []:
        if isinstance(n, dict) and isinstance(n.get("ssid"), str) and n["ssid"]:
            out.append({"ssid": n["ssid"], **({"cur": True} if n.get("cur") else {})})
    return out


def save(nets, path: Optional[Path] = None, now: Optional[float] = None) -> dict:
    path = path or paths.WIFI_NETS
    rec = {"nets": clean_nets(nets), "ts": now if now is not None else time.time()}
    try:
        tmp = path.with_suffix(".tmp")
        tmp.write_text(json.dumps(rec))
        os.replace(tmp, path)
    except OSError:
        pass   # the in-memory copy still works
    return rec


def load(path: Optional[Path] = None) -> Optional[dict]:
    try:
        d = json.loads((path or paths.WIFI_NETS).read_text())
        return {"nets": clean_nets(d.get("nets")), "ts": float(d.get("ts", 0))}
    except (OSError, ValueError, AttributeError, TypeError):
        return None
