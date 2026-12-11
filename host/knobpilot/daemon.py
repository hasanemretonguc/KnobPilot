"""KnobPilot daemon: bridges the knob (serial), macOS (actions, stats) and Claude Code hooks (unix socket)."""
from __future__ import annotations

import asyncio
import json
import logging
import os
import time
import uuid
from typing import Optional

from . import config as config_mod
from . import artwork, theme, wifi_cache
from .system import IS_MAC, plat
from .device import Device
from .notifications import DbusNotificationReader, NotificationReader
from .sessions import SessionTracker, agy_usage, ago, claude_meta, context_percent, focus, plan_usage, read_status
from .paths import SOCKET, ensure_home
from .stats import Stats

log = logging.getLogger("daemon")

_VENDORS = {"logitech", "sony", "apple", "bose", "jabra", "razer", "steelseries", "corsair", "microsoft", "samsung", "anker"}


def device_kind(d: dict) -> str:
    """Icon on the knob: kb / mouse / hs (headset) / bt (anything else). The name beats the OS hint
    (upower files a Logitech mouse under "keyboard_...")."""
    groups = (("hs", ("headset", "headphone", "buds", "airpods", "virtuoso", "wh-", "earbud", "audio")),
              ("kb", ("keyboard", "kbd", "g915", "k380")),
              ("mouse", ("mouse", "g502", "mx master", "trackpad", "pointer")))
    for text in (d["n"].lower(), d.get("k", "").lower()):
        for kind, words in groups:
            if any(w in text for w in words):
                return kind
    return "bt"


def short_device_name(name: str) -> str:
    """Idle-face label: drop a leading vendor word, keep it under ~8 chars ("Logitech G915 TKL" -> "G915")."""
    words = name.split()
    if len(words) > 1 and words[0].lower() in _VENDORS:
        words = words[1:]
    return words[0][:8] if words else name[:8]


class Daemon:
    def __init__(self) -> None:
        self.cfg = config_mod.load()
        self.loop: Optional[asyncio.AbstractEventLoop] = None
        self.device = Device(on_message=self._from_device_thread, on_connect=self._on_connect_thread,
                             wifi=bool(self.cfg.get("wifi", True)), knob_host=str(self.cfg.get("knob_host", "")))
        from .ports.ha import HAPort   # port: Home Assistant + printer, polls only while its page is visible
        self.ha = HAPort(self.cfg, lambda msg: self.device.send(msg), self._run)
        from .battery_log import BatteryLog   # history + drain report (#19)
        self.bat_log = BatteryLog()
        self._dark = False
        self._pwr_every = 0   # power analysis (#20): seconds between samples, 0 = off
        self._last_pct: Optional[int] = None   # knob percent last measured on the battery
        self._page = ""                    # page the knob shows, for the drain report
        self.knob_bat: dict = {}           # last {"t":"bat"} from the knob: mv, pct, ext, link (#18)
        self._wifi_fut: Optional[asyncio.Future] = None
        self._wifi_want = "wifi"           # reply type the pending _wifi_cmd waits for
        self.wifi_nets: Optional[dict] = wifi_cache.load()   # {"nets": [...], "ts": epoch} last seen over USB
        self.stats = Stats()
        self.pending: dict[str, asyncio.Future] = {}
        self.sessions: dict[str, dict] = {}   # session_id -> {"state": working|waiting|idle, "project": str, "ts": float}
        # Claude hook notifications on the knob's Inbox, per session, so they can be taken back once
        # the user has dealt with that session. Ids live far above macOS rec_ids.
        self._notify_ids: dict[str, list[int]] = {}
        self._notify_seq = 1 << 30
        self._vol_target: Optional[int] = None
        self._vol_task: Optional[asyncio.Task] = None
        self._last_local_vol = 0.0
        self._art_key: Optional[str] = None
        self.tracker = SessionTracker()
        self._sessions_sig = ""
        self._queue_rows: list[dict] = []   # last queue sent to the knob (host keeps the track ids)
        self._queue_sig = ""
        self._queue_key = ""
        self._queue_at = 0.0
        ncfg = self.cfg.get("notifications", {})
        reader = NotificationReader if IS_MAC else DbusNotificationReader
        self.notif = reader(ncfg.get("apps", {})) if ncfg.get("enabled") else None
        self._theme_sig = ""
        self._bat_sig = ""
        self._audio_rows: list[dict] = []   # last output list sent to the knob (host keeps the sink names)
        self._audio_sig = ""
        self._last_alert = 0.0

    def _quiet(self) -> bool:
        """True when an alert (toast + haptic) fired moments ago: a burst of notifications still lands
        in the Inbox one by one, but only the first one buzzes the knob."""
        now = time.monotonic()
        burst = now - self._last_alert < 8.0
        if not burst:
            self._last_alert = now
        return burst

    # ---------- device side ----------
    def _from_device_thread(self, msg: dict) -> None:
        self.loop.call_soon_threadsafe(self._on_device_msg, msg)

    def _on_connect_thread(self) -> None:
        self.loop.call_soon_threadsafe(self._on_connect)

    def _on_connect(self) -> None:
        # Opening the port resets the chip; the knob sends "hello" once its UI is up, then we sync.
        self.device.send({"t": "hello"})

    def _push_theme(self, force: bool = False) -> None:
        name, pal, src = theme.current(self.cfg.get("theme", "auto"))
        sig = theme.signature({**pal, "_name": name, "_src": src})
        if force or sig != self._theme_sig:
            if sig != self._theme_sig:
                log.info("theme: %s", name)
            self._theme_sig = sig
            # The knob recolours itself in place if it is on Auto; on a pinned theme it only notes the name.
            self.device.send(theme.message(name, pal, src))

    async def _theme_loop(self) -> None:
        while True:
            await asyncio.sleep(3.0)
            if self.device.connected:
                try:
                    self._push_theme()
                except Exception:
                    log.exception("theme check failed")

    def _sync_knob(self) -> None:
        self._push_theme(force=True)
        self._push_claude_status()
        if self.device.transport == "usb":
            self.device.send({"t": "wifi"})   # refreshes the saved-network list for the Settings window
        if self.notif:
            need = "needs Full Disk Access" if IS_MAC else "notifications unavailable"
            self.device.send({"t": "inbox", "status": need if self.notif.error else "Discord, WhatsApp, Slack…"})
        # Re-send approvals still waiting (device may have rebooted).
        for rid, fut in self.pending.items():
            req = getattr(fut, "knob_request", None)
            if req and not fut.done():
                self.device.send(req)

    def _on_device_msg(self, m: dict) -> None:
        t = m.get("t")
        if t == "log":
            log.debug("fw: %s", m.get("m"))
            if str(m.get("m", "")).startswith(("E ", "W ")):
                log.warning("fw: %s", m.get("m"))
        elif t == "bat":
            if m.get("ext") != self.knob_bat.get("ext") and "ext" in m:
                log.info("knob %s (%s mV)", "on external power" if m.get("ext") else f"on battery, {m.get('pct')}%", m.get("mv"))
            self.knob_bat = m
            self.bat_log.knob(m, self._page)
            if not IS_MAC and "pct" in m and "ext" in m:   # Omarchy Gadget Batteries plugin shows the knob too
                from . import battery_log
                if int(m["pct"]) >= 0 and not m["ext"]:
                    self._last_pct = int(m["pct"])
                if self._last_pct is None:
                    self._last_pct = battery_log.last_known_pct(battery_log.load(self.bat_log.path))
                battery_log.write_external(m, self._last_pct)
            if m.get("ip"):
                self.device.remember_ip(str(m["ip"]))
        elif t in ("wifi", "wifi_scan"):
            if t == "wifi" and isinstance(m.get("nets"), list) and self.device.transport == "usb":
                self.wifi_nets = wifi_cache.save(m["nets"])
            if self._wifi_fut and not self._wifi_fut.done() and t == self._wifi_want:
                self._wifi_fut.set_result(m)
        elif t == "pair":
            log.info("knob %s paired with this computer", m.get("id"))
        elif t == "hello":
            log.info("knob fw %s over %s, battery %s mV", m.get("fw"), self.device.transport, m.get("bat_mv"))
            self._page = str(m.get("page") or self._page)
            self.ha.page_changed(m.get("page"))   # a knob that stayed on the Home Assistant page keeps polling
            if "ext" in m:
                self.knob_bat = {"mv": m.get("bat_mv"), "pct": m.get("pct"), "ext": m.get("ext")}
            # Knob (re)booted or answered our hello: its UI is ready, push everything again.
            if self.device.transport == "usb":
                # The pair message sent at connect often arrives while the knob is still booting (opening the
                # serial port can reset it) and is lost: say it again now that the knob is ready.
                self.device.send({"t": "pair", "key": self.device.key.hex()})
            self._sync_knob()
            if self._pwr_every:   # a rebooted knob forgot that analysis was on
                self.device.send({"t": "pwr", "on": 1, "s": self._pwr_every})
            self._art_key = None  # knob lost its artwork buffer on reboot
            self._sessions_sig = ""
            self._usage_sig = ""
            self._queue_sig = ""
            self._queue_at = 0.0
            self._bat_sig = ""
            self._audio_sig = ""
            asyncio.ensure_future(self._push_state())
        elif t == "art_retry":
            # Bytes were lost on the USB link; resend the cover (a few times per track at most).
            self._art_retries = getattr(self, "_art_retries", 0) + 1
            if self._art_retries <= 3:
                self._art_key = None
        elif t == "enc":
            self._on_encoder(m)
        elif t == "jog":   # port: Jog Dial (ports/jog.py)
            from .ports import jog
            jog.handle(m, self)
        elif t == "btn":
            if m.get("page") in ("ha", "printer"):   # port: Home Assistant + printer (ports/ha.py)
                self.ha.handle_btn(m)
            else:
                self._on_button(m)
        elif t == "answer":
            fut = self.pending.get(m.get("id", ""))
            if fut and not fut.done():
                fut.set_result(m.get("decision", "terminal"))
        elif t in ("snap_begin", "snap", "snap_end"):
            self._on_snap(m)
        elif t == "pwr":
            from . import power_log
            power_log.sample(m)
        elif t == "dark":
            self._dark = bool(m.get("on"))   # knob screen is off: slow the periodic pushes (#20)
        elif t == "page":
            log.debug("page -> %s", m.get("name"))
            self._page = str(m.get("name") or "")
            self.ha.page_changed(m.get("name"))
        elif t == "theme_mode":
            # Picked on the knob's Theme page: Auto follows what we send, Manual pins a stock theme.
            log.info("knob theme: %s", "auto" if m.get("auto") else "manual %s" % m.get("id"))

    def _on_snap(self, m: dict) -> None:
        import base64

        t = m["t"]
        if t == "snap_begin":
            self._snap = {"w": m["w"], "h": m["h"], "buf": bytearray(m["w"] * m["h"] * 2)}
        elif t == "snap" and getattr(self, "_snap", None):
            data = base64.b64decode(m["d"])
            o = int(m["o"])
            self._snap["buf"][o:o + len(data)] = data
        elif t == "snap_end":
            fut = getattr(self, "_snap_fut", None)
            snap = getattr(self, "_snap", None)
            if fut and not fut.done():
                fut.set_result(snap if m.get("ok") else None)

    async def snapshot(self, path: str) -> bool:
        from PIL import Image

        self._snap = None
        self._snap_fut = self.loop.create_future()
        self.device.send({"t": "snap"})
        try:
            snap = await asyncio.wait_for(self._snap_fut, timeout=15)
        except asyncio.TimeoutError:
            return False
        if not snap:
            return False
        w, h, buf = snap["w"], snap["h"], snap["buf"]
        px = []
        for i in range(0, len(buf), 2):
            v = buf[i] | (buf[i + 1] << 8)
            px.append((((v >> 11) & 31) << 3, ((v >> 5) & 63) << 2, (v & 31) << 3))
        img = Image.new("RGB", (w, h))
        img.putdata(px)
        img.save(path)
        return True

    def _on_encoder(self, m: dict) -> None:
        page = m.get("page")
        if page == "home":
            self._last_local_vol = time.monotonic()
            self._vol_target = int(m["vol"]) if "vol" in m else None
            if self._vol_target is not None and (self._vol_task is None or self._vol_task.done()):
                self._vol_task = asyncio.ensure_future(self._apply_volume())

    def jog_volume(self, delta: int) -> None:
        """Jog Dial volume: a relative step through the same latest-wins path as the Home knob."""
        base = self._vol_target if self._vol_target is not None else getattr(self, "_jog_vol", None)
        if base is None or time.monotonic() - getattr(self, "_jog_vol_at", 0) > 2:
            base = plat.get_volume()[0]
        self._jog_vol = self._vol_target = max(0, min(100, base + delta))
        self._jog_vol_at = self._last_local_vol = time.monotonic()
        if self._vol_task is None or self._vol_task.done():
            self._vol_task = asyncio.ensure_future(self._apply_volume())

    async def _apply_volume(self) -> None:
        # Latest-wins: fast knob spins collapse into a few osascript calls.
        while self._vol_target is not None:
            v, self._vol_target = self._vol_target, None
            await self._run(plat.set_volume, v)

    def _on_button(self, m: dict) -> None:
        bid = m.get("id")
        if m.get("page") == "claude" and str(bid).startswith("s:"):
            sess = self.tracker.get(int(str(bid)[2:]))
            if sess:
                log.info("focus session %s (%s in %s)", sess.pid, sess.project, sess.app_name)
                asyncio.ensure_future(self._run(focus, sess))
            return
        if m.get("page") == "home" and str(bid).startswith("q:"):
            row = next((r for r in self._queue_rows if r["u"] == str(bid)[2:]), None)
            if row:
                log.info("queue: play %s", row["t"])
                asyncio.ensure_future(self._run(plat.play_queue_item, row["id"]))
                asyncio.get_running_loop().call_later(1.5, lambda: asyncio.ensure_future(self._push_state()))
            return
        if m.get("page") == "audio" and str(bid).startswith("a:"):
            row = next((r for r in self._audio_rows if r["id"] == str(bid)[2:]), None)
            if row:   # a stale id (output gone since the list was sent) is ignored
                log.info("audio output -> %s", row["n"])
                asyncio.ensure_future(self._switch_output(row["name"]))
            return
        action = {"mute": {"builtin": "mute"}, "playpause": {"media": "playpause"},
                  "next": {"media": "next"}, "prev": {"media": "prev"}}.get(bid) if m.get("page") == "home" else None
        if not action:
            log.warning("no action for button %s", bid)
            return
        asyncio.ensure_future(self._run(self._do_action, action))
        asyncio.get_running_loop().call_later(0.4, lambda: asyncio.ensure_future(self._push_state()))

    async def _switch_output(self, name: str) -> None:
        await self._run(plat.set_audio_output, name)
        self._audio_sig = ""
        await self._push_audio()
        await self._push_state()   # every output keeps its own volume

    async def _push_audio(self) -> None:
        if not self.device.connected:
            return
        rows = (await self._run(plat.audio_outputs))[:8]
        sig = repr([(r["id"], r["n"], r["on"]) for r in rows])
        if sig == self._audio_sig:
            return
        self._audio_sig = sig
        self._audio_rows = rows
        self.device.send({"t": "audio", "items": [{"id": r["id"], "n": r["n"], "k": r["k"], **({"on": 1} if r["on"] else {})}
                                                  for r in rows]})

    async def _audio_loop(self) -> None:
        """Outputs every 3 s, so devices plugged in or switched on the computer show up on the knob."""
        while True:
            try:
                await self._push_audio()
            except Exception:
                log.exception("audio output poll failed")
            await asyncio.sleep(3.0)

    @staticmethod
    def _do_action(a: dict) -> None:
        if "media" in a:
            plat.media_key(a["media"])
        elif a.get("builtin") == "mute":
            plat.toggle_mute()

    async def _run(self, fn, *args):
        return await self.loop.run_in_executor(None, fn, *args)

    # ---------- periodic pushes ----------
    async def _push_state(self) -> None:
        if not self.device.connected:
            return
        vol, muted = await self._run(plat.get_volume)
        np = await self._run(plat.now_playing)
        art_b64 = np.pop("art_b64", "")
        art_url = np.pop("art_url", "")
        self._art_b64, self._art_url = art_b64, art_url
        lt = time.localtime()
        days = ["Pzt", "Sal", "Çar", "Per", "Cum", "Cmt", "Paz"]
        months = ["Oca", "Şub", "Mar", "Nis", "May", "Haz", "Tem", "Ağu", "Eyl", "Eki", "Kas", "Ara"]
        date = f"{days[lt.tm_wday]} {lt.tm_mday} {months[lt.tm_mon - 1]}"
        msg = {"t": "state", "time": time.strftime("%H:%M"), "date": date, "muted": muted, **np}
        key = f'{np.get("source")}|{np.get("album")}|{np.get("artist")}|{len(art_b64)}|{art_url}' if np.get("title") else ""
        if key != self._art_key:
            if self._art_key is not None:
                self._art_retries = 0   # new track (not a retry)
            self._art_key = key
            asyncio.ensure_future(self._push_art(np.get("source", "") if key else ""))
        if time.monotonic() - self._last_local_vol > 1.5:
            msg["vol"] = vol
        self.device.send(msg)
        await self._push_queue(key)

    async def _push_queue(self, track_key: str) -> None:
        # Refresh when the track changed, and every 10 s to follow edits made in the player.
        now = time.monotonic()
        if track_key == self._queue_key and now - self._queue_at < 10:
            return
        self._queue_at = now
        self._queue_key = track_key
        rows = await self._run(plat.queue)
        if rows is None:
            rows = []
        sig = repr([(r["u"], r["t"]) for r in rows])
        if sig == self._queue_sig:
            return
        self._queue_sig = sig
        self._queue_rows = rows
        self.device.send({"t": "queue", "items": [{k: r[k] for k in ("u", "t", "a", "c") if k in r} for r in rows]})

    async def _push_art(self, source: str) -> None:
        # One transfer at a time; a newer track simply follows the current one.
        if not hasattr(self, "_art_lock"):
            self._art_lock = asyncio.Lock()
        async with self._art_lock:
            await self._push_art_locked(source)

    async def _push_art_locked(self, source: str) -> None:
        raw = await self._run(artwork.fetch, source, getattr(self, "_art_b64", ""),
                              getattr(self, "_art_url", "")) if source else None
        px = await self._run(artwork.to_rgb565, raw) if raw else None
        if not px:
            self.device.send({"t": "art_clear"})
            return
        import base64

        aid = uuid.uuid4().hex[:8]
        self.device.send({"t": "art_begin", "id": aid, "w": artwork.SIZE, "h": artwork.SIZE})
        chunk = 2400
        for off in range(0, len(px), chunk):
            self.device.send({"t": "art", "id": aid, "o": off, "d": base64.b64encode(px[off:off + chunk]).decode()})
            # Pace the transfer: the knob's USB RX buffer is 4 KB and drops bytes when flooded.
            await asyncio.sleep(0.010)
        self.device.send({"t": "art_end", "id": aid})
        log.info("album art sent (%s, %d bytes)", source, len(px))

    async def _state_loop(self) -> None:
        while True:
            try:
                await self._push_state()
            except Exception:
                log.exception("state push failed")
            await asyncio.sleep(10.0 if self._dark else 2.0)

    async def _stats_loop(self) -> None:
        while True:
            if self.device.connected:
                self.device.send(self.stats.sample())
                if self.stats.game_msg:
                    self.device.send(self.stats.game_msg)
            else:
                self.stats.sample()
            await asyncio.sleep(5.0 if self._dark else 1.0)

    async def _battery_loop(self) -> None:
        """Peripheral batteries every 60 s (and at once after the knob (re)boots: sig reset)."""
        while True:
            if self.device.connected:
                try:
                    devs = (await asyncio.get_running_loop().run_in_executor(None, plat.battery_devices))[:6]
                    for d in devs:
                        d["s"] = short_device_name(d["n"])
                        d["k"] = device_kind(d)
                    # Always resend: the knob drops it while its UI is still booting, and it is tiny.
                    self._bat_sig = "sent"
                    self.device.send({"t": "bt", "items": devs})
                    self.bat_log.devices(devs)
                except Exception:
                    log.exception("battery poll failed")
            for _ in range(60):
                await asyncio.sleep(1.0)
                if not self._bat_sig:
                    break

    async def _notif_loop(self) -> None:
        if not self.notif:
            return
        poll = float(self.cfg["notifications"].get("poll_s", 1.5))
        was_error = None
        while True:
            items = await self._run(self.notif.poll)
            if self.notif.error != was_error:
                was_error = self.notif.error
                self.device.send({"t": "inbox", "status": "needs Full Disk Access" if was_error else "Discord, WhatsApp, Slack…"})
            for it in items:
                log.info("notification from %s", it["app"])
                self.device.send({"t": "msg", **it, **({"silent": 1} if self._quiet() else {})})
            gone = await self._run(self.notif.gone)
            if gone:
                log.info("notifications cleared on the computer: %s", gone)
                self.device.send({"t": "msg_gone", "ids": gone})
            await asyncio.sleep(poll)

    def _session_state(self, sess, meta: Optional[dict] = None) -> str:
        # Hook-reported state wins (it knows "waiting for approval"); otherwise infer from CPU use.
        for hs in self.sessions.values():
            if hs.get("pid") == sess.pid or (hs.get("cwd") and hs.get("cwd") == sess.cwd):
                if time.time() - hs["ts"] < 300:
                    return hs["state"]
        status = (meta or {}).get("status")
        if status:   # Claude Code's own busy/idle flag
            return {"busy": "working", "shell": "working"}.get(status, status)
        return "working" if sess.cpu > 4.0 else "idle"

    async def _sessions_loop(self) -> None:
        while True:
            try:
                found = await self._run(self.tracker.scan)
                metas = await self._run(lambda: [claude_meta(x.pid) for x in found])
                # Title = the session's /rename or auto title (what the terminal tab shows); project below it.
                items = []
                for x, m in zip(found, metas):
                    it = {"id": f"s:{x.pid}", "name": (m.get("title") or x.project)[:48], "app": x.project[:18],
                          "state": self._session_state(x, m), "age": ago(x.started)}
                    if x.kind == "agy":
                        # Another provider: its own usage, and Claude's plan numbers must not show for it.
                        it["name"], it["app"] = x.project[:48], "Antigravity"
                        it.update(await self._run(agy_usage))
                        items.append(it)
                        continue
                    # Status line snapshot is exact; the transcript estimate covers sessions without it.
                    ctx = context_percent(read_status(m["sid"])) if m.get("sid") else None
                    if ctx is None:
                        ctx = m.get("ctx")
                    if ctx is not None:
                        it["ctx"] = ctx
                    items.append(it)
                self._prune_dead_sessions({x.cwd for x in found})
                usage = await self._run(plan_usage)
                usig = json.dumps(usage, sort_keys=True)
                if usig != getattr(self, "_usage_sig", "") and self.device.connected:
                    self._usage_sig = usig
                    self.device.send({"t": "usage", **usage})
                sig = json.dumps(items)
                if sig != self._sessions_sig and self.device.connected:
                    self._sessions_sig = sig
                    self.device.send({"t": "sessions", "items": items[:8]})
                    n = len(items)
                    working = sum(1 for i in items if i["state"] == "working")
                    self.device.send({"t": "claude", "status": f"{n} session{'s' if n != 1 else ''}" + (f" · {working} working" if working else "") if n else "no open sessions"})
            except Exception:
                log.exception("session scan failed")
            await asyncio.sleep(2.0)

    def _prune_dead_sessions(self, live_cwds: set) -> None:
        """Hook sessions whose terminal is gone (killed, SessionEnd never fired) must not leave their
        "Done"/"waiting" rows stuck in the Inbox."""
        for sid in list(self.sessions):
            cwd = self.sessions[sid].get("cwd")
            if cwd and cwd not in live_cwds and time.time() - self.sessions[sid]["ts"] > 10:
                self.sessions.pop(sid, None)
                self._clear_session_notifs(sid)

    # ---------- Claude session tracking ----------
    def _push_claude_status(self) -> None:
        self._sessions_sig = ""   # force the session loop to resend with hook-reported states
        return
        now = time.time()
        for sid in [s for s, v in self.sessions.items() if now - v["ts"] > 6 * 3600]:
            del self.sessions[sid]
        live = list(self.sessions.values())
        if not live:
            status = "no active sessions"
        else:
            counts = {k: sum(1 for s in live if s["state"] == k) for k in ("working", "waiting", "idle")}
            parts = [f"{n} {k}" for k, n in counts.items() if n]
            status = f"{len(live)} session{'s' if len(live) != 1 else ''} · " + ", ".join(parts)
        self.device.send({"t": "claude", "status": status})

    def _clear_session_notifs(self, sid: str) -> None:
        ids = self._notify_ids.pop(sid, None) if sid else None
        if ids:
            self.device.send({"t": "msg_gone", "ids": ids})

    def _session(self, sid: str, state: str, cwd: str = "") -> None:
        if not sid:
            return
        if state == "working":
            self._clear_session_notifs(sid)   # the user answered: "waiting" / "Done" is stale now
        s = self.sessions.setdefault(sid, {"project": os.path.basename(cwd) if cwd else "", "state": state, "ts": time.time()})
        s["state"], s["ts"] = state, time.time()
        if cwd:
            s["cwd"] = cwd
            s["project"] = os.path.basename(cwd)
        self._push_claude_status()

    # ---------- hook IPC ----------
    async def _handle_client(self, reader: asyncio.StreamReader, writer: asyncio.StreamWriter) -> None:
        try:
            line = await asyncio.wait_for(reader.readline(), timeout=5)
            req = json.loads(line or b"{}")
            op = req.get("op")
            if op == "ask":
                await self._handle_ask(req, reader, writer)
                return
            if op == "notify":
                sid = req.get("session", "")
                self._clear_session_notifs(sid)   # one row per session: the newest one says it all
                self._notify_seq += 1
                if sid:
                    self._notify_ids[sid] = [self._notify_seq]
                self.device.send({"t": "notify", "id": self._notify_seq, "title": req.get("title", "Claude"),
                                  "body": req.get("body", ""), "kind": req.get("kind", "info"),
                                  **({"silent": 1} if req.get("silent") or self._quiet() else {})})
            elif op == "session":
                self._session(req.get("session", ""), req.get("state", "idle"), req.get("cwd", ""))
            elif op == "session_end":
                self.sessions.pop(req.get("session", ""), None)
                self._clear_session_notifs(req.get("session", ""))
                self._push_claude_status()
            elif op == "snap":
                ok = await self.snapshot(req.get("path", "/tmp/knob.png"))
                writer.write((json.dumps({"ok": ok}) + "\n").encode())
                await writer.drain()
                return
            elif op == "raw":
                self.device.send(req.get("msg", {}))
            elif op == "status":
                from .ports.jog import status as jog_status
                writer.write((json.dumps({"connected": self.device.connected, "link": self.device.transport,
                                          "port": self.device.port, "knob_battery": self.knob_bat,
                                          "pending": len(self.pending), "sessions": self.sessions,
                                          "jog": jog_status(), "ha": self.ha.status()}) + "\n").encode())
            elif op == "battery_report":
                from .battery_log import load, report
                writer.write((json.dumps(report(load(self.bat_log.path), float(req.get("days") or 7))) + "\n").encode())
                await writer.drain()
                return
            elif op == "power":
                self._pwr_every = int(req.get("s") or 0) if req.get("on") else 0
                self.device.send({"t": "pwr", "on": 1 if self._pwr_every else 0, "s": self._pwr_every or 5})
                writer.write((json.dumps({"ok": True, "every": self._pwr_every}) + "\n").encode())
                await writer.drain()
                return
            elif op == "apply_config":
                self.apply_config()
            elif op in ("secret", "test", "hub_import"):
                from .ports.settings_logic import settings_request
                writer.write((json.dumps(await self._run(settings_request, req)) + "\n").encode())
                await writer.drain()
                return
            elif op == "wifi":
                writer.write((json.dumps(await self._wifi_cmd(req.get("msg") or {})) + "\n").encode())
                await writer.drain()
                return
            writer.write(b'{"ok":true}\n')
            await writer.drain()
        except Exception as e:
            log.debug("client error: %s", e)
        finally:
            writer.close()

    def apply_config(self) -> None:
        """Re-reads config.json and applies what can change live (Home Assistant). Thread-safe."""
        def go() -> None:
            self.cfg = config_mod.load()
            self.ha.reconfigure(self.cfg)
        if self.loop:
            self.loop.call_soon_threadsafe(go)

    async def _wifi_cmd(self, msg: dict) -> dict:
        """Wi-Fi settings go to the knob over the cable only (it ignores them over the air). Without the
        cable the reply is an error that still carries the last saved-network list (`nets`, `nets_cached`)."""
        if self.device.transport != "usb":
            st = {"ok": False, "link": self.device.transport, "knob": self.device.port}
            st["error"] = ("the knob is linked over Wi-Fi; plug in the USB cable to change its network"
                           if self.device.transport == "wifi" else "knob not connected: plug in the USB cable")
            if self.wifi_nets:
                st.update(nets=self.wifi_nets["nets"], nets_cached=True, nets_ts=self.wifi_nets["ts"])
            return st
        scan = bool(msg.get("scan"))
        self._wifi_want = "wifi_scan" if scan else "wifi"
        self._wifi_fut = self.loop.create_future()
        self.device.send({"t": "wifi", **{k: v for k, v in msg.items() if k in ("ssid", "pass", "off", "forget", "scan")}})
        try:
            r = await asyncio.wait_for(self._wifi_fut, timeout=9 if scan else 4)
        except asyncio.TimeoutError:
            return {"ok": False, "error": "no answer from the knob (old firmware?)"}
        return {"ok": True, **{k: v for k, v in r.items() if k != "t"}}

    async def _handle_ask(self, req: dict, reader: asyncio.StreamReader, writer: asyncio.StreamWriter) -> None:
        async def reply(decision: str) -> None:
            writer.write((json.dumps({"decision": decision}) + "\n").encode())
            await writer.drain()

        if not self.device.connected:
            await reply("offline")
            return
        rid = uuid.uuid4().hex[:12]
        timeout = int(req.get("timeout") or self.cfg["approval_timeout_s"])
        knob_req = {"t": "ask", "id": rid, "tool": req.get("tool", "Tool")[:38], "detail": req.get("detail", "")[:300],
                    "project": req.get("project", "")[:60], "timeout": timeout, **({"focus": 1} if req.get("focus") else {})}
        fut: asyncio.Future = self.loop.create_future()
        fut.knob_request = knob_req  # type: ignore[attr-defined]
        self.pending[rid] = fut
        self._session(req.get("session", ""), "waiting", req.get("cwd", ""))
        self.device.send(knob_req)
        log.info("ask %s: %s %s", rid, knob_req["tool"], knob_req["detail"][:60])

        # If the hook process goes away (answered in the terminal, Claude interrupted), dismiss on the knob.
        eof = asyncio.ensure_future(reader.read())
        try:
            done, _ = await asyncio.wait({fut, eof}, timeout=timeout, return_when=asyncio.FIRST_COMPLETED)
            if fut in done:
                decision = fut.result()
                log.info("ask %s -> %s", rid, decision)
                await reply(decision)
                self._session(req.get("session", ""), "working" if decision == "allow" else "waiting")
                if req.get("focus") and decision == "terminal":
                    cwd = req.get("cwd", "")
                    sess = next((s for s in self.tracker._static.values() if s.cwd == cwd), None)
                    if sess:
                        asyncio.ensure_future(self._run(focus, sess))
            elif eof in done:
                self.device.send({"t": "dismiss", "id": rid, "reason": "Answered in terminal"})
            else:
                self.device.send({"t": "dismiss", "id": rid, "reason": "Timed out"})
                await reply("timeout")
        finally:
            eof.cancel()
            self.pending.pop(rid, None)

    # ---------- main ----------
    async def run(self) -> None:
        self.loop = asyncio.get_running_loop()
        ensure_home()
        if SOCKET.exists():
            SOCKET.unlink()
        server = await asyncio.start_unix_server(self._handle_client, path=str(SOCKET))
        os.chmod(SOCKET, 0o600)
        log.info("listening on %s", SOCKET)
        self.device.start()
        await asyncio.gather(server.serve_forever(), self._state_loop(), self._stats_loop(), self._notif_loop(), self._sessions_loop(), self._battery_loop(), self._audio_loop(),
                             self._theme_loop())
