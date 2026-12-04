"""Mirror macOS Notification Center entries (Discord, WhatsApp, …) to the knob.

Reads the usernoted SQLite database read-only. macOS protects it with TCC, so the app that
runs the daemon (Terminal, iTerm, …) needs Full Disk Access. Message text only appears if
the source app puts it in the notification (Discord: "Show message content" must be on).
Nothing leaves this machine: entries go over USB to the knob only.
"""
from __future__ import annotations

import logging
import plistlib
import sqlite3
from pathlib import Path
from typing import Optional

log = logging.getLogger("notif")

DB = Path.home() / "Library/Group Containers/group.com.apple.usernoted/db2/db"


class NotificationReader:
    def __init__(self, apps: dict[str, dict]):
        # apps: bundle id -> {"name": "Discord", "color": "5865F2"}
        # usernoted stores bundle ids lowercased (com.hnc.discord), so match case-insensitively.
        self.apps = {k.lower(): v for k, v in apps.items()}
        self.last_id: Optional[int] = None
        self.error: Optional[str] = None

    def _connect(self) -> sqlite3.Connection:
        return sqlite3.connect(f"file:{DB}?mode=ro", uri=True, timeout=1.0)

    def poll(self) -> list[dict]:
        """Returns new notifications from allowed apps since the previous poll."""
        try:
            con = self._connect()
            try:
                if self.last_id is None:
                    # Start from "now": do not replay history on startup.
                    row = con.execute("SELECT IFNULL(MAX(rec_id), 0) FROM record").fetchone()
                    self.last_id = int(row[0])
                    self.error = None
                    return []
                rows = con.execute(
                    "SELECT r.rec_id, a.identifier, r.data FROM record r JOIN app a ON a.app_id = r.app_id "
                    "WHERE r.rec_id > ? ORDER BY r.rec_id",
                    (self.last_id,),
                ).fetchall()
            finally:
                con.close()
        except sqlite3.Error as e:
            msg = str(e)
            if msg != self.error:
                log.warning("notification DB unavailable (%s). Grant Full Disk Access to the app running "
                            "the daemon: System Settings > Privacy & Security > Full Disk Access.", msg)
            self.error = msg
            return []
        self.error = None
        out = []
        for rec_id, bundle, blob in rows:
            self.last_id = max(self.last_id, rec_id)
            app = self.apps.get((bundle or "").lower())
            if not app:
                continue
            parsed = parse_record(blob)
            if not parsed:
                continue
            out.append({"app": app.get("name", bundle), "color": app.get("color", "6AA8FF"), **parsed})
        return out


def parse_record(blob: bytes) -> Optional[dict]:
    try:
        d = plistlib.loads(blob)
    except Exception:
        return None
    req = d.get("req", {}) if isinstance(d, dict) else {}
    title = str(req.get("titl") or "")
    sub = str(req.get("subt") or "")
    body = str(req.get("body") or "")
    if not (title or body):
        return None
    # Discord: title = sender, subtitle = "#channel (Server)" when in a server.
    if sub:
        title = f"{title} · {sub}" if title else sub
    return {"title": title[:80], "body": body[:240]}
