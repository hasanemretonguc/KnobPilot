"""Mirror macOS Notification Center entries (Discord, WhatsApp, …) to the knob.

Reads the usernoted SQLite database read-only. macOS protects it with TCC, so the app that
runs the daemon (Terminal, iTerm, …) needs Full Disk Access. Message text only appears if
the source app puts it in the notification (Discord: "Show message content" must be on).
Nothing leaves this machine: entries go over USB to the knob only.
"""
from __future__ import annotations

import logging
import os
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
        self.shown: list[int] = []   # rec_ids on the knob, oldest first (it keeps 12)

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
            out.append({"id": int(rec_id), "app": app.get("name", bundle), "color": app.get("color", "6AA8FF"), **parsed})
            self.shown = (self.shown + [int(rec_id)])[-20:]
        return out

    def gone(self) -> list[int]:
        """Notifications on the knob that were cleared on the Mac (their record left the DB)."""
        if not self.shown:
            return []
        try:
            con = self._connect()
            try:
                marks = ",".join("?" * len(self.shown))
                alive = {r[0] for r in con.execute(f"SELECT rec_id FROM record WHERE rec_id IN ({marks})", self.shown)}
            finally:
                con.close()
        except sqlite3.Error:
            return []
        dead = [i for i in self.shown if i not in alive]
        self.shown = [i for i in self.shown if i in alive]
        return dead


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


# ---------- Linux: watch org.freedesktop.Notifications.Notify on the session bus ----------
import html
import queue
import re
import threading

_TAG = re.compile(r"<[^>]+>")


def match_app(apps: dict[str, dict], app_name: str, desktop_entry: str = "") -> Optional[dict]:
    """apps keys are lowercase names (\"discord\", \"vesktop\", \"telegram\"); substring match on
    the sender's app_name or its desktop-entry hint."""
    hay = f"{app_name} {desktop_entry}".lower()
    for key, app in apps.items():
        if key.lower() in hay:
            return app
    return None


def parse_notify(apps: dict[str, dict], body: tuple) -> Optional[dict]:
    """body = Notify(app_name, replaces_id, app_icon, summary, body, actions, hints, expire_timeout)."""
    try:
        app_name, _rid, _icon, summary, text, _actions, hints = body[:7]
    except (TypeError, ValueError):
        return None
    entry = hints.get("desktop-entry", ("s", ""))[1] if isinstance(hints, dict) else ""
    app = match_app(apps, str(app_name), str(entry or ""))
    if not app:
        return None
    clean = lambda s: html.unescape(_TAG.sub("", str(s or ""))).strip()   # mako/dunst allow markup
    title, text = clean(summary), clean(text)
    if not (title or text):
        return None
    return {"app": app.get("name", app_name), "color": app.get("color", "6AA8FF"), "title": title[:80], "body": text[:240]}


class DbusNotificationReader:
    """Same interface as NotificationReader: poll() returns new items, .error says why it can't read."""

    RULES = [
        "type='method_call',interface='org.freedesktop.Notifications',member='Notify'",
        "type='signal',interface='org.freedesktop.Notifications',member='NotificationClosed'",
        "type='method_return'",   # Notify's reply carries the id NotificationClosed refers to
    ]

    def __init__(self, apps: dict[str, dict]):
        self.apps = apps
        self.error: Optional[str] = None
        self._q: "queue.Queue[dict]" = queue.Queue()
        self._closed: "queue.Queue[int]" = queue.Queue()
        threading.Thread(target=self._run, name="dbus-notify", daemon=True).start()

    def poll(self) -> list[dict]:
        out = []
        while not self._q.empty():
            out.append(self._q.get_nowait())
        return out

    def gone(self) -> list[int]:
        out = []
        while not self._closed.empty():
            out.append(self._closed.get_nowait())
        return out

    def _run(self) -> None:
        import time

        while True:
            try:
                self._monitor()
            except ImportError:
                self.error = "python jeepney missing"
                log.warning("notifications: pip install jeepney")
                return
            except Exception as e:   # bus restart, logout, …
                if str(e) != self.error:
                    log.warning("notification monitor stopped (%s); retrying", e)
                self.error = str(e)
            time.sleep(5)

    def _monitor(self) -> None:
        from jeepney import DBusAddress, MessageType, new_method_call
        from jeepney.io.blocking import open_dbus_connection
        from jeepney.low_level import HeaderFields

        from .linux import session_env

        os.environ.setdefault("DBUS_SESSION_BUS_ADDRESS", session_env()["DBUS_SESSION_BUS_ADDRESS"])
        # fd passing must be on: dbus-broker drops a monitor that is handed a message carrying fds
        conn = open_dbus_connection(bus="SESSION", enable_fds=True)
        try:
            mon = DBusAddress("/org/freedesktop/DBus", bus_name="org.freedesktop.DBus",
                              interface="org.freedesktop.DBus.Monitoring")
            conn.send_and_get_reply(new_method_call(mon, "BecomeMonitor", "asu", (self.RULES, 0)), timeout=5)
            self.error = None
            log.info("watching desktop notifications on D-Bus")
            pending: dict[tuple, dict] = {}   # (sender, serial) of a Notify call -> parsed item
            while True:
                msg = conn.receive()
                h = msg.header
                member = h.fields.get(HeaderFields.member)
                if h.message_type == MessageType.method_call and member == "Notify":
                    item = parse_notify(self.apps, msg.body)
                    if item:
                        pending[(h.fields.get(HeaderFields.sender), h.serial)] = item
                        if len(pending) > 50:
                            pending.pop(next(iter(pending)))
                elif h.message_type == MessageType.method_return:
                    key = (h.fields.get(HeaderFields.destination), h.fields.get(HeaderFields.reply_serial))
                    item = pending.pop(key, None)
                    if item:
                        nid = msg.body[0] if msg.body else 0
                        self._q.put({"id": int(nid), **item})
                elif h.message_type == MessageType.signal and member == "NotificationClosed":
                    self._closed.put(int(msg.body[0]))
        finally:
            conn.close()
