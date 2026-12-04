"""Discover running Claude Code sessions from the process table and focus their terminal.

No hooks needed: a session is a `claude` process. For each one we read its cwd, tty, the
.app bundle that hosts it (walking up the process tree), and for cmux its workspace/panel
ids. Only those few CMUX_* ids are read from the process environment; nothing else is kept.
"""
from __future__ import annotations

import logging
import os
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

    @property
    def project(self) -> str:
        return os.path.basename(self.cwd.rstrip("/")) or self.cwd


def _is_claude(p: psutil.Process) -> bool:
    try:
        cmd = p.cmdline()
        if not cmd:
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
            if p.pid in self._static or _is_claude(p):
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
_title_cache: dict[str, tuple[int, str]] = {}   # transcript path -> (size, title)
_path_cache: dict[str, str] = {}                # session id -> transcript path


def _find_title(path: str, size: int) -> str:
    """Latest custom-title (/rename) or ai-title in a transcript. Reads the tail first; the file
    can be tens of MB, so the full scan only runs when the tail has neither."""
    import json

    def scan(data: bytes) -> tuple[str, str]:
        custom = ai = ""
        for line in data.splitlines():
            if b'"custom-title"' not in line and b'"ai-title"' not in line:
                continue
            try:
                d = json.loads(line)
            except ValueError:
                continue
            if d.get("type") == "custom-title":
                custom = d.get("customTitle") or d.get("title") or custom
            elif d.get("type") == "ai-title":
                ai = d.get("aiTitle") or ai
        return custom, ai

    with open(path, "rb") as f:
        f.seek(max(0, size - 512 * 1024))
        custom, ai = scan(f.read())
        if not (custom or ai) and size > 512 * 1024:
            f.seek(0)
            custom, ai = scan(f.read())
    return custom or ai


def claude_meta(pid: int) -> dict:
    """{"title", "status"} from ~/.claude/sessions/<pid>.json and the session transcript."""
    import glob
    import json

    try:
        with open(os.path.join(CLAUDE_DIR, "sessions", f"{pid}.json")) as f:
            info = json.load(f)
    except (OSError, ValueError):
        return {}
    out = {"status": info.get("status", "")}
    sid = info.get("sessionId", "")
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
                _title_cache[path] = cached = (size, _find_title(path, size))
            out["title"] = cached[1]
        except OSError:
            pass
    return out
