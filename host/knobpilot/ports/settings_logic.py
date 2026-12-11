"""Non-AppKit logic of the Settings window: config.json read/write, HA / hub test URLs, launchd login item,
import of the old KnobLink Companion's hub token. Tested in tests/test_settings_logic.py."""
from __future__ import annotations

import json
import os
import plistlib
import subprocess
import urllib.error
import urllib.request
from pathlib import Path
from typing import Any, Callable, Optional

from .. import paths

OLD_COMPANION_SERVICE = "com.knobos.companion.ai-limits"   # Stats.swift Keychain service
OLD_COMPANION_ACCOUNT = "hub-token"
HUB_TOKEN_NAME = "hub-token"
LAUNCH_LABEL = "com.knobpilot.daemon"
LAUNCH_PLIST = Path.home() / "Library" / "LaunchAgents" / (LAUNCH_LABEL + ".plist")


# ---------------------------------------------------------------- config.json

def read_user_config(path: Optional[Path] = None) -> dict:
    try:
        d = json.loads((path or paths.CONFIG).read_text())
        return d if isinstance(d, dict) else {}
    except (OSError, ValueError):
        return {}


def update_config(section: str, values: dict, path: Optional[Path] = None) -> dict:
    """Merges `values` into config.json[section] (None deletes a key), keeping every other key. Atomic write."""
    path = path or paths.CONFIG
    cfg = read_user_config(path)
    sec = cfg.get(section) if isinstance(cfg.get(section), dict) else {}
    for k, v in values.items():
        if v is None:
            sec.pop(k, None)
        elif isinstance(v, dict) and isinstance(sec.get(k), dict):
            sec[k] = {**sec[k], **v}
        else:
            sec[k] = v
    cfg[section] = sec
    tmp = path.with_suffix(".tmp")
    tmp.write_text(json.dumps(cfg, indent=2))
    os.replace(tmp, path)
    return cfg


def ha_form_values(cfg: dict) -> dict:
    ha = cfg.get("ha") if isinstance(cfg.get("ha"), dict) else {}
    pr = ha.get("printer") if isinstance(ha.get("printer"), dict) else {}
    return {"url": str(ha.get("url") or ""), "label": str(ha.get("label") or "knob"),
            "poll_s": ha.get("poll_s", 3), "printer_on": bool(pr.get("enabled", False)),
            "printer_label": str(pr.get("label") or "knob_printer")}


def ha_save_values(url: str, label: str, poll_s: str, printer_on: bool, printer_label: str) -> dict:
    """Form strings -> the `ha` section update. Raises ValueError with a message for the user."""
    url = normalize_url(url, allow_empty=True)
    try:
        poll = float(poll_s)
    except ValueError:
        raise ValueError("poll interval must be a number of seconds")
    if not 1 <= poll <= 300:
        raise ValueError("poll interval must be between 1 and 300 seconds")
    return {"url": url, "label": label.strip() or "knob", "poll_s": int(poll) if poll == int(poll) else poll,
            "printer": {"enabled": bool(printer_on), "label": printer_label.strip() or "knob_printer"}}


# ---------------------------------------------------------------- URLs and tests

def normalize_url(url: str, allow_empty: bool = False) -> str:
    u = (url or "").strip().rstrip("/")
    if not u:
        if allow_empty:
            return ""
        raise ValueError("URL is empty")
    if "://" not in u:
        u = "http://" + u
    if not u.lower().startswith(("http://", "https://")):
        raise ValueError("URL must start with http:// or https://")
    return u


def ha_test_url(url: str) -> str:
    return normalize_url(url) + "/api/"


def hub_test_url(url: str) -> str:
    return normalize_url(url) + "/api/limits/latest"


def http_get(url: str, token: str, timeout: float = 6.0, opener: Optional[Callable] = None) -> tuple[bool, str]:
    """GET with a Bearer token -> (ok, one-line text). Never includes the token."""
    req = urllib.request.Request(url, headers={"Authorization": "Bearer " + token, "Accept": "application/json", "User-Agent": "KnobPilot/1.0"})
    try:
        with (opener or urllib.request.urlopen)(req, timeout=timeout) as r:
            body = r.read(65536).decode("utf-8", "replace")
            return True, "OK (HTTP %s)%s" % (r.status, _summary(body))
    except urllib.error.HTTPError as e:
        hint = " (token rejected)" if e.code in (401, 403) else ""
        return False, "HTTP %d%s" % (e.code, hint)
    except (urllib.error.URLError, OSError, ValueError) as e:
        return False, "unreachable: %s" % getattr(e, "reason", e)


def _summary(body: str) -> str:
    try:
        d = json.loads(body)
    except ValueError:
        return ""
    if isinstance(d, dict) and d.get("message"):
        return ": " + str(d["message"])[:80]
    if isinstance(d, list):
        return ": %d entries" % len(d)
    return ""


def test_ha(url: str, token: str, **kw) -> tuple[bool, str]:
    try:
        return http_get(ha_test_url(url), token, **kw)
    except ValueError as e:
        return False, str(e)


def test_hub(url: str, token: str, **kw) -> tuple[bool, str]:
    try:
        return http_get(hub_test_url(url), token, **kw)
    except ValueError as e:
        return False, str(e)


# ---------------------------------------------------------------- old companion token

def read_old_hub_token() -> Optional[str]:
    r = subprocess.run(["security", "find-generic-password", "-s", OLD_COMPANION_SERVICE,
                        "-a", OLD_COMPANION_ACCOUNT, "-w"], capture_output=True, text=True)
    return (r.stdout.strip() or None) if r.returncode == 0 else None


# ---------------------------------------------------------------- open at login (launchd agent)

def login_item_enabled(plist: Optional[Path] = None) -> Optional[bool]:
    """True when the agent plist has RunAtLoad; None when no plist exists (service not installed)."""
    p = plist or LAUNCH_PLIST
    try:
        return bool(plistlib.loads(p.read_bytes()).get("RunAtLoad", False))
    except (OSError, plistlib.InvalidFileException, ValueError):
        return None


def set_login_item(on: bool, plist: Optional[Path] = None) -> None:
    """Flips RunAtLoad and KeepAlive in the agent plist. The running daemon is untouched (no bootout);
    launchd reads the file at the next login."""
    p = plist or LAUNCH_PLIST
    d = plistlib.loads(p.read_bytes())   # OSError if the service is not installed
    d["RunAtLoad"] = bool(on)
    d["KeepAlive"] = bool(on)
    p.write_bytes(plistlib.dumps(d))


def full_disk_access_hint() -> str:
    return ("Notification mirroring reads the Notification Center database and needs Full Disk Access for "
            "/Applications/KnobPilot.app (System Settings > Privacy & Security > Full Disk Access).")


# ---------------------------------------------------------------- daemon requests for the native menu app

SECRET_NAMES = ("ha-token", "hub-token")   # what the menu app may store / test (names of ports/secrets.py)


def settings_request(req: dict) -> dict:
    """Blocking handler of the `secret`, `test` and `hub_import` socket ops used by the Swift Settings window
    (the daemon runs it in an executor). Replies never contain a secret value."""
    from . import secrets
    op = req.get("op")
    try:
        if op == "secret":
            name, action = str(req.get("name", "")), req.get("action")
            if name not in SECRET_NAMES:
                return {"ok": False, "error": "unknown secret name"}
            if action == "has":
                return {"ok": True, "has": secrets.get(name) is not None}
            if action == "set":
                secrets.set(name, str(req.get("value", "")))
                return {"ok": True}
            if action == "delete":
                secrets.delete(name)
                return {"ok": True}
            return {"ok": False, "error": "unknown action"}
        if op == "test":
            kind = req.get("kind")
            if kind not in ("ha", "hub"):
                return {"ok": False, "error": "unknown test kind"}
            tok = str(req.get("token") or "").strip() or secrets.get("ha-token" if kind == "ha" else HUB_TOKEN_NAME) or ""
            if not tok:
                return {"ok": False, "text": "No token entered or stored."}
            ok, text = (test_ha if kind == "ha" else test_hub)(str(req.get("url", "")), tok)
            return {"ok": ok, "text": text}
        if op == "hub_import":
            tok = read_old_hub_token()
            if not tok:
                return {"ok": False, "error": "No old companion token in the Keychain (or access was denied)."}
            secrets.set(HUB_TOKEN_NAME, tok)
            return {"ok": True}
    except (ValueError, RuntimeError) as e:
        return {"ok": False, "error": str(e)}
    return {"ok": False, "error": "unknown op"}
