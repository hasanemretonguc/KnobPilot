from pathlib import Path

HOME = Path.home() / ".knobpilot"
SOCKET = HOME / "knobpilot.sock"
CONFIG = HOME / "config.json"
LOG = HOME / "daemon.log"


def ensure_home() -> None:
    HOME.mkdir(mode=0o700, exist_ok=True)
LINK_KEY = HOME / "link.key"   # Wi-Fi link key (#18), paired to the knob over USB
WIFI_NETS = HOME / "wifi_nets.json"   # last saved-network names the knob reported over USB
KNOB_IP = HOME / "knob_ip"     # last Wi-Fi address the knob reported (beacons may be firewalled)
