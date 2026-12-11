from knobpilot import battery_log as bl


def _k(ts, pct, ext=0, page="home", link="usb"):
    return {"ts": ts, "k": "knob", "pct": pct, "mv": 3800, "ext": ext, "link": link, "page": page}


def test_knob_report_attributes_drain_to_pages():
    recs, t = [], 0
    for i in range(0, 8):   # 1 % per 10 min = 6 %/h
        recs.append(_k(t, 90 - i, page="home" if i < 4 else "media"))
        t += 600
    recs.append(_k(t, 50, ext=1))
    r = bl.report(recs, days=1, now=t)
    k = r["knob"]
    assert k["ext"] and k["plugged_in"] == 1 and k["rate"] == 6.0
    assert {p["name"] for p in r["pages"]} == {"home", "media"}
    assert abs(sum(p["share"] for p in r["pages"]) - 1) < 1e-9


def test_gap_ends_run_and_pct_rise_ignored():
    recs = [_k(0, 80), _k(600, 79), _k(10000, 50), _k(10600, 52)]
    r = bl.report(recs, days=1, now=12000)
    assert r["knob"]["drop"] == 1   # the 8200 s hole is not charged, the rise is not negative drain
    assert r["knob"]["rate"] is None or r["knob"]["rate"] > 0


def test_devices_and_format(tmp_path):
    log = bl.BatteryLog(tmp_path / "b.jsonl")
    for i, p in enumerate((90, 88, 86)):
        log.devices([{"n": "G915", "p": p, "chg": False}], now=1000 + i * 7200)
    log.devices([{"n": "G915", "p": 86, "chg": False}], now=99999)   # unchanged: not stored
    log.knob({"pct": 70, "ext": 0, "mv": 3800, "link": "wifi"}, "claude", now=5000)
    log.knob({"pct": 70, "ext": 0, "mv": 3800, "link": "wifi"}, "claude", now=5010)   # throttled
    recs = bl.load(tmp_path / "b.jsonl")
    assert len(recs) == 4
    r = bl.report(recs, days=1, now=20000)
    assert r["devices"][0]["name"] == "G915" and abs(r["devices"][0]["rate"] - 1.0) < 1e-6
    assert "G915" in bl.format_report(r)
    assert "no samples" in bl.format_report(bl.report([], 7))
