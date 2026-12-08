"""Antigravity quota from CLI logs, MangoHud FPS from its CSV log, ring track colour."""
import os
import time

from knobpilot import gaming, sessions, theme


def test_ring_track_is_not_the_selection_colour(tmp_path):
    # Omarchy themes where `selection` == `accent` made every ring look full.
    (tmp_path / "colors.toml").write_text(
        'background = "#0a0816"\nforeground = "#fffeff"\naccent = "#e37057"\nselection = "#e37057"\n')
    _, pal = theme.load_path(tmp_path)
    assert pal["track"] != pal["accent"]


def test_greyed_out_magenta_is_not_the_game_colour():
    assert theme.from_colors_toml({"magenta": "#7f8190"})["game"] == "b48cff"   # KnobPilot's purple
    assert theme.from_colors_toml({"magenta": "#bb9af7"})["game"] == "bb9af7"


def _agy_log(tmp_path, line):
    d = tmp_path / "log"
    d.mkdir()
    (d / "cli-20261205_111626.log").write_text(line + "\n")
    return str(d)


def test_agy_quota_reached_then_reset(tmp_path, monkeypatch):
    now = time.time()
    t = time.localtime(now - 3600)   # error logged an hour ago, resets in 92h
    line = (f"E{t.tm_mon:02d}{t.tm_mday:02d} {t.tm_hour:02d}:{t.tm_min:02d}:{t.tm_sec:02d}.427409   73817 "
            "errorreport.go:282] ... Individual quota reached. Please upgrade. Resets in 92h13m30s.: RESOURCE_EXHAUSTED")
    monkeypatch.setattr(sessions, "AGY_LOG_DIR", _agy_log(tmp_path, line))
    sessions._agy_file_cache.clear()
    u = sessions.agy_usage(now)
    assert u["u7"] == 100 and u["ul"].startswith("Antigravity · 3d")
    # after the reset time: no percentage is invented, only the label
    assert sessions.agy_usage(now + 5 * 86400) == {"ul": "Antigravity"}


def test_agy_without_quota_error_reports_nothing(tmp_path, monkeypatch):
    monkeypatch.setattr(sessions, "AGY_LOG_DIR", _agy_log(tmp_path, "I1205 13:57:43.1 server.go:1] fine"))
    sessions._agy_file_cache.clear()
    assert sessions.agy_usage() == {"ul": "Antigravity"}


def test_mangohud_sample_live_and_stale(tmp_path):
    f = tmp_path / "bg3_dx11_2026-12-01_22-17-57.csv"
    f.write_text("os,cpu,gpu\nSteam Runtime 4,Ryzen,RX 9070 XT\n"
                 "fps,frametime,cpu_load,gpu_load,gpu_temp,gpu_vram_used\n"
                 "58.2,17.1,40,9,56,4.7\n75.3,13.2,92,69,50,7.4\n61.0,16.5,70")   # last row cut mid-write
    s = gaming.sample(str(tmp_path))
    assert s["game"] == "bg3_dx11" and s["fps"] == 75 and s["gpu_load"] == 69
    old = time.time() - 60
    os.utime(f, (old, old))
    assert gaming.sample(str(tmp_path)) is None   # game closed


def test_game_tracker_survives_stall_and_closes_once():
    t = gaming.Tracker()
    sample = {"game": "bg3_dx11", "fps": 75, "started": 1000.0}
    assert t.update(sample, 1000.0 + 8040)[0] is sample
    assert t.update(None, 1000.0 + 8044) == (sample, None)   # loading stall: still running
    assert t.update(None, 1000.0 + 8047) == (None, {"name": "bg3_dx11", "dur": "2h 14m"})
    assert t.update(None, 1000.0 + 8048) == (None, None)


def test_game_name_fits_the_knob():
    assert gaming.short_name("Cyberpunk2077.exe") == "Cyberpunk2077"
    assert len(gaming.short_name("TheWitcher3WildHuntNextGen")) == gaming.NAME_MAX
