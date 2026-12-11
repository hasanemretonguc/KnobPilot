"""Power analysis (#20): samples from the knob's `pwr` sampler in ~/.knobpilot/power.jsonl and a report per mark.

`knobpilot power on` makes the knob send one `pwr` message every few seconds (CPU load per core, busiest tasks,
frames/touch reads/knob ticks per second, bytes, screen state, cell voltage). `knobpilot power mark "label"` drops a
marker in the log so two set-ups (say "backlight 60" and "backlight 30") can be compared with `power report`.
"""
from __future__ import annotations

import json
import time
from collections import defaultdict
from pathlib import Path
from typing import Optional

from . import paths

LOG_FILE = paths.HOME / "power.jsonl"
KEEP_S = 14 * 86400


def _append(rec: dict, path: Path = LOG_FILE) -> None:
    try:
        path.parent.mkdir(mode=0o700, exist_ok=True)
        with open(path, "a") as f:
            f.write(json.dumps(rec, separators=(",", ":")) + "\n")
    except OSError:
        pass


def sample(m: dict, now: Optional[float] = None, path: Path = LOG_FILE) -> dict:
    rec = {k: v for k, v in m.items() if k != "t"}
    rec["k"] = "pwr"
    rec["ts"] = round(now or time.time(), 1)
    _append(rec, path)
    return rec


def mark(label: str, now: Optional[float] = None, path: Path = LOG_FILE) -> None:
    _append({"k": "mark", "ts": round(now or time.time(), 1), "label": label}, path)


def load(path: Path = LOG_FILE) -> list:
    recs = []
    cut = time.time() - KEEP_S
    try:
        for line in path.read_text().splitlines():
            try:
                r = json.loads(line)
            except ValueError:
                continue
            if r.get("ts", 0) >= cut:
                recs.append(r)
    except OSError:
        pass
    return recs


def _slope_mv_per_h(pts: list) -> Optional[float]:
    """Least-squares slope of the cell voltage (mV per hour) over (ts, mv) points taken on the battery."""
    if len(pts) < 6 or pts[-1][0] - pts[0][0] < 600:
        return None
    n = len(pts)
    mx = sum(p[0] for p in pts) / n
    my = sum(p[1] for p in pts) / n
    den = sum((p[0] - mx) ** 2 for p in pts)
    return sum((p[0] - mx) * (p[1] - my) for p in pts) / den * 3600 if den else None


def report(recs: list, since: float = 0.0) -> list:
    """One group per mark (samples before the first mark are 'start'), oldest first."""
    groups: list = []
    cur = {"label": "start", "ts": 0.0, "s": []}
    for r in sorted(recs, key=lambda r: r["ts"]):
        if r.get("ts", 0) < since:
            continue
        if r["k"] == "mark":
            if cur["s"]:
                groups.append(cur)
            cur = {"label": r.get("label", "?"), "ts": r["ts"], "s": []}
        elif r["k"] == "pwr":
            cur["s"].append(r)
    if cur["s"]:
        groups.append(cur)
    out = []
    for g in groups:
        s = g["s"]
        n = len(s)

        def avg(key):
            v = [x[key] for x in s if isinstance(x.get(key), (int, float))]
            return sum(v) / len(v) if v else 0.0

        screens: dict = defaultdict(float)
        tasks: dict = defaultdict(float)
        pages: dict = defaultdict(float)
        for x in s:
            w = x.get("dt", 0) / 1000.0
            screens[x.get("scr", "?")] += w
            pages[x.get("page", "?")] += w
            for name, pm in x.get("top", []):
                if name:
                    tasks[name] += pm / 10.0 / n
        total = sum(screens.values()) or 1.0
        bat = [(x["ts"], x["avg"]) for x in s if not x.get("ext") and x.get("avg")]
        out.append({
            "label": g["label"], "samples": n, "seconds": round(total),
            "mhz": round(avg("mhz")), "cpu0": avg("c0") / 10, "cpu1": avg("c1") / 10,
            "fps": avg("fps"), "touch": avg("touch"), "knob": avg("knob"), "tx": avg("txb"), "rx": avg("rxb"),
            "rxm": avg("rxm"), "mv": avg("mv"), "backlight": avg("bl"),
            "screens": {k: v / total for k, v in screens.items()},
            "pages": {k: v / total for k, v in pages.items()},
            "tasks": sorted(tasks.items(), key=lambda kv: -kv[1])[:5],
            "mv_per_h": _slope_mv_per_h(bat), "on_battery": len(bat) > 0,
        })
    return out


def format_report(groups: list) -> str:
    if not groups:
        return "No power samples yet. Run `knobpilot power on`, use the knob, then `knobpilot power report`."
    lines = []
    for g in groups:
        scr = ", ".join(f"{k} {v * 100:.0f}%" for k, v in sorted(g["screens"].items(), key=lambda kv: -kv[1]))
        lines.append(f"== {g['label']}  ({g['samples']} samples, {g['seconds']} s)")
        lines.append(f"  cpu      core0 {g['cpu0']:5.1f}%  core1 {g['cpu1']:5.1f}%   at {g['mhz']} MHz")
        lines.append(f"  screen   {scr}   backlight avg {g['backlight']:.0f}%")
        lines.append(f"  activity frames {g['fps']:.1f}/s   touch reads {g['touch']:.1f}/s   knob ticks {g['knob']:.0f}/s")
        lines.append(f"  link     tx {g['tx']:.0f} B/s   rx {g['rx']:.0f} B/s ({g['rxm']:.1f} msg/s)")
        if g["tasks"]:
            lines.append("  busiest  " + ", ".join(f"{n} {p:.1f}%" for n, p in g["tasks"]))
        if g["mv_per_h"] is not None:
            lines.append(f"  cell     {g['mv']:.0f} mV, falling {-g['mv_per_h']:.0f} mV/h" if g["mv_per_h"] < 0
                         else f"  cell     {g['mv']:.0f} mV, flat/rising ({g['mv_per_h']:+.0f} mV/h: need a longer run)")
        elif not g["on_battery"]:
            lines.append("  cell     on the cable: the cell cannot be measured (unplug the cable and run 10+ min)")
        lines.append("")
    return "\n".join(lines).rstrip()


def format_live(x: dict) -> str:
    top = " ".join(f"{n}:{p / 10:.0f}%" for n, p in x.get("top", []) if n)
    return (f"{time.strftime('%H:%M:%S', time.localtime(x['ts']))} {x.get('scr', '?'):<4} {x.get('page', ''):<7} "
            f"cpu {x.get('c0', 0) / 10:4.0f}/{x.get('c1', 0) / 10:<4.0f}% {x.get('mhz', 0)}MHz  "
            f"fps {x.get('fps', 0):4.1f}  touch {x.get('touch', 0):4.1f}  knob {x.get('knob', 0):3.0f}  "
            f"tx {x.get('txb', 0):5.0f} rx {x.get('rxb', 0):5.0f} B/s  {x.get('avg', 0)} mV{' ext' if x.get('ext') else ''}  {top}")
