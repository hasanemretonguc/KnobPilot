"""knobpilot CLI. Imports are lazy so `knobpilot hook` starts fast."""
from __future__ import annotations

import argparse
import json
import os
import shlex
import shutil
import sys
import time
from pathlib import Path

SETTINGS = Path.home() / ".claude" / "settings.json"
HOOK_EVENTS = {
    # event: (matcher, timeout seconds)
    "PermissionRequest": ("*", 60),
    "Notification": ("*", 5),
    "Stop": (None, 5),
    "UserPromptSubmit": (None, 5),
    "SessionStart": ("*", 5),
    "SessionEnd": ("*", 5),
}
MARKER = "knobpilot hook"


def hook_command() -> str:
    return f"{shlex.quote(sys.executable)} -m knobpilot hook"


def hooks_block() -> dict:
    block = {}
    for event, (matcher, timeout) in HOOK_EVENTS.items():
        group = {"hooks": [{"type": "command", "command": hook_command(), "timeout": timeout}]}
        if matcher is not None:
            group = {"matcher": matcher, **group}
        block[event] = [group]
    return block


def _strip_ours(groups: list) -> list:
    out = []
    for g in groups:
        hooks = [h for h in g.get("hooks", []) if MARKER not in h.get("command", "")]
        if hooks:
            out.append({**g, "hooks": hooks})
    return out


def cmd_install_hooks(args) -> None:
    block = hooks_block()
    if not args.apply:
        print("Add this under \"hooks\" in ~/.claude/settings.json, or run with --apply to merge it in:\n")
        print(json.dumps(block, indent=2))
        return
    settings = json.loads(SETTINGS.read_text()) if SETTINGS.exists() else {}
    backup = SETTINGS.with_suffix(f".json.knobpilot-backup-{int(time.time())}")
    if SETTINGS.exists():
        shutil.copy2(SETTINGS, backup)
    hooks = settings.setdefault("hooks", {})
    for event, groups in block.items():
        hooks[event] = _strip_ours(hooks.get(event, [])) + groups
    SETTINGS.write_text(json.dumps(settings, indent=2) + "\n")
    print(f"Merged KnobPilot hooks into {SETTINGS}" + (f" (backup: {backup})" if backup.exists() else ""))


def cmd_uninstall_hooks(args) -> None:
    if not SETTINGS.exists():
        return
    settings = json.loads(SETTINGS.read_text())
    hooks = settings.get("hooks", {})
    for event in list(hooks):
        hooks[event] = _strip_ours(hooks[event])
        if not hooks[event]:
            del hooks[event]
    SETTINGS.write_text(json.dumps(settings, indent=2) + "\n")
    print("Removed KnobPilot hooks.")


LAUNCH_LABEL = "com.knobpilot.daemon"
LAUNCH_PLIST = Path.home() / "Library" / "LaunchAgents" / f"{LAUNCH_LABEL}.plist"


def cmd_install_service(args) -> None:
    """Runs the daemon at login and keeps it alive (launchd user agent)."""
    import plistlib
    import subprocess

    from .paths import HOME, ensure_home

    ensure_home()
    plist = {
        "Label": LAUNCH_LABEL,
        "ProgramArguments": [sys.executable, "-m", "knobpilot", "run"],
        "RunAtLoad": True,
        "KeepAlive": True,
        "ProcessType": "Interactive",
        "StandardOutPath": str(HOME / "daemon.log"),
        "StandardErrorPath": str(HOME / "daemon.log"),
        "EnvironmentVariables": {"PYTHONUNBUFFERED": "1"},
    }
    LAUNCH_PLIST.parent.mkdir(parents=True, exist_ok=True)
    domain = f"gui/{os.getuid()}"
    subprocess.run(["launchctl", "bootout", f"{domain}/{LAUNCH_LABEL}"], capture_output=True)
    LAUNCH_PLIST.write_bytes(plistlib.dumps(plist))
    r = subprocess.run(["launchctl", "bootstrap", domain, str(LAUNCH_PLIST)], capture_output=True, text=True)
    if r.returncode != 0:
        print("launchctl bootstrap failed:", r.stderr.strip())
        return
    print(f"Installed {LAUNCH_PLIST}\nLogs: {HOME / 'daemon.log'}")
    print(f"Python binary that needs Accessibility + Full Disk Access: {os.path.realpath(sys.executable)}")


def cmd_uninstall_service(args) -> None:
    import subprocess

    subprocess.run(["launchctl", "bootout", f"gui/{os.getuid()}/{LAUNCH_LABEL}"], capture_output=True)
    if LAUNCH_PLIST.exists():
        LAUNCH_PLIST.unlink()
    print("Service removed.")


def cmd_run(args) -> None:
    import asyncio
    import logging

    from .daemon import Daemon

    logging.basicConfig(level=logging.DEBUG if args.verbose else logging.INFO,
                        format="%(asctime)s %(name)-7s %(levelname)-5s %(message)s", datefmt="%H:%M:%S")
    try:
        asyncio.run(Daemon().run())
    except KeyboardInterrupt:
        pass


def cmd_hook(args) -> None:
    from .hooks import main as hook_main

    hook_main()


def cmd_status(args) -> None:
    from .hooks import _request

    r = _request({"op": "status"}, wait_reply=True, timeout=2)
    print(json.dumps(r, indent=2) if r else "daemon not running")


def cmd_snap(args) -> None:
    from .hooks import _request

    path = str(Path(args.out).resolve())
    r = _request({"op": "snap", "path": path}, wait_reply=True, timeout=20)
    print(path if r and r.get("ok") else "snapshot failed")


def cmd_send(args) -> None:
    from .hooks import _request

    _request({"op": "raw", "msg": json.loads(args.json)}, wait_reply=True, timeout=3)


def cmd_test(args) -> None:
    from .hooks import handle

    if args.what == "ask":
        ev = {"hook_event_name": "PermissionRequest", "session_id": "test", "cwd": str(Path.cwd()),
              "tool_name": "Bash", "tool_input": {"command": "rm -rf build && idf.py build flash"}}
        print("waiting for the knob…")
        out = handle(ev)
        print(json.dumps(out) if out is not None else "no decision (terminal / timeout / offline)")
    else:
        handle({"hook_event_name": "Stop", "session_id": "test", "cwd": str(Path.cwd()),
                "last_assistant_message": "Build finished, 0 warnings. Ready to flash."})
        print("sent")


def main() -> None:
    p = argparse.ArgumentParser(prog="knobpilot")
    sub = p.add_subparsers(dest="cmd", required=True)
    r = sub.add_parser("run", help="run the daemon")
    r.add_argument("-v", "--verbose", action="store_true")
    r.set_defaults(fn=cmd_run)
    sub.add_parser("hook", help="Claude Code hook entry (reads JSON on stdin)").set_defaults(fn=cmd_hook)
    sub.add_parser("status", help="daemon status").set_defaults(fn=cmd_status)
    i = sub.add_parser("install-hooks", help="print or merge Claude Code hooks")
    i.add_argument("--apply", action="store_true", help="merge into ~/.claude/settings.json (backup is made)")
    i.set_defaults(fn=cmd_install_hooks)
    sub.add_parser("uninstall-hooks").set_defaults(fn=cmd_uninstall_hooks)
    sub.add_parser("install-service", help="start the daemon at login (launchd)").set_defaults(fn=cmd_install_service)
    sub.add_parser("uninstall-service").set_defaults(fn=cmd_uninstall_service)
    sn = sub.add_parser("snap", help="save a screenshot of the knob display")
    sn.add_argument("out", nargs="?", default="knob.png")
    sn.set_defaults(fn=cmd_snap)
    sd = sub.add_parser("send", help="debug: send a raw JSON message to the knob")
    sd.add_argument("json")
    sd.set_defaults(fn=cmd_send)
    t = sub.add_parser("test", help="send a fake approval or notification to the knob")
    t.add_argument("what", choices=["ask", "notify"])
    t.set_defaults(fn=cmd_test)
    args = p.parse_args()
    args.fn(args)
