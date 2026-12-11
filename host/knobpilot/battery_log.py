"""Battery history (#19): knob + peripheral samples in ~/.knobpilot/battery.jsonl and a drain report.

The knob only measures its cell on the battery (on the cable the rail reads ~4.7 V), so a discharge is a run of
samples with ext=0. Each step between two such samples charges its percent drop and its time to the page the knob
showed and the link it used: summed over days that says where the cell goes.
"""
from __future__ import annotations

import json
import time
from collections import defaultdict
from pathlib import Path
from typing import Optional

from . import paths

LOG_FILE = paths.HOME / "battery.jsonl"
KEEP_S = 90 * 86400        # history kept
MIN_GAP_S = 60             # knob samples closer than this are dropped unless something changed
MAX_STEP_S = 15 * 60       # a longer hole (daemon off, knob asleep) ends a discharge run


class BatteryLog:
    def __init__(self, path: Path = LOG_FILE) -> None:
        self.path = path
        self._last_knob: Optional[dict] = None
        self._dev_pct: dict[str, tuple[int, bool]] = {}
        self._prune()

    def _append(self, rec: dict) -> None:
        try:
            self.path.parent.mkdir(mode=0o700, exist_ok=True)
            with open(self.path, "a") as f:
                f.write(json.dumps(rec, separators=(",", ":")) + "\n")
        except OSError:
            pass

    def _prune(self) -> None:
        recs = load(self.path)
        cut = time.time() - KEEP_S
        if recs and recs[0].get("ts", 0) < cut:
            try:
                self.path.write_text("".join(json.dumps(r, separators=(",", ":")) + "\n" for r in recs if r.get("ts", 0) >= cut))
            except OSError:
                pass

    def knob(self, m: dict, page: str = "", now: Optional[float] = None) -> None:
        """One `bat` message from the knob (every 30 s and on change)."""
        now = now or time.time()
        if "pct" not in m or "ext" not in m:
            return
        rec = {"ts": round(now), "k": "knob", "pct": int(m["pct"]), "mv": int(m.get("mv") or 0), "ext": int(bool(m["ext"])),
               "link": str(m.get("link") or ""), "page": page}
        last = self._last_knob
        if last and now - last["ts"] < MIN_GAP_S and (last["pct"], last["ext"], last["page"]) == (rec["pct"], rec["ext"], page):
            return
        self._last_knob = rec
        self._append(rec)

    def devices(self, devs: list, now: Optional[float] = None) -> None:
        """Peripheral batteries (the 60 s poll): only a changed percent or charge flag is stored."""
        now = now or time.time()
        for d in devs:
            n, p, chg = d.get("n"), d.get("p"), bool(d.get("chg"))
            if not n or not isinstance(p, int) or self._dev_pct.get(n) == (p, chg):
                continue
            self._dev_pct[n] = (p, chg)
            self._append({"ts": round(now), "k": "dev", "n": n, "pct": p, "chg": int(chg)})


def load(path: Path = LOG_FILE) -> list:
    recs = []
    try:
        for line in path.read_text().splitlines():
            try:
                recs.append(json.loads(line))
            except ValueError:
                pass
    except OSError:
        pass
    return recs


def _steps(samples: list, key):
    """Yield (prev, cur, dt) for consecutive samples that belong to one discharge run."""
    for a, b in zip(samples, samples[1:]):
        dt = b["ts"] - a["ts"]
        if 0 < dt <= MAX_STEP_S and key(a) and key(b):
            yield a, b, dt


def report(recs: list, days: float = 7, now: Optional[float] = None) -> dict:
    now = now or time.time()
    since = now - days * 86400
    knob = sorted((r for r in recs if r.get("k") == "knob" and r["ts"] >= since), key=lambda r: r["ts"])
    out: dict = {"days": days, "knob": None, "pages": [], "links": [], "devices": []}
    if knob:
        secs = drop = 0.0
        by_page: dict = defaultdict(lambda: [0.0, 0.0])
        by_link: dict = defaultdict(lambda: [0.0, 0.0])
        for a, b, dt in _steps(knob, lambda r: not r["ext"] and r["pct"] >= 0):
            d = max(a["pct"] - b["pct"], 0)
            secs += dt
            drop += d
            for tab, k in ((by_page, a.get("page") or "?"), (by_link, a.get("link") or "?")):
                tab[k][0] += dt
                tab[k][1] += d
        charges = sum(1 for a, b in zip(knob, knob[1:]) if not a["ext"] and b["ext"])
        last = knob[-1]
        rate = drop / (secs / 3600) if secs >= 1800 and drop > 0 else None
        # Current run: back from the newest sample while on the battery.
        run = []
        for r in reversed(knob):
            if r["ext"]:
                break
            run.append(r)
        out["knob"] = {"pct": last["pct"], "ext": bool(last["ext"]), "battery_h": secs / 3600, "drop": drop, "rate": rate,
                       "left_h": last["pct"] / rate if rate and not last["ext"] and last["pct"] >= 0 else None,
                       "plugged_in": charges, "run_h": (run[0]["ts"] - run[-1]["ts"]) / 3600 if len(run) > 1 else 0.0,
                       "run_drop": (run[-1]["pct"] - run[0]["pct"]) if len(run) > 1 else 0}
        def rows(tab):
            r = [{"name": k, "hours": v[0] / 3600, "drop": v[1], "rate": v[1] / (v[0] / 3600) if v[0] >= 600 else None,
                  "share": v[1] / drop if drop else 0.0} for k, v in tab.items() if v[0] > 0]
            return sorted(r, key=lambda x: (-x["drop"], -x["hours"]))
        out["pages"], out["links"] = rows(by_page), rows(by_link)
    devs: dict = defaultdict(list)
    for r in recs:
        if r.get("k") == "dev" and r["ts"] >= since:
            devs[r["n"]].append(r)
    for n, s in devs.items():
        s.sort(key=lambda r: r["ts"])
        # A device reports only when its percent changes, so steps may be long: allow up to a day.
        secs = drop = 0.0
        for a, b in zip(s, s[1:]):
            dt = b["ts"] - a["ts"]
            if 0 < dt <= 86400 and not a["chg"] and not b["chg"]:
                secs += dt
                drop += max(a["pct"] - b["pct"], 0)
        rate = drop / (secs / 3600) if secs >= 3600 and drop > 0 else None
        out["devices"].append({"name": n, "pct": s[-1]["pct"], "chg": bool(s[-1]["chg"]), "rate": rate,
                                "left_h": s[-1]["pct"] / rate if rate and not s[-1]["chg"] else None})
    out["devices"].sort(key=lambda d: (d["left_h"] is None, d["left_h"] or 0, d["pct"]))
    return out


def _dur(h: Optional[float]) -> str:
    if h is None:
        return "?"
    if h < 1:
        return f"{round(h * 60)} min"
    if h < 48:
        return f"{h:.1f} h"
    return f"{h / 24:.1f} d"


def format_report(r: dict) -> str:
    lines = [f"Battery report, last {r['days']:g} days"]
    k = r["knob"]
    if not k:
        lines.append("Knob: no samples yet (the daemon records them while the knob is connected).")
    else:
        lines.append("")
        lines.append(f"Knob: {'on the cable / charger' if k['ext'] else str(k['pct']) + '%'}"
                     + (f", about {_dur(k['left_h'])} left at the recent rate" if k["left_h"] else ""))
        lines.append(f"  on battery {_dur(k['battery_h'])}, used {k['drop']:.0f}%"
                     + (f" ({k['rate']:.1f} %/h)" if k["rate"] else " (too little data for a rate)")
                     + f", plugged in {k['plugged_in']}x")
        if k["run_h"] and not k["ext"]:
            lines.append(f"  this run: {_dur(k['run_h'])} on battery, {k['run_drop']}%")
        for title, rows in (("Where it goes (by page shown)", r["pages"]), ("By link", r["links"])):
            if rows:
                lines.append("")
                lines.append(title + ":")
                for x in rows[:8]:
                    rate = f"{x['rate']:.1f} %/h" if x["rate"] else "-"
                    lines.append(f"  {x['name']:<10} {x['share'] * 100:3.0f}% of use  {_dur(x['hours']):>8} on battery  {rate}")
    if r["devices"]:
        lines.append("")
        lines.append("Devices:")
        for d in r["devices"]:
            state = "charging" if d["chg"] else (f"~{_dur(d['left_h'])} left" if d["left_h"] else "no drain rate yet")
            lines.append(f"  {d['name'][:28]:<28} {d['pct']:>3}%  {state}" + (f"  ({d['rate']:.2f} %/h)" if d["rate"] and not d["chg"] else ""))
    return "\n".join(lines)


# ---------- Omarchy "Gadget Batteries" plugin (#19) ----------
# The plugin merges ~/.cache/omarchy-accessories/external.json (a JSON array, watched). The knob is one more gadget.
EXTERNAL = Path.home() / ".cache" / "omarchy-accessories" / "external.json"
EXTERNAL_ID = "knobpilot"
EXTERNAL_TTL = 150   # s: the knob reports every 30 s; later it shows as offline


def last_known_pct(recs: list) -> int:
    """Newest knob percent measured on the battery (the cable hides it), -1 if never."""
    for r in reversed(recs):
        if r.get("k") == "knob" and not r.get("ext") and r.get("pct", -1) >= 0:
            return int(r["pct"])
    return -1


def write_external(m: dict, last_pct: int, path: Path = EXTERNAL, now: Optional[float] = None) -> bool:
    """Put the knob into the plugin's external file, keeping other writers' entries. False when there is no percent."""
    pct = int(m.get("pct", -1))
    if pct < 0:
        pct = last_pct   # on the cable: the last percent measured on the battery
    if pct < 0:
        return False
    entry = {"id": EXTERNAL_ID, "name": "KnobPilot", "kind": "tablet", "pct": pct, "charging": bool(m.get("ext")),
             "ts": round(now or time.time()), "ttl": EXTERNAL_TTL}
    try:
        try:
            cur = json.loads(path.read_text())
            cur = [e for e in cur if isinstance(e, dict) and e.get("id") != EXTERNAL_ID] if isinstance(cur, list) else []
        except (OSError, ValueError):
            cur = []
        path.parent.mkdir(parents=True, exist_ok=True)
        tmp = path.with_suffix(".tmp")
        tmp.write_text(json.dumps(cur + [entry]))
        tmp.replace(path)
        return True
    except OSError:
        return False
