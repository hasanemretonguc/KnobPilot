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


def test_wtype_args():
    assert linux.wtype_args("super+shift+s") == ["wtype", "-M", "logo", "-M", "shift", "-k", "s", "-m", "shift", "-m", "logo"]
    assert linux.wtype_args("ctrl+up") == ["wtype", "-M", "ctrl", "-k", "Up", "-m", "ctrl"]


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
