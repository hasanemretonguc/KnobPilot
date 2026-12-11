import json
import plistlib
import urllib.error

import pytest

from knobpilot.ports import settings_logic as sl


def test_urls():
    assert sl.ha_test_url("homeassistant.local:8123/") == "http://homeassistant.local:8123/api/"
    assert sl.hub_test_url("https://hub.example/") == "https://hub.example/api/limits/latest"
    with pytest.raises(ValueError):
        sl.ha_test_url("  ")
    with pytest.raises(ValueError):
        sl.normalize_url("ftp://x")


def test_update_config_keeps_other_keys(tmp_path):
    p = tmp_path / "config.json"
    p.write_text(json.dumps({"theme": "x", "ha": {"url": "a", "entities": [1], "printer": {"entities": ["s"]}}}))
    cfg = sl.update_config("ha", {"url": "http://b", "label": "k", "printer": {"enabled": True}}, p)
    assert cfg["theme"] == "x"
    assert cfg["ha"]["entities"] == [1] and cfg["ha"]["printer"] == {"entities": ["s"], "enabled": True}
    assert json.loads(p.read_text())["ha"]["url"] == "http://b"
    sl.update_config("ha", {"label": None}, p)
    assert "label" not in sl.read_user_config(p)["ha"]


def test_ha_save_values():
    v = sl.ha_save_values("ha.local:8123", " ", "5", True, "")
    assert v == {"url": "http://ha.local:8123", "label": "knob", "poll_s": 5,
                 "printer": {"enabled": True, "label": "knob_printer"}}
    with pytest.raises(ValueError):
        sl.ha_save_values("", "", "abc", False, "")
    with pytest.raises(ValueError):
        sl.ha_save_values("", "", "0", False, "")


class Resp:
    status = 200

    def __init__(self, body):
        self.body = body

    def __enter__(self):
        return self

    def __exit__(self, *a):
        pass

    def read(self, n):
        return self.body


def test_http_get_ok_and_errors():
    seen = {}

    def opener(req, timeout):
        seen["auth"] = req.get_header("Authorization")
        seen["url"] = req.full_url
        return Resp(b'{"message": "API running."}')
    ok, txt = sl.test_ha("http://h:8123", "tok", opener=opener)
    assert ok and "API running." in txt and "tok" not in txt
    assert seen == {"auth": "Bearer tok", "url": "http://h:8123/api/"}

    def denied(req, timeout):
        raise urllib.error.HTTPError(req.full_url, 401, "no", {}, None)
    assert sl.test_hub("http://h", "t", opener=denied) == (False, "HTTP 401 (token rejected)")

    def down(req, timeout):
        raise urllib.error.URLError("refused")
    assert not sl.test_ha("http://h", "t", opener=down)[0]
    assert sl.test_ha("", "t") == (False, "URL is empty")


def test_login_item(tmp_path):
    p = tmp_path / "a.plist"
    assert sl.login_item_enabled(p) is None
    p.write_bytes(plistlib.dumps({"Label": "x", "RunAtLoad": True, "KeepAlive": True}))
    assert sl.login_item_enabled(p) is True
    sl.set_login_item(False, p)
    assert sl.login_item_enabled(p) is False and plistlib.loads(p.read_bytes())["Label"] == "x"


def test_settings_request(monkeypatch):
    from knobpilot.ports import secrets
    store = {}

    def put(n, v):
        if not v.strip():
            raise ValueError("empty secret")
        store[n] = v.strip()
    monkeypatch.setattr(secrets, "get", lambda n: store.get(n))
    monkeypatch.setattr(secrets, "set", put)
    monkeypatch.setattr(secrets, "delete", lambda n: store.pop(n, None))
    r = sl.settings_request
    assert r({"op": "secret", "action": "has", "name": "ha-token"}) == {"ok": True, "has": False}
    assert r({"op": "secret", "action": "set", "name": "ha-token", "value": " abc "})["ok"]
    assert store == {"ha-token": "abc"}
    assert r({"op": "secret", "action": "has", "name": "ha-token"})["has"] is True
    assert "abc" not in str(r({"op": "secret", "action": "has", "name": "ha-token"}))
    assert not r({"op": "secret", "action": "set", "name": "evil", "value": "x"})["ok"]
    assert not r({"op": "secret", "action": "set", "name": "ha-token", "value": " "})["ok"]
    assert r({"op": "secret", "action": "delete", "name": "ha-token"})["ok"] and not store
    assert r({"op": "test", "kind": "hub", "url": "http://x"}) == {"ok": False, "text": "No token entered or stored."}
    seen = []
    monkeypatch.setattr(sl, "test_ha", lambda url, tok: (seen.append((url, tok)) or (True, "OK")))
    store["ha-token"] = "stored"
    assert r({"op": "test", "kind": "ha", "url": "ha.local"}) == {"ok": True, "text": "OK"}
    assert r({"op": "test", "kind": "ha", "url": "u", "token": "typed"})["ok"]
    assert seen == [("ha.local", "stored"), ("u", "typed")]
    monkeypatch.setattr(sl, "read_old_hub_token", lambda: None)
    assert not r({"op": "hub_import"})["ok"]
    monkeypatch.setattr(sl, "read_old_hub_token", lambda: "old")
    assert r({"op": "hub_import"})["ok"] and store["hub-token"] == "old"
