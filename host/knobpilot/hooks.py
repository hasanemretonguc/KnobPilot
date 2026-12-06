"""Claude Code hook entry point: `knobpilot hook` reads the hook JSON on stdin.

Fail-open rule: if the daemon or the knob is unavailable, times out, or the user picks
"Terminal", the hook prints nothing and exits 0, so Claude Code shows its normal prompt.
It never approves anything on its own.
"""
from __future__ import annotations

import json
import os
import socket
import sys
from typing import Optional

from .paths import SOCKET


def _request(payload: dict, wait_reply: bool, timeout: float) -> Optional[dict]:
    try:
        s = socket.socket(socket.AF_UNIX, socket.SOCK_STREAM)
        s.settimeout(0.5)
        s.connect(str(SOCKET))
        s.sendall((json.dumps(payload) + "\n").encode())
        if not wait_reply:
            s.close()
            return None
        s.settimeout(timeout)
        buf = b""
        while b"\n" not in buf:
            chunk = s.recv(4096)
            if not chunk:
                break
            buf += chunk
        s.close()
        return json.loads(buf.split(b"\n", 1)[0]) if buf else None
    except (OSError, ValueError):
        return None


def _short(text: str, n: int) -> str:
    text = " ".join(str(text).split())
    return text if len(text) <= n else text[: n - 1] + "…"


def describe_tool(tool: str, inp: dict) -> str:
    if not isinstance(inp, dict):
        return _short(inp, 300)
    if tool == "Bash":
        return _short(inp.get("command", ""), 300)
    if tool in ("Edit", "Write", "Read", "NotebookEdit", "MultiEdit"):
        path = inp.get("file_path") or inp.get("notebook_path") or ""
        return _short(os.path.basename(path) + "  ·  " + os.path.dirname(path), 300)
    if tool == "WebFetch":
        return _short(inp.get("url", ""), 300)
    if tool == "WebSearch":
        return _short(inp.get("query", ""), 300)
    for key in ("command", "file_path", "path", "url", "query", "pattern", "prompt", "description"):
        if key in inp:
            return _short(inp[key], 300)
    return _short(json.dumps(inp, ensure_ascii=False), 300)


def _tool_title(tool: str) -> str:
    # mcp__server__tool -> server · tool
    if tool.startswith("mcp__"):
        parts = tool.split("__")
        if len(parts) >= 3:
            return f"{parts[1]} · {parts[2]}"
    return tool


def handle(event: dict) -> Optional[dict]:
    name = event.get("hook_event_name", "")
    sid = event.get("session_id", "")
    cwd = event.get("cwd", "")
    project = os.path.basename(cwd) if cwd else ""

    if name == "PermissionRequest":
        tool = event.get("tool_name", "Tool")
        timeout = int(os.environ.get("KNOBPILOT_TIMEOUT", "45"))
        detail = describe_tool(tool, event.get("tool_input", {}))
        focus = tool == "AskUserQuestion"   # a question, not a permission: knob offers FOCUS only
        if focus:
            qs = (event.get("tool_input") or {}).get("questions") or [{}]
            detail = _short((qs[0] or {}).get("question", "") or "Claude has a question", 300)
        resp = _request(
            {"op": "ask", "tool": "Question" if focus else _tool_title(tool), "detail": detail, "focus": focus,
             "project": project, "session": sid, "cwd": cwd, "timeout": timeout},
            wait_reply=True, timeout=timeout + 5,
        )
        decision = (resp or {}).get("decision")
        if decision == "allow":
            return {"hookSpecificOutput": {"hookEventName": "PermissionRequest", "decision": {"behavior": "allow"}}}
        if decision == "deny":
            return {"hookSpecificOutput": {"hookEventName": "PermissionRequest",
                                           "decision": {"behavior": "deny", "message": "Denied on the KnobPilot knob."}}}
        return None  # terminal / timeout / offline: fall back to the normal prompt

    if name == "Notification":
        ntype = event.get("notification_type", "")
        if ntype == "permission_prompt":
            return None  # already shown as an approval
        kind = "attention" if ntype in ("idle_prompt", "agent_needs_input", "elicitation_dialog") else "info"
        if ntype == "idle_prompt":
            _request({"op": "session", "session": sid, "state": "idle", "cwd": cwd}, False, 1)
        _request({"op": "notify", "title": f"Claude · {project}" if project else "Claude",
                  "body": _short(event.get("message", ""), 160), "kind": kind, "session": sid}, False, 1)
        return None

    if name == "Stop":
        _request({"op": "session", "session": sid, "state": "idle", "cwd": cwd}, False, 1)
        msg = event.get("last_assistant_message") or "Finished"
        _request({"op": "notify", "title": f"Done · {project}" if project else "Done",
                  "body": _short(msg, 160), "kind": "done", "session": sid}, False, 1)
        return None

    if name == "UserPromptSubmit":
        _request({"op": "session", "session": sid, "state": "working", "cwd": cwd}, False, 1)
        return None

    if name == "SessionStart":
        _request({"op": "session", "session": sid, "state": "idle", "cwd": cwd}, False, 1)
        return None

    if name == "SessionEnd":
        _request({"op": "session_end", "session": sid}, False, 1)
        return None

    return None


def main() -> None:
    try:
        event = json.load(sys.stdin)
        out = handle(event)
        if out:
            sys.stdout.write(json.dumps(out))
    except Exception:
        pass  # never break Claude Code
    sys.exit(0)
