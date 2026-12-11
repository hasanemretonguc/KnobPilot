"""Wi-Fi link (#18): handshake against a fake knob, wrong keys refused, the cable wins."""
import hashlib
import hmac
import json
import secrets
import socket
import threading
import time

import pytest

from knobpilot import device as device_mod
from knobpilot import link


def fake_knob(key: bytes, lines_to_send=(), received=None, accept_any=False):
    """Plays the firmware side of wifi_link.c on a local port; returns (port, thread, server socket)."""
    srv = socket.socket()
    srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    srv.bind(("127.0.0.1", 0))
    srv.listen(1)
    port = srv.getsockname()[1]
    result = {"authed": False}

    def run():
        conn, _ = srv.accept()
        conn.settimeout(5)
        nonce = secrets.token_hex(16)
        conn.sendall((json.dumps({"t": "auth", "v": 1, "id": "kp-test", "n": nonce}) + "\n").encode())
        buf = bytearray()
        ans = json.loads(link.read_line(conn, buf, 5) or b"{}")
        want = hmac.new(key, f"host:{nonce}".encode(), hashlib.sha256).hexdigest()
        if not accept_any and not hmac.compare_digest(want, ans.get("h", "")):
            conn.close()
            return
        proof = hmac.new(key, f"knob:{ans['n']}".encode(), hashlib.sha256).hexdigest()
        conn.sendall((json.dumps({"t": "auth_ok", "h": proof}) + "\n").encode())
        result["authed"] = True
        for ln in lines_to_send:
            conn.sendall((json.dumps(ln) + "\n").encode())
        try:
            while True:
                line = link.read_line(conn, buf, 3)
                if line is None:
                    break
                if received is not None:
                    received.append(json.loads(line))
        finally:
            conn.close()

    t = threading.Thread(target=run, daemon=True)
    t.start()
    return port, result, srv


def make_device(monkeypatch, tmp_path, key: bytes, port: int, msgs: list, cable=lambda: None):
    monkeypatch.setattr(device_mod, "find_port", lambda: (cable(), None))
    dev = device_mod.Device(on_message=msgs.append, on_connect=lambda: None, wifi=True, knob_host=f"127.0.0.1:{port}")
    dev._key = key
    return dev


def wait(cond, timeout=5.0):
    end = time.monotonic() + timeout
    while time.monotonic() < end:
        if cond():
            return True
        time.sleep(0.05)
    return False


def test_handshake_and_traffic(monkeypatch, tmp_path):
    key = secrets.token_bytes(32)
    got = []
    port, res, srv = fake_knob(key, lines_to_send=[{"t": "hello", "fw": "x"}], received=got)
    msgs = []
    dev = make_device(monkeypatch, tmp_path, key, port, msgs)
    threading.Thread(target=dev._tcp_session, args=(("127.0.0.1", port),), daemon=True).start()
    assert wait(lambda: dev.connected and dev.transport == "wifi")
    assert wait(lambda: msgs and msgs[0]["t"] == "hello")
    assert dev.send({"t": "ping"})
    assert wait(lambda: got and got[0]["t"] == "ping")
    assert res["authed"]
    srv.close()


def test_wrong_key_is_refused(monkeypatch, tmp_path):
    knob_key, host_key = secrets.token_bytes(32), secrets.token_bytes(32)
    port, res, srv = fake_knob(knob_key)
    dev = make_device(monkeypatch, tmp_path, host_key, port, [])
    dev._tcp_session(("127.0.0.1", port))
    assert not dev.connected and not res["authed"]
    srv.close()


def test_host_rejects_impostor_knob(monkeypatch, tmp_path):
    """A box on the LAN that answers the challenge without the key must not be trusted."""
    host_key = secrets.token_bytes(32)
    port, res, srv = fake_knob(secrets.token_bytes(32), accept_any=True)
    dev = make_device(monkeypatch, tmp_path, host_key, port, [])
    dev._tcp_session(("127.0.0.1", port))
    assert not dev.connected
    srv.close()


def test_cable_wins(monkeypatch, tmp_path):
    key = secrets.token_bytes(32)
    port, res, srv = fake_knob(key)
    plugged = {"port": None}
    dev = make_device(monkeypatch, tmp_path, key, port, [], cable=lambda: plugged["port"])
    th = threading.Thread(target=dev._tcp_session, args=(("127.0.0.1", port),), daemon=True)
    th.start()
    assert wait(lambda: dev.connected)
    plugged["port"] = "/dev/fake-usb"
    th.join(timeout=5)
    assert not th.is_alive() and not dev.connected
    srv.close()


def test_key_file_is_private(monkeypatch, tmp_path):
    monkeypatch.setattr(link, "LINK_KEY", tmp_path / "link.key")
    monkeypatch.setattr(link, "ensure_home", lambda: None)
    k1 = link.load_key()
    assert len(k1) == 32 and link.load_key() == k1
    assert (tmp_path / "link.key").stat().st_mode & 0o077 == 0


def test_slow_reader_does_not_drop_link(monkeypatch, tmp_path):
    """A knob busy for a second (full-frame render) must not make a big write fail."""
    key = secrets.token_bytes(32)
    srv = socket.socket()
    srv.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
    srv.bind(("127.0.0.1", 0))
    srv.listen(1)
    port = srv.getsockname()[1]
    total = {"n": 0}

    def run():
        conn, _ = srv.accept()
        conn.setsockopt(socket.SOL_SOCKET, socket.SO_RCVBUF, 4096)
        nonce = secrets.token_hex(16)
        conn.sendall((json.dumps({"t": "auth", "n": nonce, "id": "kp"}) + "\n").encode())
        buf = bytearray()
        ans = json.loads(link.read_line(conn, buf, 5))
        conn.sendall((json.dumps({"t": "auth_ok", "h": link.mac(key, "knob:", ans["n"])}) + "\n").encode())
        time.sleep(1.5)   # stalled: the host's send buffer fills up
        conn.settimeout(3)
        try:
            while True:
                d = conn.recv(65536)
                if not d:
                    break
                total["n"] += len(d)
        except OSError:
            pass

    threading.Thread(target=run, daemon=True).start()
    dev = make_device(monkeypatch, tmp_path, key, port, [])
    threading.Thread(target=dev._tcp_session, args=(("127.0.0.1", port),), daemon=True).start()
    assert wait(lambda: dev.connected)
    chunk = {"t": "art", "d": "x" * 3000}
    assert all(dev.send(chunk) for _ in range(800))   # ~2.4 MB while the knob is not reading
    assert dev.connected
    srv.close()
