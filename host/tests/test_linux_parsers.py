"""Off-Linux tests for the Omarchy backend parsers (run: python -m pytest host/tests)."""
from pathlib import Path

from knobpilot import linux, theme
from knobpilot.notifications import parse_notify

FIX = Path(__file__).parent / "fixtures"


def test_wpctl_volume():
    assert linux.parse_wpctl_volume("Volume: 0.45") == (45, False)
    assert linux.parse_wpctl_volume("Volume: 1.20 [MUTED]") == (100, True)
    assert linux.parse_wpctl_volume("") == (0, False)


def test_player_pick_prefers_music_over_browser():
    out = ("firefox.instance_1_23\tPlaying\tSome video\tYouTube\t\tfile:///tmp/x.png\n"
           "spotify\tPaused\tSong\tArtist\tAlbum\thttps://i.scdn.co/image/abc\n")
    p = linux.pick_player(linux.parse_players(out))
    assert p["player"].startswith("firefox")   # playing beats paused
    out2 = out.replace("Paused", "Playing")
    assert linux.pick_player(linux.parse_players(out2))["player"] == "spotify"
    assert linux.pick_player([]) is None


def test_notify_parse():
    apps = {"discord": {"name": "Discord", "color": "5865F2"}}
    body = ("vesktop", 0, "", "alice", "hi <b>there</b> &amp; you", [], {"desktop-entry": ("s", "discord")}, -1)
    assert parse_notify(apps, body) == {"app": "Discord", "color": "5865F2", "title": "alice", "body": "hi there & you"}
    assert parse_notify(apps, ("firefox", 0, "", "x", "y", [], {}, -1)) is None


def test_theme_dark_and_light():
    name, pal = theme.load_path(FIX / "tokyo-night")
    assert pal["bg"] == "1a1b26" and pal["accent"] == "7aa2f7" and pal["claude"] == "eb927b"
    assert set(pal) >= {"bg", "surf", "surf2", "track", "text", "dim", "accent", "red", "green"}
    _, light = theme.load_path(FIX / "catppuccin-latte" / "colors.toml")
    assert light["bg"] == "eff1f5" and theme.luminance(light["text"]) < 0.5
    assert all(len(v) == 6 for v in light.values())


def test_sonora_queue_parse():
    import json
    tr = lambda i, t, a: {"track": {"id": i, "title": t, "artists": a}, "uid": "sonora-0123456789abcdef"}
    out = json.dumps({"previous": [tr("p", "Old", ["X"])], "current": tr("c", "Now", ["A", "B"]),
                      "upcoming": [tr("n", "T" * 80, ["C"])] * 30})
    items = linux.parse_sonora_queue(out)
    assert len(items) == linux.QUEUE_ROWS
    assert items[0]["t"] == "Old" and "c" not in items[0]
    assert items[1] == {"u": "89abcdef", "t": "Now", "a": "A, B", "id": "c", "c": 1}
    assert len(items[2]["t"]) == 40
    assert linux.parse_sonora_queue("not json") == []


def test_upower_peripheral_battery():
    mouse = "  native-path: hidpp_battery_1\n  model: G502 X PLUS\n  power supply: no\n    state: discharging\n    percentage: 95%\n"
    assert linux.parse_upower(mouse) == {"n": "G502 X PLUS", "p": 95, "chg": False, "k": "hidpp_battery_1 "}
    laptop = "  model: BAT0\n  power supply: yes\n    percentage: 80%\n"
    assert linux.parse_upower(laptop) is None
    assert linux.parse_upower("  model: X\n") is None


def test_bluetoothctl_battery():
    info = "Device AA:BB\n\tAlias: WH-1000XM5\n\tConnected: yes\n\tBattery Percentage: 0x55 (85)\n"
    assert linux.parse_bluetoothctl_info(info) == {"n": "WH-1000XM5", "p": 85, "chg": False, "k": ""}
    assert linux.parse_bluetoothctl_info(info.replace("yes", "no")) is None
    assert linux.parse_bluetoothctl_info("Alias: X\nConnected: yes\n") is None


def test_headsetcontrol_battery():
    js = '{"devices":[{"device":"Corsair Virtuoso XT/SE","battery":{"status":"BATTERY_AVAILABLE","level":59}},{"device":"Off","battery":{"status":"BATTERY_UNAVAILABLE","level":-1}}]}'
    assert linux.parse_headsetcontrol(js) == [{"n": "Corsair Virtuoso XT/SE", "p": 59, "chg": False, "k": "headset"}]
    assert linux.parse_headsetcontrol("junk") == []


def test_upower_charging_states():
    base = "  native-path: hidpp_battery_0\n  model: G915\n  power supply: no\n    state: {}\n    percentage: 62%\n"
    for st, chg in (("charging", True), ("fully-charged", True), ("pending-charge", True), ("discharging", False)):
        assert linux.parse_upower(base.format(st))["chg"] is chg


def test_headsetcontrol_charging_keeps_last_level():
    linux._headset_last.clear()
    up = '{"devices":[{"device":"Virtuoso","battery":{"status":"BATTERY_AVAILABLE","level":59}}]}'
    chg = '{"devices":[{"device":"Virtuoso","battery":{"status":"BATTERY_CHARGING","level":-1}}]}'
    linux.parse_headsetcontrol(up)
    assert linux.parse_headsetcontrol(chg) == [{"n": "Virtuoso", "p": 59, "chg": True, "k": "headset"}]
    chg70 = chg.replace("-1", "70")
    assert linux.parse_headsetcontrol(chg70)[0]["p"] == 70


def test_pactl_sinks():
    js = (Path(__file__).parent / "fixtures" / "pactl" / "sinks.json").read_text()
    corsair = "alsa_output.usb-Corsair_CORSAIR_VIRTUOSO_XT_Wireless_Gaming_Receiver_162bfde4000700fc-00.analog-stereo"
    rows = linux.parse_pactl_sinks(js, corsair)
    assert [(r["id"], r["n"], r["k"], r["on"]) for r in rows] == [
        ("49", "Calibrated Speakers", "Virtual", False),
        ("63", "CORSAIR VIRTUOSO XT", "USB", True),
        ("181065", "LG ULTRAGEAR+", "HDMI", False),
        ("200", "WH-1000XM5", "Bluetooth", False),
        ("201", "Ryzen HD", "Built-in", False),
    ]
    assert rows[1]["name"] == corsair
    assert linux.parse_pactl_sinks("junk", "") == []
