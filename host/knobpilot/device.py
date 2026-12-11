"""Link to the knob: newline-delimited JSON over the ESP32-S3 USB-Serial-JTAG port, or over Wi-Fi (#18)."""
from __future__ import annotations

import json
import logging
import select
import socket
import threading
import time
from typing import Callable, Optional

import serial
from serial.tools import list_ports

from . import link
from .paths import KNOB_IP

log = logging.getLogger("device")

ESP_VID, ESP_PID = 0x303A, 0x1001     # ESP32-S3 native USB (USB-Serial-JTAG)
CH340_VID, CH340_PID = 0x1A86, 0x7523  # companion ESP32 side: USB-C plugged the other way round


def find_port() -> tuple[Optional[str], Optional[str]]:
    """Returns (port, warning)."""
    wrong_side = None
    for p in list_ports.comports():
        if p.vid == ESP_VID and p.pid == ESP_PID:
            return p.device, None
        if p.vid == CH340_VID and p.pid == CH340_PID:
            wrong_side = p.device
    if wrong_side:
        return None, f"only {wrong_side} found: that is the companion ESP32. Flip the USB-C plug."
    return None, None


class Device:
    """Owns the link to the knob, reconnects on loss, and delivers parsed messages to on_message.

    Two transports carry the same JSON lines (#18): the USB cable (serial) and an authenticated TCP
    socket over Wi-Fi. The cable always wins: while a knob is plugged in we talk over USB (and pair it
    with this computer's key); without one we connect to the address its UDP beacon announced (or
    config "knob_host"), and drop the socket as soon as the cable shows up again."""

    def __init__(self, on_message: Callable[[dict], None], on_connect: Callable[[], None],
                 wifi: bool = True, knob_host: str = ""):
        self._on_message = on_message
        self._on_connect = on_connect
        self._conn = None                 # serial.Serial or socket.socket
        self._lock = threading.Lock()
        self._stop = threading.Event()
        self.connected = False
        self.port: Optional[str] = None   # serial device, or "ip:port" over Wi-Fi
        self.transport: Optional[str] = None   # "usb" / "wifi"
        self.knob_id: Optional[str] = None
        self.wifi = wifi
        self.knob_host = knob_host
        self.beacons = link.BeaconListener()
        self._key: Optional[bytes] = None
        self._tcp_fail_until = 0.0

    def start(self) -> None:
        if self.wifi:
            self.beacons.start()
        threading.Thread(target=self._run, name="device", daemon=True).start()

    def stop(self) -> None:
        self._stop.set()

    @property
    def key(self) -> bytes:
        if self._key is None:
            self._key = link.load_key()
        return self._key

    def send(self, msg: dict) -> bool:
        data = (json.dumps(msg, ensure_ascii=False, separators=(",", ":")) + "\n").encode()
        with self._lock:
            conn = self._conn
            if not conn:
                return False
            try:
                if isinstance(conn, socket.socket):
                    conn.sendall(data)
                else:
                    conn.write(data)
                return True
            except (serial.SerialException, OSError) as e:
                log.warning("write failed: %s", e)
                self._close()
                return False

    def _close(self) -> None:
        if self._conn:
            try:
                if isinstance(self._conn, socket.socket):
                    self._conn.shutdown(socket.SHUT_RDWR)
            except OSError:
                pass
            try:
                self._conn.close()
            except Exception:
                pass
        self._conn = None
        if self.connected:
            log.info("disconnected (%s)", self.transport)
        self.connected = False
        self.transport = None

    def _attach(self, conn, transport: str, port: str) -> None:
        with self._lock:
            self._conn = conn
        self.port = port
        self.transport = transport
        self.connected = True

    def _run(self) -> None:
        last_warning = None
        while not self._stop.is_set():
            port, warning = find_port()
            if port:
                last_warning = None
                self._serial_session(port)
                continue
            addr = self._wifi_target()
            if addr:
                self._tcp_session(addr)
                continue
            if warning and warning != last_warning:
                log.warning(warning)
            last_warning = warning
            time.sleep(1.5)

    # ---------- USB ----------
    def _serial_session(self, port: str) -> None:
        try:
            # Linux raises DTR+RTS on open; leave them asserted. Lowering DTR first (the old
            # dtr=False/rts=False) walks through DTR=0/RTS=1, which is the chip's reset code and
            # restarted the firmware (and its boot animation) on every connect.
            ser = serial.Serial()
            ser.port = port
            ser.baudrate = 115200
            ser.timeout = 0.5
            ser.dtr = True
            ser.rts = True
            ser.open()
        except (serial.SerialException, OSError) as e:
            log.debug("open %s failed: %s", port, e)
            time.sleep(1.5)
            return
        self._attach(ser, "usb", port)
        log.info("connected on %s (USB)", port)
        # Pair over the cable: the knob only accepts Wi-Fi hosts that prove they hold this key.
        self.send({"t": "pair", "key": self.key.hex()})
        self._on_connect()

        def read() -> bytes:
            return ser.read(ser.in_waiting or 1)

        self._read_loop(read, on_raw=lambda text: self._check_download(ser, text))
        with self._lock:
            self._close()
        time.sleep(1.0)

    _last_rescue = 0.0

    def _check_download(self, ser: serial.Serial, text: str) -> None:
        if "DOWNLOAD(" in text:
            self._reset_from_download(ser)

    def _reset_from_download(self, ser: serial.Serial) -> None:
        """The chip came up in the ROM download mode (no firmware running, blank screen).
        Pulse RTS with DTR released: that is esptool's hard reset, it boots the app normally."""
        now = time.monotonic()
        if now - self._last_rescue < 30:
            return
        self._last_rescue = now
        log.warning("knob is in download mode; resetting it into the firmware")
        try:
            ser.dtr = False
            ser.rts = True
            time.sleep(0.1)
            ser.rts = False
        except (serial.SerialException, OSError) as e:
            log.warning("reset failed: %s", e)

    # ---------- Wi-Fi ----------
    def _wifi_target(self) -> Optional[tuple[str, int]]:
        if not self.wifi or time.monotonic() < self._tcp_fail_until:
            return None
        addr = self.beacons.latest()
        if addr:
            return addr
        if self.knob_host:
            host, _, p = self.knob_host.partition(":")
            return host, int(p or link.TCP_PORT)
        ip = self.remembered_ip()
        return (ip, link.TCP_PORT) if ip else None

    @staticmethod
    def remembered_ip() -> Optional[str]:
        try:
            return KNOB_IP.read_text().strip() or None
        except OSError:
            return None

    def remember_ip(self, ip: str) -> None:
        """The knob reports its Wi-Fi address while on the cable; keep it for when the beacon is blocked."""
        if ip and ip != self.remembered_ip():
            try:
                KNOB_IP.write_text(ip)
                log.info("knob Wi-Fi address: %s", ip)
            except OSError:
                pass

    def _tcp_session(self, addr: tuple[str, int]) -> None:
        try:
            sock = socket.create_connection(addr, timeout=3)
        except OSError as e:
            log.debug("connect %s:%d failed: %s", addr[0], addr[1], e)
            self._tcp_fail_until = time.monotonic() + 3
            return
        sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
        sock.setsockopt(socket.SOL_SOCKET, socket.SO_KEEPALIVE, 1)
        buf = bytearray()
        knob_id = link.handshake(sock, self.key, buf)
        if not knob_id:
            # Right after the cable comes out the knob is still switching over from USB and drops the first
            # attempt: try again soon, and only complain when it keeps happening.
            self._refused = getattr(self, "_refused", 0) + 1
            if self._refused in (3, 20):
                log.warning("knob at %s:%d refused the link key: plug it in with the USB cable once to pair it", *addr)
            sock.close()
            self._tcp_fail_until = time.monotonic() + (4 if self._refused < 10 else 30)
            return
        # Writes may wait a while (the knob renders a full frame, or its radio dozes on battery); reads
        # are polled with select so the cable check below still runs.
        sock.settimeout(15)
        self.knob_id = knob_id
        self._refused = 0
        self._attach(sock, "wifi", f"{addr[0]}:{addr[1]}")
        log.info("connected to %s at %s:%d (Wi-Fi)", knob_id, *addr)
        self._on_connect()
        t_up = time.monotonic()
        state = {"check": t_up, "rx": t_up, "pending": bytes(buf)}

        def read() -> bytes:
            if state["pending"]:
                data, state["pending"] = state["pending"], b""
                return data
            now = time.monotonic()
            if now - state["check"] > 1.5:
                state["check"] = now
                if find_port()[0]:   # the cable came back: it wins
                    log.info("knob plugged in: leaving Wi-Fi for USB")
                    raise OSError("usb")
                # A beacon means the knob restarted (style switch, crash, battery): it has no client, and our
                # socket is dead without a FIN. Do not wait for the 45 s silence timeout.
                if self.beacons.seen_after(t_up + 1.0):
                    log.info("knob restarted: reconnecting")
                    raise OSError("restarted")
            if now - state["rx"] > 45:   # the knob reports its battery every 30 s
                raise OSError("silent")
            if not select.select([sock], [], [], 0.5)[0]:
                return b""
            data = sock.recv(4096)
            if not data:
                raise OSError("closed")
            state["rx"] = now
            return data

        self._read_loop(read)
        with self._lock:
            self._close()

    # ---------- shared ----------
    def _read_loop(self, read: Callable[[], bytes], on_raw: Optional[Callable[[str], None]] = None) -> None:
        buf = b""
        while not self._stop.is_set():
            try:
                # read(512) would wait for 512 bytes or the 0.5 s timeout: a 50-byte knob event arrived
                # half a second late. Block for the first byte, then take whatever is already there.
                chunk = read()
            except (serial.SerialException, OSError):
                return
            if not chunk:
                continue
            buf += chunk
            while b"\n" in buf:
                line, buf = buf.split(b"\n", 1)
                line = line.strip()
                if not line.startswith(b"{"):
                    if line:
                        text = line.decode(errors="replace")
                        crash = any(k in text for k in ("Guru", "panic", "abort", "Backtrace", "task_wdt", "assert", "rst:"))
                        log.log(logging.WARNING if crash else logging.DEBUG, "raw: %s", text)
                        if on_raw:
                            on_raw(text)
                    continue
                try:
                    msg = json.loads(line)
                except ValueError:
                    continue
                try:
                    self._on_message(msg)
                except Exception:
                    log.exception("handler failed for %s", msg)
            if len(buf) > 65536:
                buf = b""
