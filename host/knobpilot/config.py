"""User config at ~/.knobpilot/config.json (created with defaults on first run)."""
from __future__ import annotations

import json
import logging
import sys

from .paths import CONFIG, ensure_home

log = logging.getLogger("config")

# Shortcut ring on the Keys page (max 8). icon: see sym_from_name() in firmware/main/ui.c.
# action: {"media": "playpause|next|prev"} | {"keys": "cmd+shift+4"} | {"shell": "..."} |
#         {"app": "Name"} | {"builtin": "mic|mute|lock"}
MAC_KEYS = [
    {"id": "playpause", "icon": "play", "label": "Play / Pause", "action": {"media": "playpause"}},
    {"id": "mic", "icon": "mic", "label": "Mic mute", "action": {"builtin": "mic"}},
    {"id": "screenshot", "icon": "image", "label": "Screenshot", "action": {"keys": "cmd+shift+4"}},
    {"id": "lock", "icon": "lock", "label": "Lock screen", "action": {"keys": "ctrl+cmd+q"}},
    {"id": "mission", "icon": "home", "label": "Mission Control", "action": {"keys": "ctrl+up"}},
    {"id": "terminal", "icon": "keyboard", "label": "Terminal", "action": {"app": "Terminal"}},
]
# Omarchy ships these commands on PATH; they keep working when the user rebinds Hyprland keys.
LINUX_KEYS = [
    {"id": "playpause", "icon": "play", "label": "Play / Pause", "action": {"media": "playpause"}},
    {"id": "mic", "icon": "mic", "label": "Mic mute", "action": {"builtin": "mic"}},
    {"id": "screenshot", "icon": "image", "label": "Screenshot", "action": {"shell": "omarchy-capture-screenshot"}},
    {"id": "lock", "icon": "lock", "label": "Lock screen", "action": {"shell": "omarchy-system-lock"}},
    {"id": "menu", "icon": "home", "label": "Omarchy menu", "action": {"shell": "omarchy-menu"}},
    {"id": "terminal", "icon": "keyboard", "label": "Terminal", "action": {"shell": "omarchy-launch-terminal"}},
    {"id": "dnd", "icon": "bell", "label": "Silence notifications", "action": {"shell": "omarchy-toggle-notification-silencing"}},
]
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
    "scroll_lines_per_step": 3,
    "keys": MAC_KEYS if IS_MAC else LINUX_KEYS,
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
