"""Wi-Fi link to the knob (#18): pairing key, beacon listener and the HMAC handshake.

The knob listens on TCP 7720 and, while nobody is connected, broadcasts {"t":"beacon"} on UDP 7721.
Both sides prove they hold the key the daemon paired over USB:
    knob -> {"t":"auth","v":1,"id":"kp-xxxxxx","n":<knob nonce>}
    host -> {"t":"auth","h":hex(HMAC(key,"host:"+knob nonce)),"n":<host nonce>}
    knob -> {"t":"auth_ok","h":hex(HMAC(key,"knob:"+host nonce))}
"""
from __future__ import annotations

import hashlib
import hmac
import json
import logging
import os
import secrets
import socket
import threading
import time
from typing import Optional

from .paths import LINK_KEY, ensure_home

log = logging.getLogger("link")

TCP_PORT = 7720
BEACON_PORT = 7721


def load_key() -> bytes:
    """This computer's link key (32 bytes), created on first use. Sent to the knob over USB only."""
    ensure_home()
    try:
        key = bytes.fromhex(LINK_KEY.read_text().strip())
        if len(key) == 32:
            return key
    except (OSError, ValueError):
        pass
    key = secrets.token_bytes(32)
    fd = os.open(LINK_KEY, os.O_WRONLY | os.O_CREAT | os.O_TRUNC, 0o600)
    with os.fdopen(fd, "w") as f:
        f.write(key.hex())
    return key


def mac(key: bytes, prefix: str, nonce: str) -> str:
    return hmac.new(key, (prefix + nonce).encode(), hashlib.sha256).hexdigest()


def host_answer(key: bytes, challenge: dict) -> tuple[dict, str]:
    """Reply to the knob's challenge; returns (message, host nonce to check the knob's proof with)."""
    nonce = secrets.token_hex(16)
    return {"t": "auth", "h": mac(key, "host:", str(challenge.get("n", ""))), "n": nonce}, nonce


def knob_ok(key: bytes, host_nonce: str, reply: dict) -> bool:
    return reply.get("t") == "auth_ok" and hmac.compare_digest(mac(key, "knob:", host_nonce), str(reply.get("h", "")))


class BeaconListener:
    """Remembers where the knob last announced itself (UDP broadcast)."""

    def __init__(self) -> None:
        self._lock = threading.Lock()
        self._addr: Optional[tuple[str, int]] = None
        self._seen = 0.0
        self.knob_id: Optional[str] = None
        self.error: Optional[str] = None

    def start(self) -> None:
        threading.Thread(target=self._run, name="beacon", daemon=True).start()

    def seen_after(self, t: float) -> bool:
        """A beacon arrived after monotonic time t: the knob has no client, so it is not talking to us."""
        with self._lock:
            return self._seen > t

    def latest(self, max_age: float = 15.0) -> Optional[tuple[str, int]]:
        with self._lock:
            return self._addr if self._addr and time.monotonic() - self._seen < max_age else None

    def _run(self) -> None:
        s = socket.socket(socket.AF_INET, socket.SOCK_DGRAM)
        s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEADDR, 1)
        if hasattr(socket, "SO_REUSEPORT"):
            try:
                s.setsockopt(socket.SOL_SOCKET, socket.SO_REUSEPORT, 1)
            except OSError:
                pass
        try:
            s.bind(("", BEACON_PORT))
        except OSError as e:
            self.error = str(e)
            log.warning("cannot listen for knob beacons on UDP %d (%s); set knob_host in config.json", BEACON_PORT, e)
            return
        while True:
            try:
                data, (ip, _) = s.recvfrom(512)
                m = json.loads(data)
            except (OSError, ValueError):
                continue
            if not isinstance(m, dict) or m.get("t") != "beacon":
                continue
            port = int(m.get("port", TCP_PORT))
            with self._lock:
                if self._addr != (ip, port):
                    log.info("knob %s announces itself at %s:%d", m.get("id"), ip, port)
                self._addr, self._seen, self.knob_id = (ip, port), time.monotonic(), m.get("id")


def read_line(sock: socket.socket, buf: bytearray, timeout: float) -> Optional[bytes]:
    """One line from a socket (buf keeps what came after it). None on timeout/close."""
    deadline = time.monotonic() + timeout
    while b"\n" not in buf:
        left = deadline - time.monotonic()
        if left <= 0:
            return None
        sock.settimeout(left)
        try:
            chunk = sock.recv(4096)
        except (socket.timeout, OSError):
            return None
        if not chunk:
            return None
        buf += chunk
    line, _, rest = bytes(buf).partition(b"\n")
    buf[:] = rest
    return line.strip()


def handshake(sock: socket.socket, key: bytes, buf: bytearray) -> Optional[str]:
    """Runs the mutual challenge; returns the knob id, or None if either side failed."""
    try:
        challenge = json.loads(read_line(sock, buf, 5.0) or b"{}")
    except ValueError:
        return None
    if challenge.get("t") != "auth" or "n" not in challenge:
        return None
    answer, nonce = host_answer(key, challenge)
    sock.sendall((json.dumps(answer) + "\n").encode())
    try:
        reply = json.loads(read_line(sock, buf, 5.0) or b"{}")
    except ValueError:
        return None
    return str(challenge.get("id", "knob")) if knob_ok(key, nonce, reply) else None
