"""Saved / nearby Wi-Fi networks: text for the UI, the daemon's cached list, request passing."""
import asyncio
from types import SimpleNamespace

from knobpilot import wifi_cache, wifi_view
from knobpilot.daemon import Daemon


def test_bars_thresholds():
    assert [wifi_view.signal_bars(r) for r in (-40, -60, -61, -70, -71, -80, -81, -95)] == [4, 4, 3, 3, 2, 2, 1, 1]
    assert wifi_view.bars_text(-65) == "▮▮▮▯"


def test_saved_rows_marks_current():
    r = {"state": "up", "rssi": -54, "nets": [{"ssid": "Panteon", "cur": True}, {"ssid": "Home"}]}
    assert wifi_view.saved_rows(r) == [("Panteon", "● Panteon – connected, -54 dBm"), ("Home", "   Home")]
    r["state"] = "connecting"
    assert wifi_view.saved_rows(r)[0][1] == "● Panteon – connecting…"
    r["nets_cached"] = True   # a stale list never claims a live connection
    assert wifi_view.saved_rows(r)[0][1] == "   Panteon"
    assert wifi_view.saved_rows({}) == []


def test_scan_rows():
    rows = wifi_view.scan_rows([{"ssid": "Panteon", "rssi": -54, "auth": "wpa2", "saved": True},
                                {"ssid": "Cafe", "rssi": -85, "auth": "open"}])
    assert rows[0][0] == "Panteon" and "▮▮▮▮" in rows[0][1] and "🔒" in rows[0][1] and rows[0][1].endswith("saved")
    assert rows[1][0] == "Cafe" and "▮▯▯▯" in rows[1][1] and "🔒" not in rows[1][1] and "-85 dBm" in rows[1][1]


def test_cached_note():
    assert wifi_view.cached_note(1000, now=1030) == "last seen over USB just now"
    assert wifi_view.cached_note(1000, now=1000 + 600) == "last seen over USB 10 min ago"
    assert wifi_view.cached_note(1000, now=1000 + 7200) == "last seen over USB 2 h ago"


def test_cache_roundtrip_drops_extras(tmp_path):
    p = tmp_path / "n.json"
    assert wifi_cache.load(p) is None
    wifi_cache.save([{"ssid": "A", "cur": True, "pass": "secret"}, {"ssid": ""}, "x", {"ssid": "B"}], p, now=5)
    assert wifi_cache.load(p) == {"nets": [{"ssid": "A", "cur": True}, {"ssid": "B"}], "ts": 5.0}
    assert "secret" not in p.read_text()


def _daemon(transport, sent, reply=None):
    d = Daemon.__new__(Daemon)
    d.wifi_nets = {"nets": [{"ssid": "A"}], "ts": 7.0}
    d._wifi_fut, d._wifi_want = None, "wifi"
    d.device = SimpleNamespace(transport=transport, port="p", send=lambda m: sent.append(m))
    return d


def test_wifi_cmd_over_wifi_returns_cached_list():
    d = _daemon("wifi", [])

    async def go():
        d.loop = asyncio.get_running_loop()
        return await d._wifi_cmd({})
    r = asyncio.run(go())
    assert r["ok"] is False and r["nets"] == [{"ssid": "A"}] and r["nets_cached"] and r["nets_ts"] == 7.0


def test_wifi_cmd_passes_forget_and_scan(tmp_path, monkeypatch):
    monkeypatch.setattr(wifi_cache.paths, "WIFI_NETS", tmp_path / "n.json")
    sent = []
    d = _daemon("usb", sent)

    async def go(msg, reply):
        d.loop = asyncio.get_running_loop()
        task = asyncio.ensure_future(d._wifi_cmd(msg))
        await asyncio.sleep(0.01)
        d._on_device_msg(reply)
        return await task
    r = asyncio.run(go({"forget": "A", "junk": 1}, {"t": "wifi", "state": "up", "nets": [{"ssid": "B", "cur": True}]}))
    assert sent[-1] == {"t": "wifi", "forget": "A"} and r["ok"] and r["nets"] == [{"ssid": "B", "cur": True}]
    assert d.wifi_nets["nets"] == [{"ssid": "B", "cur": True}]
    # a stale status reply must not satisfy a scan
    r = asyncio.run(go({"scan": 1}, {"t": "wifi_scan", "aps": [{"ssid": "B", "rssi": -50, "auth": "wpa2"}]}))
    assert sent[-1] == {"t": "wifi", "scan": 1} and r["aps"][0]["ssid"] == "B"
