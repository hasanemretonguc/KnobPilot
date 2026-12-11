from knobpilot import power_log


def _s(ts, scr="lit", ext=0, avg=4000, c0=300, fps=20.0):
    return {"k": "pwr", "ts": ts, "dt": 5000, "mhz": 160, "c0": c0, "c1": 100, "fps": fps, "touch": 60.0, "knob": 0,
            "txb": 100, "rxb": 50, "rxm": 1.0, "scr": scr, "bl": 60, "mv": avg, "avg": avg, "ext": ext, "page": "home",
            "top": [["LVGL", 250], ["", 0], ["", 0]]}


def test_log_roundtrip_groups_by_mark(tmp_path):
    import time
    p = tmp_path / "p.jsonl"
    now = time.time()
    power_log.mark("a", now=now - 10, path=p)
    m = {"t": "pwr", **{k: v for k, v in _s(0).items() if k not in ("k", "ts")}}
    power_log.sample(m, now=now - 9, path=p)
    power_log.mark("b", now=now - 5, path=p)
    power_log.sample(m, now=now - 4, path=p)
    g = power_log.report(power_log.load(p))
    assert [x["label"] for x in g] == ["a", "b"] and all(x["samples"] == 1 for x in g)


def test_report_and_slope():
    recs = [{"k": "mark", "ts": 1, "label": "x"}] + [_s(1 + i * 120, avg=4000 - i * 4) for i in range(10)]
    g = power_log.report(recs)
    assert g[0]["label"] == "x" and g[0]["samples"] == 10
    assert g[0]["mv_per_h"] < 0 and g[0]["screens"]["lit"] == 1.0
    assert abs(g[0]["cpu0"] - 30.0) < 1e-6
    assert "falling" in power_log.format_report(g)
