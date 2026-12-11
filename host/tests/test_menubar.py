from types import SimpleNamespace as NS

from knobpilot.ports import menubar as mb


def fake(connected=True, transport="usb", pct=80, ha=None):
    ha = ha or {"url": True, "token": True, "state": "ok", "page": "ha"}
    return NS(device=NS(connected=connected, transport=transport), knob_bat={"pct": pct},
              ha=NS(status=lambda: ha))


def test_link_lines():
    assert mb.link_line(True, "usb", {"pct": 80}) == "Knob: connected via USB, battery 80%"
    assert mb.link_line(True, "wifi", {}) == "Knob: connected via Wi-Fi"
    assert mb.link_line(False, "", {"pct": 80}) == "Knob: disconnected"


def test_ha_lines():
    assert "not configured" in mb.ha_line({"url": False, "token": False, "state": "noconf", "page": None})
    assert "no token" in mb.ha_line({"url": True, "token": False, "state": "noconf", "page": None})
    assert mb.ha_line({"url": True, "token": True, "state": "auth", "page": "ha"}).endswith("rejected (401/403)")


def test_model():
    m = mb.build_model(fake(), False)
    titles = [i["title"] for i in m if i != "-"]
    assert titles[0].startswith("Knob:") and "Set HA token…" in titles and "Restart daemon" in titles
    assert any(i != "-" and i.get("action") == "openAX:" for i in m)
    assert not any(i != "-" and i.get("action") == "openAX:" for i in mb.build_model(fake(), True))


def test_enabled():
    assert not mb.enabled({"menubar": False})
    assert not mb.enabled({}, False)


def test_settings_item():
    m = mb.build_model(fake(), True)
    assert any(i != "-" and i.get("action") == "openSettings:" and i.get("key") == "," for i in m)
