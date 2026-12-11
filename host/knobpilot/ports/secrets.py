"""Secret storage for the ports (Home Assistant token, later the hub token).

macOS: the login Keychain through the `security` CLI (service "knobpilot", account = the secret's name).
Elsewhere: ~/.knobpilot/secrets.json, created with mode 0600. Tokens never go into config.json.
"""
from __future__ import annotations

import json
import os
import subprocess
import sys
from typing import Optional

from ..paths import HOME, ensure_home

SERVICE = "knobpilot"
FILE = HOME / "secrets.json"


def _mac() -> bool:
    return sys.platform == "darwin"


def get(name: str) -> Optional[str]:
    if _mac():
        r = subprocess.run(["security", "find-generic-password", "-s", SERVICE, "-a", name, "-w"],
                           capture_output=True, text=True)
        return r.stdout.strip() or None if r.returncode == 0 else None
    return _read().get(name) or None


def set(name: str, value: str) -> None:
    value = value.strip()
    if not value:
        raise ValueError("empty secret")
    if _mac():
        r = subprocess.run(["security", "add-generic-password", "-U", "-s", SERVICE, "-a", name, "-w", value],
                           capture_output=True, text=True)
        if r.returncode != 0:
            raise RuntimeError("Keychain refused: " + (r.stderr.strip() or "security failed"))
        return
    d = _read()
    d[name] = value
    _write(d)


def delete(name: str) -> None:
    if _mac():
        subprocess.run(["security", "delete-generic-password", "-s", SERVICE, "-a", name], capture_output=True)
        return
    d = _read()
    if d.pop(name, None) is not None:
        _write(d)


def _read() -> dict:
    try:
        return json.loads(FILE.read_text())
    except (OSError, ValueError):
        return {}


def _write(d: dict) -> None:
    ensure_home()
    fd = os.open(str(FILE), os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600)
    with os.fdopen(fd, "w") as f:
        json.dump(d, f)
    os.chmod(FILE, 0o600)
