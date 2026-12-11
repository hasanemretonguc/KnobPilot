"""Home Assistant page + 3D printer page (KnobOS port). Host side of the `ha` and `printer` pages.

Config (~/.knobpilot/config.json), the token is NOT in it (Keychain, `knobpilot ha set-token`):
  "ha": {"url": "http://homeassistant.local:8123",
         "entities": [{"id": "light.desk", "name": "Desk", "kind": "light"}, ...],   # kind: light|switch|climate|sensor (optional)
         "label": "knob",          # used when "entities" is empty: every HA entity with this label (as KnobOS did)
         "poll_s": 3,
         "printer": {"enabled": false, "label": "knob_printer", "entities": []}}      # label of the HA device/entities

Knob -> host: {"t":"page","name":"ha"|"printer"} (polling runs only while one of them is visible),
{"t":"btn","page":"ha","id":"t:<entity>"} toggle, "c:<entity>:<delta>" climate target (delta in steps of the
entity's target_temp_step), {"t":"btn","page":"printer","id":"p:pause|resume|stop"}.
Host -> knob: {"t":"ha","st":..,"items":[{"id","n","k","s","v","t"?}]}, {"t":"printer","st":..,...}. See docs/PROTOCOL.md.
"""
from __future__ import annotations

import asyncio
import json
import logging
import time
import urllib.error
import urllib.request
from typing import Callable, Optional

from . import secrets

log = logging.getLogger("ha")

TOKEN_NAME = "ha-token"
MAX_ITEMS = 12          # rows on the knob
MAX_NAME = 28
MAX_ID = 44             # the knob keeps ids in 48-byte buffers
HOLD_S = 3.0            # a polled climate target is ignored this long after a knob change
CLIMATE_DEBOUNCE_S = 0.6
MAX_DELTA = 10
KINDS = ("light", "switch", "climate", "sensor")
DEFAULT_PRINTER_LABEL = "knob_printer"
DEFAULT_LABEL = "knob"
USER_AGENT = "KnobPilot/1.0"   # Cloudflare in front of HA rejects Python-urllib (error 1010)
LABEL_REFRESH_S = 60.0
# Status of the link, sent as "st" (the knob maps it to a short empty-state text).
ST_OK, ST_NOCONF, ST_AUTH, ST_OFFLINE, ST_ERROR = "ok", "noconf", "auth", "offline", "error"


class HAError(Exception):
    def __init__(self, st: str, detail: str = ""):
        super().__init__(detail or st)
        self.st = st


# ---------------------------------------------------------------- HTTP

class Client:
    def __init__(self, url: str, token: str, timeout: float = 6.0, opener: Optional[Callable] = None):
        self.url = url.rstrip("/")
        self.token = token
        self.timeout = timeout
        self._open = opener or urllib.request.urlopen

    def request(self, method: str, path: str, body: Optional[dict] = None):
        data = json.dumps(body).encode() if body is not None else None
        req = urllib.request.Request(self.url + path, data=data, method=method, headers={"User-Agent": USER_AGENT, 
            "Authorization": "Bearer " + self.token, "Content-Type": "application/json"})
        try:
            with self._open(req, timeout=self.timeout) as r:
                raw = r.read()
        except urllib.error.HTTPError as e:
            raise HAError(ST_AUTH if e.code in (401, 403) else ST_ERROR, "HTTP %d" % e.code)
        except (urllib.error.URLError, OSError, TimeoutError) as e:
            raise HAError(ST_OFFLINE, str(getattr(e, "reason", e)))
        try:
            return json.loads(raw) if raw else None
        except ValueError:
            return raw.decode(errors="replace")   # /api/template returns plain text when it is not JSON

    def template(self, tpl: str):
        out = self.request("POST", "/api/template", {"template": tpl})
        if isinstance(out, str):
            try:
                return json.loads(out)
            except ValueError:
                raise HAError(ST_ERROR, "template: " + out[:80])
        return out

    def call(self, domain: str, service: str, data: dict) -> None:
        self.request("POST", "/api/services/%s/%s" % (domain, service), data)


# ---------------------------------------------------------------- entities

def clip(s, n: int = MAX_NAME) -> str:
    s = " ".join(str(s).split())
    return s if len(s) <= n else s[:n - 1] + "…"


def kind_of(ent: dict) -> str:
    k = str(ent.get("kind") or "").lower()
    if k in KINDS:
        return k
    dom = str(ent.get("id", "")).split(".")[0]
    return {"light": "light", "climate": "climate", "sensor": "sensor", "binary_sensor": "sensor"}.get(dom, "switch")


def clean_entities(raw) -> list[dict]:
    """Configured entities, capped, ids validated (domain.object_id)."""
    out, seen = [], set()
    for e in raw if isinstance(raw, list) else []:
        if isinstance(e, str):
            e = {"id": e}
        if not isinstance(e, dict):
            continue
        eid = str(e.get("id", "")).strip()
        if eid.count(".") != 1 or not all(eid.split(".")) or any(c in eid for c in " \"'{}%:") or len(eid) > MAX_ID or eid in seen:
            continue
        seen.add(eid)
        out.append({"id": eid, "name": str(e.get("name") or ""), "kind": kind_of({"id": eid, "kind": e.get("kind")})})
    return out[:MAX_ITEMS]


def states_template(ids: list[str]) -> str:
    """One template call for every configured entity (cheaper than /api/states, which returns the whole house)."""
    return ("{% set ns = namespace(o=[]) %}{% for e in " + json.dumps(ids) + " %}{% set s = states[e] %}"
            "{% if s %}{% set a = s.attributes %}"
            "{% set ns.o = ns.o + [{'id': e, 'name': s.name, 'state': s.state, 'bri': a.get('brightness'),"
            " 'modes': a.get('supported_color_modes'), 'temp': a.get('temperature'), 'cur': a.get('current_temperature'),"
            " 'min': a.get('min_temp'), 'max': a.get('max_temp'), 'step': a.get('target_temp_step'),"
            " 'unit': a.get('unit_of_measurement')}] %}{% endif %}{% endfor %}{{ ns.o | tojson }}")


def _num(v):
    return float(v) if isinstance(v, (int, float)) and not isinstance(v, bool) else None


def _fmt_t(t: float) -> str:
    return ("%g" % round(t, 1)) + "°"


def build_item(ent: dict, st: Optional[dict]) -> dict:
    """One row of the `ha` message: {id,n,k,s,v,t?}. s = on|off|unavail."""
    kind = ent["kind"]
    name = clip(ent.get("name") or (st or {}).get("name") or ent["id"])
    item = {"id": ent["id"], "n": name, "k": kind}
    state = str((st or {}).get("state", "unavailable"))
    if st is None or state in ("unavailable", "unknown"):
        item.update(s="unavail", v="n/a")
        return item
    if kind == "sensor":
        unit = st.get("unit") or ""
        item.update(s="on", v=clip(state + (" " + unit if unit and unit != "%" else unit), 12))
    elif kind == "climate":
        on = state != "off"
        t = _num(st.get("temp"))
        item.update(s="on" if on else "off", v=_fmt_t(t) if t is not None else ("On" if on else "Off"))
        if t is not None:
            item["t"] = round(t, 1)
    else:
        on = state == "on"
        item["s"] = "on" if on else "off"
        modes = st.get("modes") or []
        bri = _num(st.get("bri"))
        dims = kind == "light" and any(m != "onoff" for m in modes)
        item["v"] = ("%d%%" % round(bri * 100 / 255)) if on and dims and bri is not None else ("On" if on else "Off")
    return item


def build_items(entities: list[dict], states: list, why: str = "n/a") -> list[dict]:
    """`why` is the value of rows without a state ("offline" when HA cannot be reached)."""
    by_id = {s.get("id"): s for s in states if isinstance(s, dict)}
    items = [build_item(e, by_id.get(e["id"])) for e in entities]
    for it in items:
        if it["s"] == "unavail":
            it["v"] = why
    return items


def service_for(ent_id: str, is_on: Optional[bool]) -> tuple[str, str]:
    dom = ent_id.split(".")[0]
    if dom in ("scene", "script"):
        return dom, "turn_on"
    if dom == "climate":
        return dom, "turn_off" if is_on else "turn_on"
    return dom, "toggle"


def climate_target(st: dict, delta: int) -> Optional[float]:
    """New target after `delta` steps, clamped to the entity's limits. None if there is no target."""
    t = _num(st.get("temp"))
    if t is None:
        return None
    step = _num(st.get("step")) or 0.5
    lo, hi = _num(st.get("min")), _num(st.get("max"))
    lo = 7.0 if lo is None else lo
    hi = 35.0 if hi is None else hi
    delta = max(-MAX_DELTA, min(MAX_DELTA, int(delta)))
    return round(max(lo, min(hi, t + delta * step)), 2)


# ---------------------------------------------------------------- printer

def printer_template(label: str, extra_ids: list[str]) -> str:
    """Bambu / Moonraker / OctoPrint entities of the labelled device(s) tagged with a role (same logic as KnobOS)."""
    return (
        "{% set ns = namespace(ids=[], o=[], name='') %}"
        "{% for d in label_devices(" + json.dumps(label) + ") %}"
        "{% if not ns.name %}{% set ns.name = device_attr(d, 'name_by_user') or device_attr(d, 'name') %}{% endif %}"
        "{% set ns.ids = ns.ids + device_entities(d) %}{% endfor %}"
        "{% set ns.ids = ns.ids + label_entities(" + json.dumps(label) + ") + " + json.dumps(extra_ids) + " %}"
        "{% for e in ns.ids | unique %}{% set s = states[e] %}{% if s %}"
        "{% set dom = e.split('.')[0] %}{% set k = e.split('.')[1] %}"
        "{% set u = s.attributes.get('unit_of_measurement', '') %}{% set r = '' %}"
        "{% if dom == 'button' %}"
        "{% if 'resume' in k %}{% set r = 'resume' %}{% elif 'pause' in k %}{% set r = 'pause' %}"
        "{% elif 'stop' in k or 'cancel' in k or 'abort' in k %}{% set r = 'stop' %}{% endif %}"
        "{% elif dom == 'sensor' %}"
        "{% if u == '%' and ('progress' in k or 'percentage' in k or 'completion' in k) %}{% set r = 'progress' %}"
        "{% elif 'remaining' in k or 'time_left' in k %}{% set r = 'remaining' %}"
        "{% elif u in ['°C', '°F'] and ('nozzle' in k or 'extruder' in k or 'hotend' in k or 'tool' in k) %}"
        "{% set r = 'nozzle_t' if 'target' in k else 'nozzle' %}"
        "{% elif u in ['°C', '°F'] and 'bed' in k %}{% set r = 'bed_t' if 'target' in k else 'bed' %}"
        "{% elif 'total_layer' in k or 'layer_count' in k %}{% set r = 'layers' %}"
        "{% elif 'layer' in k %}{% set r = 'layer' %}"
        "{% elif 'task_name' in k or 'filename' in k or 'file_name' in k or 'job_name' in k %}{% set r = 'file' %}"
        "{% elif 'print_status' in k or 'current_stage' in k or 'print_state' in k or k.endswith('_status')"
        " or k.endswith('_state') %}{% set r = 'status' %}"
        "{% endif %}{% endif %}"
        "{% if r %}{% set ns.o = ns.o + [{'r': r, 'id': e, 'v': s.state, 'u': u}] %}{% endif %}"
        "{% endif %}{% endfor %}"
        "{{ {'found': (ns.ids | length) > 0, 'name': ns.name, 'e': ns.o} | tojson }}")


def _state_num(v) -> Optional[float]:
    try:
        return float(v)
    except (TypeError, ValueError):
        return None


def state_label(s: str) -> str:
    s = (s or "").lower()
    if not s:
        return ""
    for words, label in ((("pause",), "Paused"), (("run", "print"), "Printing"), (("prepare",), "Preparing"),
                         (("heat",), "Heating"), (("finish", "complete"), "Finished"), (("fail", "error"), "Failed"),
                         (("cancel",), "Cancelled"), (("idle", "standby", "ready", "operational"), "Idle"),
                         (("offline", "unavailable"), "Offline")):
        if any(w in s for w in words):
            return label
    return clip(s.capitalize(), 14)


def parse_printer(root: dict) -> dict:
    """Template result -> raw printer facts (ids of the buttons kept for the actions)."""
    p = {"found": bool(root.get("found")), "name": str(root.get("name") or ""), "status": "", "file": "",
         "pct": None, "eta": None, "nozzle": None, "nozzle_t": None, "bed": None, "bed_t": None,
         "layer": None, "layers": None, "btn": {}}
    status_exact = file_exact = False
    for o in root.get("e") or []:
        r, eid, v, u = o.get("r"), str(o.get("id", "")), str(o.get("v", "")), o.get("u") or ""
        avail = v not in ("unavailable",)
        f = _state_num(v)
        if r in ("pause", "resume", "stop"):
            p["btn"].setdefault(r, (eid, avail))
        elif r in ("progress", "nozzle", "nozzle_t", "bed", "bed_t") and p["pct" if r == "progress" else r] is None:
            p["pct" if r == "progress" else r] = f
        elif r == "remaining" and p["eta"] is None and f is not None:
            p["eta"] = int(round(f * {"h": 60, "s": 1 / 60, "d": 1440}.get(u, 1)))
        elif r in ("layer", "layers") and p[r] is None and f is not None:
            p[r] = int(f)
        elif r == "file" and not file_exact:
            exact = "task_name" in eid   # Bambu: the job name, not the gcode path
            if exact or not p["file"]:
                p["file"], file_exact = ("" if v in ("unknown", "unavailable", "none") else v), exact
        elif r == "status" and not status_exact:
            exact = "print_status" in eid   # Bambu: prefer it over current_stage
            if exact or not p["status"]:
                p["status"], status_exact = v, exact
    return p


def _hm(m: int) -> str:
    return "%dh %02dm" % (m // 60, m % 60) if m >= 60 else "%dm" % m


def _temp(cur, tgt) -> str:
    if cur is None:
        return ""
    return "%.0f/%.0f°" % (cur, tgt) if tgt else "%.0f°" % cur


def printer_message(p: Optional[dict], st: str = ST_OK) -> dict:
    """The `printer` message: formatted strings only, the knob just lays them out."""
    msg: dict = {"t": "printer", "st": st}
    if st != ST_OK or p is None:
        return msg
    if not p["found"]:
        msg["st"] = "nodev"
        return msg
    label = state_label(p["status"])
    low = (p["status"] or "").lower()
    busy = any(w in low for w in ("run", "print", "prepare", "heat", "pause"))
    paused = "pause" in low
    file = p["file"].rsplit("/", 1)[-1]
    for ext in (".gcode", ".3mf"):
        if file.endswith(ext):
            file = file[:-len(ext)]
    can = []
    b = p["btn"]
    if busy and paused and b.get("resume", ("", False))[1]:
        can.append("resume")
    if busy and not paused and b.get("pause", ("", False))[1]:
        can.append("pause")
    if busy and b.get("stop", ("", False))[1]:
        can.append("stop")
    msg.update(state=label, name=clip(file if busy and file else p["name"] or "Printer", 40), busy=busy,
               pct=int(max(0, min(100, round(p["pct"])))) if p["pct"] is not None else -1,
               eta=(_hm(p["eta"]) + " left") if busy and p["eta"] is not None else "",
               nozzle=_temp(p["nozzle"], p["nozzle_t"]), bed=_temp(p["bed"], p["bed_t"]),
               layer=("%d/%d" % (p["layer"], p["layers"]) if p["layers"] else str(p["layer"])) if p["layer"] is not None else "",
               can=can)
    return msg


# ---------------------------------------------------------------- the port

class HAPort:
    """Owned by the daemon. `send(msg)` pushes to the knob, `run(fn, *a)` runs blocking work in a thread."""

    def __init__(self, cfg: dict, send: Callable[[dict], None], run: Callable, client_factory=Client):
        self.send, self.run, self._client_factory = send, run, client_factory
        self._apply_cfg(cfg)
        self.page: Optional[str] = None
        self.states: dict[str, dict] = {}      # raw state of the configured entities
        self.printer: Optional[dict] = None
        self.st = ST_NOCONF
        self._task: Optional[asyncio.Task] = None
        self._hold: dict[str, float] = {}
        self._pending: dict[str, asyncio.Task] = {}
        self._pending_delta: dict[str, int] = {}
        self._last_sig = ""

    def _apply_cfg(self, cfg: dict) -> None:
        self.cfg = cfg.get("ha") if isinstance(cfg.get("ha"), dict) else {}
        self.entities = clean_entities(self.cfg.get("entities"))
        self.by_label = not self.entities          # no list: discover the entities by HA label
        self.label = str(self.cfg.get("label") or DEFAULT_LABEL)
        self._label_at = 0.0
        pr = self.cfg.get("printer") if isinstance(self.cfg.get("printer"), dict) else {}
        self.printer_on = bool(pr.get("enabled", False))
        self.printer_label = str(pr.get("label") or DEFAULT_PRINTER_LABEL)
        self.printer_ids = [str(i) for i in pr.get("entities", []) if isinstance(i, str)][:20]
        self.poll_s = max(1.0, float(self.cfg.get("poll_s", 3) or 3))

    def reconfigure(self, cfg: dict) -> None:
        """Applies a changed config.json without a restart (call on the daemon loop)."""
        self._apply_cfg(cfg)
        self._last_sig = ""
        if self.page and self.page not in self._pages():
            self.page = None
        if self.page:
            self._push()

    # -- config / client
    def _client(self) -> Optional[Client]:
        url = str(self.cfg.get("url") or "").strip()
        token = secrets.get(TOKEN_NAME)
        return self._client_factory(url, token) if url and token else None

    def status(self) -> dict:
        return {"url": bool(self.cfg.get("url")), "token": secrets.get(TOKEN_NAME) is not None, "state": self.st,
                "entities": len(self.entities), "printer": self.printer_on, "page": self.page}

    # -- page visibility drives the polling
    def page_changed(self, name: Optional[str]) -> None:
        was = self.page
        self.page = name if name in self._pages() else None
        if self.page and self.page != was:
            self._last_sig = ""
            self._push()   # at once, from the cache (the empty/offline text shows without waiting)
        if self.page and (self._task is None or self._task.done()):
            self._task = asyncio.ensure_future(self._loop())

    def _pages(self) -> tuple:
        return ("ha", "printer") if self.printer_on else ("ha",)

    def stop(self) -> None:
        self.page = None
        if self._task:
            self._task.cancel()

    async def _loop(self) -> None:
        while self.page:
            try:
                await self.run(self._poll_blocking, self.page)
            except Exception:
                log.exception("ha poll failed")
                self.st = ST_ERROR
            self._push()
            await asyncio.sleep(self.poll_s)

    # -- blocking work (executor)
    def _poll_blocking(self, page: str) -> None:
        c = self._client()
        if c is None:
            self.st = ST_NOCONF
            return
        try:
            if page == "printer":
                self.printer = parse_printer(c.template(printer_template(self.printer_label, self.printer_ids)) or {})
            else:
                now = time.monotonic()
                if self.by_label and now - self._label_at > LABEL_REFRESH_S:
                    ids = c.template("{{ label_entities(" + json.dumps(self.label) + ") | tojson }}") or []
                    self.entities = clean_entities(sorted(i for i in ids if isinstance(i, str)))
                    self._label_at = now
                for s in (c.template(states_template([e["id"] for e in self.entities])) or []) if self.entities else []:
                    if isinstance(s, dict) and s.get("id"):
                        old = self.states.get(s["id"])
                        if old is not None and now < self._hold.get(s["id"], 0):
                            s["temp"] = old.get("temp")   # keep the knob's pending target until HA catches up
                        self.states[s["id"]] = s
            self.st = ST_OK
        except HAError as e:
            self.st = e.st
            log.warning("HA %s: %s", e.st, e)

    def _call_blocking(self, domain: str, service: str, data: dict) -> None:
        c = self._client()
        if c is None:
            return
        try:
            c.call(domain, service, data)
        except HAError as e:
            self.st = e.st
            log.warning("HA %s.%s failed: %s", domain, service, e)

    # -- messages to the knob
    def ha_message(self) -> dict:
        if self.st == ST_NOCONF:
            return {"t": "ha", "st": self.st, "items": []}
        if self.st != ST_OK:   # unreachable: every row shows as unavailable, not stale values
            return {"t": "ha", "st": self.st, "items": build_items(self.entities, [], self.st)}
        return {"t": "ha", "st": self.st, "items": build_items(self.entities, list(self.states.values()))}

    def _push(self) -> None:
        if self.page == "printer":
            msg = printer_message(self.printer, self.st)
        else:
            msg = self.ha_message()
        sig = json.dumps(msg, sort_keys=True)
        if sig != self._last_sig:
            self._last_sig = sig
            self.send(msg)

    # -- knob actions
    def handle_btn(self, m: dict) -> None:
        bid = str(m.get("id", ""))
        if m.get("page") == "printer" and bid.startswith("p:"):
            self._printer_action(bid[2:])
        elif m.get("page") == "ha" and bid.startswith("t:"):
            self._toggle(bid[2:])
        elif m.get("page") == "ha" and bid.startswith("c:"):
            eid, _, d = bid[2:].rpartition(":")
            try:
                self._climate(eid, int(d))
            except ValueError:
                log.warning("bad climate id %r", bid)
        else:
            log.warning("ha: no action for %r on %r", bid, m.get("page"))

    def _known(self, eid: str) -> Optional[dict]:
        return next((e for e in self.entities if e["id"] == eid), None)   # only configured entities can be driven

    def _toggle(self, eid: str) -> None:
        ent = self._known(eid)
        if not ent or ent["kind"] == "sensor":
            return
        st = self.states.get(eid)
        is_on = bool(st) and st.get("state") not in ("off", "unavailable", "unknown")
        dom, svc = service_for(eid, is_on)
        if st and svc in ("toggle", "turn_on", "turn_off") and dom != "scene":   # optimistic, the next poll confirms
            st["state"] = "off" if is_on else "on"
        self._hold[eid] = time.monotonic() + 1.0
        self._push()
        asyncio.ensure_future(self.run(self._call_blocking, dom, svc, {"entity_id": eid}))

    def _climate(self, eid: str, delta: int) -> None:
        ent = self._known(eid)
        st = self.states.get(eid)
        if not ent or ent["kind"] != "climate" or not st:
            return
        new = climate_target(st, delta)
        if new is None:
            return
        st["temp"] = new
        self._hold[eid] = time.monotonic() + HOLD_S
        self._push()
        if eid in self._pending:
            self._pending[eid].cancel()
        self._pending[eid] = asyncio.ensure_future(self._send_climate(eid))

    async def _send_climate(self, eid: str) -> None:   # debounced: a fast spin makes one service call
        await asyncio.sleep(CLIMATE_DEBOUNCE_S)
        self._pending.pop(eid, None)
        t = self.states.get(eid, {}).get("temp")
        if t is not None:
            await self.run(self._call_blocking, "climate", "set_temperature", {"entity_id": eid, "temperature": t})

    def _printer_action(self, act: str) -> None:
        if act not in ("pause", "resume", "stop") or not self.printer:
            return
        eid, avail = self.printer["btn"].get(act, ("", False))
        if not eid or not avail:
            return
        log.info("printer: %s", act)
        asyncio.ensure_future(self.run(self._call_blocking, eid.split(".")[0], "press", {"entity_id": eid}))
        self.printer["status"] = {"pause": "pause", "resume": "running", "stop": "cancel"}[act]   # optimistic
        self._push()
