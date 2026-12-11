"""User config at ~/.knobpilot/config.json (created with defaults on first run)."""
from __future__ import annotations

import json
import logging
import sys

from .paths import CONFIG, ensure_home

log = logging.getLogger("config")

MAC_APPS = {
    "com.hnc.Discord": {"name": "Discord", "color": "5865F2"},
    "net.whatsapp.WhatsApp": {"name": "WhatsApp", "color": "25D366"},
    "com.tinyspeck.slackmacgap": {"name": "Slack", "color": "E01E5A"},
    "ru.keepcoder.Telegram": {"name": "Telegram", "color": "2AABEE"},
    "com.apple.MobileSMS": {"name": "Messages", "color": "34C759"},
}
# Linux: matched (case-insensitive substring) against the notification's app name / desktop entry.
LINUX_APPS = {
    "discord": {"name": "Discord", "color": "5865F2"},
    "vesktop": {"name": "Discord", "color": "5865F2"},
    "webcord": {"name": "Discord", "color": "5865F2"},
    "whatsapp": {"name": "WhatsApp", "color": "25D366"},
    "slack": {"name": "Slack", "color": "E01E5A"},
    "telegram": {"name": "Telegram", "color": "2AABEE"},
    "signal": {"name": "Signal", "color": "3A76F0"},
}
IS_MAC = sys.platform == "darwin"

DEFAULT_CONFIG = {
    "approval_timeout_s": 45,
    # Knob colours: "auto" (Omarchy theme when present), "default", or a theme dir / colors.toml path.
    "theme": "auto",
    # Notification mirror. macOS: Notification Center DB (needs Full Disk Access), keys = bundle ids.
    # Linux: D-Bus Notify monitor, keys = app names.
    "notifications": {
        "enabled": True,
        "poll_s": 1.5,
        "apps": MAC_APPS if IS_MAC else LINUX_APPS,
    },
    "volume_step": 2,
    # Wi-Fi link (#18): with no cable, connect to the knob over Wi-Fi (found by its UDP beacon).
    # knob_host: fixed "ip" or "ip:port" when broadcasts do not reach this computer.
    "wifi": True,
    "knob_host": "",
    # macOS menu bar item inside the daemon (ports/menubar.py); false turns it off.
    "menubar": True,
    # Home Assistant page + 3D printer page (port from KnobOS). The token is not here: `knobpilot ha set-token`.
    # entities: [{"id": "light.desk", "name": "Desk", "kind": "light|switch|climate|sensor"}] (kind optional)
    # printer: {"enabled": true, "label": "knob_printer"}: the HA label of the printer's device (Bambu Lab, Moonraker, OctoPrint)
    "ha": {"url": "", "entities": [], "poll_s": 3, "printer": {"enabled": False, "label": "knob_printer", "entities": []}},
}


def load() -> dict:
    ensure_home()
    if not CONFIG.exists():
        CONFIG.write_text(json.dumps(DEFAULT_CONFIG, indent=2))
        log.info("wrote default config to %s", CONFIG)
        return json.loads(json.dumps(DEFAULT_CONFIG))
    try:
        user = json.loads(CONFIG.read_text())
    except ValueError as e:
        log.error("config.json invalid (%s); using defaults", e)
        return json.loads(json.dumps(DEFAULT_CONFIG))
    merged = {**DEFAULT_CONFIG, **user}
    return merged
