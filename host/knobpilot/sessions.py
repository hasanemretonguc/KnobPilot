"""Discover running Claude Code sessions from the process table and focus their terminal.

No hooks needed: a session is a `claude` process. For each one we read its cwd, tty, the
.app bundle that hosts it (walking up the process tree), and for cmux its workspace/panel
ids. Only those few CMUX_* ids are read from the process environment; nothing else is kept.
"""
from __future__ import annotations

import logging
import os
import re
import subprocess
import sys
import time
from dataclasses import dataclass, field
from typing import Optional

import psutil

log = logging.getLogger("sessions")
IS_LINUX = sys.platform.startswith("linux")

CMUX_CLI = "/Applications/cmux.app/Contents/Resources/bin/cmux"
_ENV_KEYS = ("CMUX_WORKSPACE_ID", "CMUX_PANEL_ID", "CMUX_SURFACE_ID", "CMUX_SOCKET_PATH")


@dataclass
class Session:
    pid: int
    cwd: str
    tty: Optional[str]
    app_path: Optional[str]
    app_name: str
    cmux: dict = field(default_factory=dict)
    started: float = 0.0
    cpu: float = 0.0
    win_pid: int = 0   # Linux: pid that owns the Hyprland window hosting this session
    kind: str = "claude"   # "claude" | "agy" (Antigravity CLI)

    @property
    def project(self) -> str:
        return os.path.basename(self.cwd.rstrip("/")) or self.cwd


def _is_claude(p: psutil.Process) -> bool:
    try:
        cmd = p.cmdline()
        if not cmd:
            return False
        # Desktop-app / print-mode / SDK runs have no controlling terminal: nothing to focus, not a
        # session the user can open.
        if not p.terminal():
            return False
        # The claude binary also runs its bundled tools (ugrep, rg…) under their own argv[0]:
        # only argv[0] == claude is a session.
        if os.path.basename(cmd[0]) == "claude":
            return True
        # npm install: `node …/@anthropic-ai/claude-code/cli.js` (process name is node).
        return (os.path.basename(cmd[0]) in ("node", "bun") and len(cmd) > 1
                and ("@anthropic-ai/claude-code" in cmd[1] or os.path.basename(cmd[1]) == "claude"))
    except (psutil.Error, OSError):
        return False


def _is_agy(p: psutil.Process) -> bool:
    """An interactive Antigravity CLI (`agy` / `antigravity`). Its language server and print-mode runs
    have no terminal, and a child of another agy is a helper, so neither counts as a session."""
    try:
        cmd = p.cmdline()
        if not cmd or os.path.basename(cmd[0]) not in ("agy", "antigravity"):
            return False
        if "antigravity-cli" not in (p.exe() or "") and "antigravity-cli" not in cmd[0]:
            return False
        if not p.terminal():
            return False
        parent = p.parent()
        return not (parent and parent.pid != 1 and _is_agy_name(parent))
    except (psutil.Error, OSError):
        return False


def _is_agy_name(p: psutil.Process) -> bool:
    try:
        return os.path.basename((p.cmdline() or [""])[0]) in ("agy", "antigravity")
    except (psutil.Error, OSError):
        return False


def _host_app(p: psutil.Process) -> Optional[str]:
    try:
        for parent in p.parents():
            try:
                exe = parent.exe() or ""
            except (psutil.Error, OSError):
                continue
            if ".app/" in exe:
                return exe[: exe.index(".app/") + 4]
    except (psutil.Error, OSError):
        pass
    return None


def _hypr_window(p: psutil.Process) -> tuple[int, str]:
    """Nearest ancestor that owns a Hyprland window -> (pid, window class)."""
    from .linux import hypr_clients

    wins = {c.get("pid"): c.get("class") or c.get("initialClass") or "" for c in hypr_clients()}
    try:
        for parent in p.parents():
            if parent.pid in wins:
                return parent.pid, wins[parent.pid]
    except (psutil.Error, OSError):
        pass
    return 0, ""


class SessionTracker:
    def __init__(self) -> None:
        self._procs: dict[int, psutil.Process] = {}
        self._static: dict[int, Session] = {}

    def scan(self) -> list[Session]:
        seen = set()
        for p in psutil.process_iter():
            if p.pid in self._static or _is_claude(p) or _is_agy(p):
                seen.add(p.pid)
        for pid in list(self._static):
            if pid not in seen:
                self._static.pop(pid, None)
                self._procs.pop(pid, None)
        out = []
        for pid in sorted(seen):
            try:
                proc = self._procs.get(pid) or psutil.Process(pid)
                if not proc.is_running():
                    continue
                if pid not in self._static:
                    proc.cpu_percent(None)  # prime
                    self._procs[pid] = proc
                    app = None if IS_LINUX else _host_app(proc)
                    win_pid, win_class = _hypr_window(proc) if IS_LINUX else (0, "")
                    env = {}
                    try:
                        full = proc.environ()
                        env = {k: full[k] for k in _ENV_KEYS if full.get(k)}
                    except (psutil.Error, OSError):
                        pass
                    self._static[pid] = Session(
                        pid=pid, cwd=proc.cwd(), tty=proc.terminal(), app_path=app,
                        app_name=(os.path.basename(app)[:-4] if app else
                                  (win_class.split(".")[-1].capitalize() if win_class else "Terminal")),
                        cmux=env, started=proc.create_time(), win_pid=win_pid,
                        kind="claude" if _is_claude(proc) else "agy",
                    )
                s = self._static[pid]
                s.cpu = proc.cpu_percent(None)
                out.append(s)
            except (psutil.Error, OSError):
                continue
        return sorted(out, key=lambda s: s.started)

    def get(self, pid: int) -> Optional[Session]:
        return self._static.get(pid)


def focus(s: Session) -> None:
    """Bring the terminal tab that runs this session to the front."""
    if IS_LINUX:
        from .linux import focus_pid

        if not s.win_pid:   # window was not mapped yet at first scan (or the terminal moved): look again
            try:
                s.win_pid = _hypr_window(psutil.Process(s.pid))[0]
            except (psutil.Error, OSError):
                pass
        if not (s.win_pid and focus_pid(s.win_pid)):
            log.info("no Hyprland window found for session %s", s.pid)
        return
    app = s.app_path or ""
    try:
        if "cmux.app" in app and s.cmux.get("CMUX_WORKSPACE_ID"):
            env = dict(os.environ)
            if s.cmux.get("CMUX_SOCKET_PATH"):
                env["CMUX_SOCKET_PATH"] = s.cmux["CMUX_SOCKET_PATH"]
            subprocess.run([CMUX_CLI, "select-workspace", "--workspace", s.cmux["CMUX_WORKSPACE_ID"]],
                           env=env, capture_output=True, timeout=3)
            panel = s.cmux.get("CMUX_PANEL_ID") or s.cmux.get("CMUX_SURFACE_ID")
            if panel:
                subprocess.run([CMUX_CLI, "focus-panel", "--panel", panel, "--workspace", s.cmux["CMUX_WORKSPACE_ID"]],
                               env=env, capture_output=True, timeout=3)
        elif app.endswith("Terminal.app") and s.tty:
            _osascript(f'''
tell application "Terminal"
    repeat with w in windows
        repeat with t in tabs of w
            if tty of t is "{s.tty}" then
                set selected of t to true
                set index of w to 1
            end if
        end repeat
    end repeat
end tell''')
        elif app.endswith("iTerm.app") and s.tty:
            _osascript(f'''
tell application "iTerm"
    repeat with w in windows
        repeat with t in tabs of w
            repeat with ss in sessions of t
                if tty of ss is "{s.tty}" then
                    select w
                    select t
                    select ss
                end if
            end repeat
        end repeat
    end repeat
end tell''')
        if app:
            subprocess.run(["open", "-a", app], capture_output=True, timeout=3)
    except (subprocess.TimeoutExpired, OSError) as e:
        log.warning("focus failed for %s: %s", s.pid, e)


def _osascript(script: str) -> None:
    subprocess.run(["osascript", "-e", script], capture_output=True, timeout=3)


def ago(ts: float) -> str:
    m = int((time.time() - ts) / 60)
    return f"{m}m" if m < 60 else f"{m // 60}h{m % 60:02d}"


# ---------- Claude Code's own session metadata ----------
CLAUDE_DIR = os.path.expanduser("~/.claude")
_title_cache: dict[str, tuple[int, dict]] = {}  # transcript path -> (size, {"title", "ctx"})
_path_cache: dict[str, str] = {}                # session id -> transcript path


def context_window(model: str, used: int) -> int:
    """Denominator matching Claude Code's own context %: on 1M-window models (Claude 5, [1m]) it
    reports against ~400K usable tokens (285K showed as 71%); older models use 200K."""
    m = model.lower()
    if "[1m]" in m or re.search(r"claude-[a-z]+-5", m) or used > 200_000:
        return 400_000
    return 200_000


def _scan_transcript(path: str, size: int) -> dict:
    """Latest title (custom-title from /rename, else ai-title) and the main thread's last context use.
    Reads the tail first; transcripts reach tens of MB, so a full scan only runs when the tail has
    no title."""
    import json

    def scan(data: bytes) -> dict:
        out = {}
        for line in data.splitlines():
            if b'"custom-title"' in line or b'"ai-title"' in line:
                try:
                    d = json.loads(line)
                except ValueError:
                    continue
                if d.get("type") == "custom-title":
                    out["custom"] = d.get("customTitle") or d.get("title") or out.get("custom")
                elif d.get("type") == "ai-title":
                    out["ai"] = d.get("aiTitle") or out.get("ai")
            elif b'"type":"assistant"' in line and b'"usage"' in line:
                try:
                    d = json.loads(line)
                except ValueError:
                    continue
                if d.get("isSidechain"):
                    continue
                msg = d.get("message") or {}
                u = msg.get("usage") or {}
                used = sum(int(u.get(k) or 0) for k in ("input_tokens", "cache_creation_input_tokens", "cache_read_input_tokens"))
                if used:
                    out["ctx_tokens"], out["model"] = used, msg.get("model", "")
        return out

    with open(path, "rb") as f:
        f.seek(max(0, size - 1024 * 1024))
        out = scan(f.read())
        if not (out.get("custom") or out.get("ai")) and size > 1024 * 1024:
            f.seek(0)
            full = scan(f.read())
            out = {**full, **out}
    title = out.get("custom") or out.get("ai") or ""
    ctx = None
    if out.get("ctx_tokens"):
        ctx = min(100, round(100 * out["ctx_tokens"] / context_window(out.get("model", ""), out["ctx_tokens"])))
    return {"title": title, "ctx": ctx}


def claude_meta(pid: int) -> dict:
    """{"title", "status"} from ~/.claude/sessions/<pid>.json and the session transcript."""
    import glob
    import json

    try:
        with open(os.path.join(CLAUDE_DIR, "sessions", f"{pid}.json")) as f:
            info = json.load(f)
    except (OSError, ValueError):
        return {}
    sid = info.get("sessionId", "")
    out = {"status": info.get("status", ""), "sid": sid}
    path = _path_cache.get(sid)
    if sid and not path:
        hits = glob.glob(os.path.join(CLAUDE_DIR, "projects", "*", f"{sid}.jsonl"))
        if hits:
            path = _path_cache[sid] = hits[0]
    if path:
        try:
            size = os.path.getsize(path)
            cached = _title_cache.get(path)
            if not cached or cached[0] != size:
                _title_cache[path] = cached = (size, _scan_transcript(path, size))
            out.update(cached[1])
        except OSError:
            pass
    return out


# ---------- status line snapshots (scripts/statusline-tee.sh) ----------
STATUS_DIR = os.path.expanduser("~/.knobpilot/status")


def _pct(v) -> Optional[int]:
    try:
        return max(0, min(100, round(float(v))))
    except (TypeError, ValueError):
        return None


def context_percent(status: dict) -> Optional[int]:
    cw = status.get("context_window") or {}
    p = _pct(cw.get("used_percentage"))
    if p:   # 0/None arrive before the first response
        return p
    cur, size = cw.get("current_usage") or {}, cw.get("context_window_size") or 0
    if isinstance(cur, dict) and size:
        used = sum(int(cur.get(k) or 0) for k in ("input_tokens", "cache_creation_input_tokens", "cache_read_input_tokens"))
        return _pct(100 * used / size)
    return p


def read_status(session_id: str) -> dict:
    import json

    try:
        with open(os.path.join(STATUS_DIR, f"{session_id}.json")) as f:
            return json.load(f)
    except (OSError, ValueError):
        return {}


def plan_usage(max_age_s: float = 6 * 3600) -> dict:
    """Newest rate_limits any session reported: {"h5": %, "d7": %} (keys only when known)."""
    import glob
    import json

    files = sorted(glob.glob(os.path.join(STATUS_DIR, "*.json")), key=os.path.getmtime, reverse=True)
    for f in files[:10]:
        if time.time() - os.path.getmtime(f) > max_age_s:
            break
        try:
            with open(f) as fh:
                rl = json.load(fh).get("rate_limits") or {}
        except (OSError, ValueError):
            continue
        out = {}
        for key, name in (("h5", "five_hour"), ("d7", "seven_day")):
            p = _pct((rl.get(name) or {}).get("used_percentage"))
            if p is not None:
                out[key] = p
                try:
                    left = float((rl.get(name) or {}).get("resets_at") or 0) - time.time()
                except (TypeError, ValueError):
                    left = 0
                if left > 0:   # "r5"/"r7": time until the window resets, e.g. "2h13", "3d4h"
                    out["r" + key[1]] = _span(left)
        if out:
            return out
    return {}


# ---------- Antigravity CLI quota ----------
AGY_LOG_DIR = os.path.expanduser("~/.gemini/antigravity-cli/log")
_AGY_429 = re.compile(
    rb"^E(\d\d)(\d\d) (\d\d):(\d\d):(\d\d)\.\d+ .*Individual quota reached.*?Resets in (?:(\d+)h)?(?:(\d+)m)?(?:(\d+)s)?",
    re.M)
_agy_file_cache: dict[str, tuple[float, int, float]] = {}   # log path -> (mtime, size, latest reset_at)


def _agy_file_reset(path: str) -> float:
    """Latest quota reset time (epoch) any 429 line of this log announces; 0 if none."""
    import datetime

    try:
        st = os.stat(path)
    except OSError:
        return 0.0
    cached = _agy_file_cache.get(path)
    if cached and cached[0] == st.st_mtime and cached[1] == st.st_size:
        return cached[2]
    best = 0.0
    try:
        with open(path, "rb") as f:
            data = f.read()
        if b"Individual quota reached" in data:
            year = datetime.datetime.fromtimestamp(st.st_mtime).year
            for m in _AGY_429.finditer(data):
                mo, d, hh, mi, ss, rh, rm, rs = (int(x or 0) for x in m.groups())
                try:
                    at = datetime.datetime(year, mo, d, hh, mi, ss).timestamp()
                except ValueError:
                    continue
                if at > st.st_mtime + 86400:   # Dec log read in January etc.
                    at = datetime.datetime(year - 1, mo, d, hh, mi, ss).timestamp()
                best = max(best, at + rh * 3600 + rm * 60 + rs)
    except OSError:
        pass
    _agy_file_cache[path] = (st.st_mtime, st.st_size, best)
    return best


def _span(seconds: float) -> str:
    h = int(seconds // 3600)
    return f"{h // 24}d{h % 24}h" if h >= 24 else f"{h}h{int(seconds % 3600 // 60):02d}"


def agy_usage(now: Optional[float] = None) -> dict:
    """Antigravity exposes no usage percentage locally; the only quota fact it logs is the 429
    "Individual quota reached. Resets in XhYm" it gets once a limit is hit. While that reset is
    still in the future the limit is reached: >24h away is the weekly one (u7), else the 5-hour one
    (u5). Otherwise only the label is returned, i.e. "unknown", never a made-up percentage."""
    import glob

    now = now or time.time()
    files = sorted(glob.glob(os.path.join(AGY_LOG_DIR, "cli-*.log")), key=os.path.getmtime, reverse=True)[:60]
    reset = max((_agy_file_reset(f) for f in files), default=0.0)
    if reset > now:
        left = reset - now
        return {"u7" if left > 86400 else "u5": 100, "ul": f"Antigravity · {_span(left)}"}
    return {"ul": "Antigravity"}
