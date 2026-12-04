from pathlib import Path

HOME = Path.home() / ".knobpilot"
SOCKET = HOME / "knobpilot.sock"
CONFIG = HOME / "config.json"
LOG = HOME / "daemon.log"


def ensure_home() -> None:
    HOME.mkdir(mode=0o700, exist_ok=True)
