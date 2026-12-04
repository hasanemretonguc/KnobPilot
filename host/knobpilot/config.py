"""User config at ~/.knobpilot/config.json (created with defaults on first run)."""
from __future__ import annotations

import json
import logging

from .paths import CONFIG, ensure_home

log = logging.getLogger("config")

# Shortcut ring on the Keys page (max 8). icon: see sym_from_name() in firmware/main/ui.c.
# action: {"media": "playpause|next|prev"} | {"keys": "cmd+shift+4"} | {"shell": "..."} |
#         {"app": "Name"} | {"builtin": "mic|mute|lock"}
DEFAULT_CONFIG = {
    "approval_timeout_s": 45,
    # macOS Notification Center mirror (needs Full Disk Access). bundle id -> name + accent color.
    "notifications": {
        "enabled": True,
        "poll_s": 1.5,
        "apps": {
            "com.hnc.Discord": {"name": "Discord", "color": "5865F2"},
            "net.whatsapp.WhatsApp": {"name": "WhatsApp", "color": "25D366"},
            "com.tinyspeck.slackmacgap": {"name": "Slack", "color": "E01E5A"},
            "ru.keepcoder.Telegram": {"name": "Telegram", "color": "2AABEE"},
            "com.apple.MobileSMS": {"name": "Messages", "color": "34C759"},
        },
    },
    "volume_step": 2,
    "scroll_lines_per_step": 3,
    "keys": [
        {"id": "playpause", "icon": "play", "label": "Play / Pause", "action": {"media": "playpause"}},
        {"id": "mic", "icon": "mic", "label": "Mic mute", "action": {"builtin": "mic"}},
        {"id": "screenshot", "icon": "image", "label": "Screenshot", "action": {"keys": "cmd+shift+4"}},
        {"id": "lock", "icon": "lock", "label": "Lock screen", "action": {"keys": "ctrl+cmd+q"}},
        {"id": "mission", "icon": "home", "label": "Mission Control", "action": {"keys": "ctrl+up"}},
        {"id": "terminal", "icon": "keyboard", "label": "Terminal", "action": {"app": "Terminal"}},
    ],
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
