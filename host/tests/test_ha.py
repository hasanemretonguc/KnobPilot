"""Home Assistant + printer port (ports/ha.py): entity mapping, climate steps, printer template result, offline."""
import asyncio
import json

from knobpilot.ports import ha, secrets


def test_clean_entities_validates_caps_and_infers_kind():
    out = ha.clean_entities([{"id": "light.desk", "name": "Desk"}, "switch.fan", {"id": "bad id"}, {"id": "x"},
                             {"id": "light.desk"}, {"id": "climate.room"}, {"id": "sensor.t", "kind": "nope"},
                             {"id": "a.b' }}"}])
    assert [(e["id"], e["kind"]) for e in out] == [("light.desk", "light"), ("switch.fan", "switch"),
                                                  ("climate.room", "climate"), ("sensor.t", "sensor")]
    assert len(ha.clean_entities([{"id": "light.l%d" % i} for i in range(40)])) == ha.MAX_ITEMS


def test_template_embeds_ids_as_json_list():
    t = ha.states_template(["light.a", "switch.b"])
    assert '["light.a", "switch.b"]' in t and "tojson" in t


def test_items_colours_values_and_unavailable():
    es = ha.clean_entities(["light.a", "light.b", "switch.c", "climate.d", "sensor.e", "light.f"])
    states = [
        {"id": "light.a", "name": "Desk lamp", "state": "on", "bri": 128, "modes": ["brightness"]},
        {"id": "light.b", "name": "B", "state": "off", "modes": ["onoff"]},
        {"id": "switch.c", "name": "Fan", "state": "on"},
        {"id": "climate.d", "name": "Room", "state": "heat", "temp": 21.5, "cur": 20},
        {"id": "sensor.e", "name": "Power", "state": "230.5", "unit": "W"},
        {"id": "light.f", "name": "F", "state": "unavailable"},
    ]
    it = {i["id"]: i for i in ha.build_items(es, states, "offline")}
    assert (it["light.a"]["s"], it["light.a"]["v"]) == ("on", "50%")
    assert (it["light.b"]["s"], it["light.b"]["v"]) == ("off", "Off")
    assert (it["switch.c"]["s"], it["switch.c"]["v"]) == ("on", "On")
    assert it["climate.d"]["v"] == "21.5°" and it["climate.d"]["t"] == 21.5 and it["climate.d"]["k"] == "climate"
    assert it["sensor.e"]["v"] == "230.5 W"
    assert (it["light.f"]["s"], it["light.f"]["v"]) == ("unavail", "offline")


def test_names_are_clipped():
    it = ha.build_item({"id": "light.a", "name": "W" * 80, "kind": "light"}, {"state": "on", "modes": []})
    assert len(it["n"]) == ha.MAX_NAME and it["n"].endswith("…")


def test_climate_target_steps_and_clamps():
    st = {"temp": 21.0, "step": 0.5, "min": 16, "max": 24}
    assert ha.climate_target(st, 2) == 22.0
    assert ha.climate_target(st, -3) == 19.5
    assert ha.climate_target(st, 100) == 24     # delta capped at MAX_DELTA steps, then the entity's limit
    assert ha.climate_target({"temp": 16.0, "min": 16}, -1) == 16
    assert ha.climate_target({"temp": None}, 1) is None
    assert ha.climate_target({"temp": 20}, 1) == 20.5   # default step 0.5


def test_service_for():
    assert ha.service_for("light.a", True) == ("light", "toggle")
    assert ha.service_for("scene.s", False) == ("scene", "turn_on")
    assert ha.service_for("climate.c", True) == ("climate", "turn_off")
    assert ha.service_for("climate.c", False) == ("climate", "turn_on")


BAMBU = {"found": True, "name": "P1S", "e": [
    {"r": "status", "id": "sensor.p1s_current_stage", "v": "idle", "u": ""},
    {"r": "status", "id": "sensor.p1s_print_status", "v": "running", "u": ""},
    {"r": "progress", "id": "sensor.p1s_print_progress", "v": "42", "u": "%"},
    {"r": "remaining", "id": "sensor.p1s_remaining_time", "v": "1.5", "u": "h"},
    {"r": "nozzle", "id": "sensor.p1s_nozzle_temperature", "v": "209.6", "u": "°C"},
    {"r": "nozzle_t", "id": "sensor.p1s_target_nozzle_temperature", "v": "220", "u": "°C"},
    {"r": "bed", "id": "sensor.p1s_bed_temperature", "v": "60", "u": "°C"},
    {"r": "layer", "id": "sensor.p1s_current_layer", "v": "12", "u": ""},
    {"r": "layers", "id": "sensor.p1s_total_layer_count", "v": "240", "u": ""},
    {"r": "file", "id": "sensor.p1s_task_name", "v": "/data/Metadata/plate_3.gcode", "u": ""},
    {"r": "pause", "id": "button.p1s_pause_printing", "v": "unknown", "u": ""},
    {"r": "stop", "id": "button.p1s_stop_printing", "v": "unknown", "u": ""},
]}


def test_printer_message_from_bambu_template_result():
    m = ha.printer_message(ha.parse_printer(BAMBU))
    assert m["state"] == "Printing" and m["busy"] and m["pct"] == 42 and m["eta"] == "1h 30m left"
    assert m["nozzle"] == "210/220°" and m["bed"] == "60°" and m["layer"] == "12/240"
    assert m["name"] == "plate_3" and m["can"] == ["pause", "stop"]   # "print_status" wins over "current_stage"


def test_printer_paused_offers_resume_and_idle_offers_nothing():
    root = json.loads(json.dumps(BAMBU))
    root["e"][1]["v"] = "pause"
    root["e"].append({"r": "resume", "id": "button.p1s_resume_printing", "v": "unknown", "u": ""})
    assert ha.printer_message(ha.parse_printer(root))["can"] == ["resume", "stop"]
    root["e"][1]["v"] = "idle"
    m = ha.printer_message(ha.parse_printer(root))
    assert m["can"] == [] and m["state"] == "Idle" and m["name"] == "P1S" and m["eta"] == ""


def test_printer_not_found_and_offline():
    assert ha.printer_message(ha.parse_printer({"found": False, "e": []}))["st"] == "nodev"
    assert ha.printer_message(None, ha.ST_OFFLINE) == {"t": "printer", "st": "offline"}


def test_printer_template_uses_label_and_extra_ids():
    t = ha.printer_template("my_label", ["sensor.x"])
    assert 'label_devices("my_label")' in t and '["sensor.x"]' in t and "knob_printer" not in t


class FakeClient:
    calls: list = []
    fail = None
    answer: object = []

    def __init__(self, url, token):
        pass

    def template(self, tpl):
        if FakeClient.fail:
            raise FakeClient.fail
        return FakeClient.answer

    def call(self, domain, service, data):
        FakeClient.calls.append((domain, service, data))


def make(monkeypatch, entities, printer=False):
    monkeypatch.setattr(secrets, "get", lambda name: "tok")
    FakeClient.calls, FakeClient.fail = [], None
    sent = []

    async def run(fn, *a):
        return fn(*a)

    cfg = {"ha": {"url": "http://ha", "entities": entities, "printer": {"enabled": printer}}}
    return ha.HAPort(cfg, sent.append, run, FakeClient), sent


def test_poll_toggle_and_climate_debounce(monkeypatch):
    async def go():
        p, sent = make(monkeypatch, [{"id": "light.a"}, {"id": "climate.c"}])
        FakeClient.answer = [{"id": "light.a", "name": "A", "state": "off", "modes": ["onoff"]},
                             {"id": "climate.c", "name": "C", "state": "heat", "temp": 20, "step": 0.5, "min": 10, "max": 30}]
        p.page = "ha"
        p._poll_blocking("ha")
        p._push()
        assert sent[-1]["st"] == "ok" and [i["id"] for i in sent[-1]["items"]] == ["light.a", "climate.c"]
        p.handle_btn({"page": "ha", "id": "t:light.a"})
        p.handle_btn({"page": "ha", "id": "t:light.zzz"})   # not configured: ignored
        for _ in range(3):
            p.handle_btn({"page": "ha", "id": "c:climate.c:1"})
        assert sent[-1]["items"][1]["t"] == 21.5               # optimistic, shown at once
        await asyncio.sleep(ha.CLIMATE_DEBOUNCE_S + 0.3)
        assert FakeClient.calls == [("light", "toggle", {"entity_id": "light.a"}),
                                    ("climate", "set_temperature", {"entity_id": "climate.c", "temperature": 21.5})]
        FakeClient.answer = [{"id": "climate.c", "name": "C", "state": "heat", "temp": 20}]
        p._poll_blocking("ha")   # a stale poll inside the hold window does not undo the knob's target
        assert p.states["climate.c"]["temp"] == 21.5
    asyncio.run(go())


def test_offline_marks_rows_unavailable_and_unconfigured_is_empty(monkeypatch):
    p, sent = make(monkeypatch, [{"id": "light.a"}])
    FakeClient.fail = ha.HAError(ha.ST_OFFLINE, "down")
    p._poll_blocking("ha")
    m = p.ha_message()
    assert m["st"] == "offline" and m["items"][0]["s"] == "unavail" and m["items"][0]["v"] == "offline"
    FakeClient.fail = ha.HAError(ha.ST_AUTH, "HTTP 401")
    p._poll_blocking("ha")
    assert p.ha_message()["st"] == "auth"
    monkeypatch.setattr(secrets, "get", lambda name: None)
    p._poll_blocking("ha")
    assert p.ha_message() == {"t": "ha", "st": "noconf", "items": []}


def test_printer_actions_press_the_button(monkeypatch):
    async def go():
        p, sent = make(monkeypatch, [], printer=True)
        FakeClient.answer = BAMBU
        p.page = "printer"
        p._poll_blocking("printer")
        p.handle_btn({"page": "printer", "id": "p:stop"})
        p.handle_btn({"page": "printer", "id": "p:resume"})   # no such button: ignored
        await asyncio.sleep(0.05)
        assert FakeClient.calls == [("button", "press", {"entity_id": "button.p1s_stop_printing"})]
    asyncio.run(go())


def test_polling_only_while_visible(monkeypatch):
    async def go():
        p, sent = make(monkeypatch, [{"id": "light.a"}], printer=False)
        p.poll_s = 0.1
        FakeClient.answer = [{"id": "light.a", "state": "on", "modes": []}]
        p.page_changed("home")
        assert p._task is None
        p.page_changed("printer")   # printer disabled in config: not a page of this port
        assert p._task is None
        p.page_changed("ha")
        await asyncio.sleep(0.05)
        assert p._task and not p._task.done() and sent[-1]["items"][0]["s"] == "on"
        p.page_changed("claude")
        await asyncio.sleep(0.3)
        assert p._task.done()
    asyncio.run(go())


def test_secrets_file_fallback_is_0600(tmp_path, monkeypatch):
    monkeypatch.setattr(secrets, "_mac", lambda: False)
    monkeypatch.setattr(secrets, "FILE", tmp_path / "secrets.json")
    monkeypatch.setattr(secrets, "ensure_home", lambda: None)
    secrets.set("ha-token", " abc ")
    assert secrets.get("ha-token") == "abc" and (tmp_path / "secrets.json").stat().st_mode & 0o777 == 0o600
    secrets.delete("ha-token")
    assert secrets.get("ha-token") is None
