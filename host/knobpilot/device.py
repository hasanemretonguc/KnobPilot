"""Link to the knob: newline-delimited JSON over the ESP32-S3 USB-Serial-JTAG port, over Wi-Fi (#18) or over
Bluetooth LE (#31)."""
from __future__ import annotations

import json
import logging
import platform
import select
import socket
import sys
import threading
import time
from typing import Callable, Optional

import serial
from serial.tools import list_ports

from . import ble, link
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

    Three transports carry the same JSON lines (#18, #31): the USB cable (serial), an authenticated TCP
    socket over Wi-Fi and an authenticated BLE connection. The cable always wins: while a knob is plugged
    in we talk over USB (and pair it with this computer's key); without one we take the radio the knob is
    on: Bluetooth when it advertises there (it runs one radio at a time), else the address its UDP beacon
    announced (or config "knob_host"). The cable showing up again drops the wireless link."""

    def __init__(self, on_message: Callable[[dict], None], on_connect: Callable[[], None],
                 wifi: bool = True, knob_host: str = "", bluetooth: bool = True):
        self._on_message = on_message
        self._on_connect = on_connect
        self._conn = None                 # serial.Serial or socket.socket
        self._lock = threading.Lock()
        self._stop = threading.Event()
        self.connected = False
        self.port: Optional[str] = None   # serial device, or "ip:port" over Wi-Fi
        self.transport: Optional[str] = None   # "usb" / "wifi" / "ble"
        self.knob_id: Optional[str] = None
        self.wifi = wifi
        self.knob_host = knob_host
        self.beacons = link.BeaconListener()
        self.bluetooth = bluetooth
        self.ble = ble.BleLink()
        self._ble_fail_until = 0.0
        self._key: Optional[bytes] = None
        self._tcp_fail_until = 0.0
        self._usb_hold_until = 0.0        # `knobpilot flash` borrows the serial port until then
        self._hold_wireless: Optional[str] = None   # meanwhile: carry on over this link (a test)
        self._wrong_side_cb: Optional[Callable[[str], None]] = None
        # While on the cable: an authenticated wireless link kept warm (Wi-Fi socket or BLE connection,
        # whichever radio the knob is on), so pulling the cable switches over at once instead of waiting for
        # a beacon and a new handshake. (conn, knob_id, addr) or None; addr is ("ble", knob_id) for BLE.
        self._standby: Optional[tuple] = None
        self.standby_ready = False

    def hold_usb(self, seconds: float, wireless: Optional[str] = None) -> None:
        """Let go of the USB port for `seconds` (0 = take it back now) so esptool can flash without the
        daemon being stopped: a stopped daemon that nobody restarts is a knob that no longer just works.
        `wireless` "ble"/"wifi"/"any": meanwhile carry on over that link, as if the cable were out (a test of
        the wireless links with the knob on the desk's cable)."""
        self._hold_wireless = wireless if seconds and wireless in ("ble", "wifi", "any") else None
        self._usb_hold_until = time.monotonic() + max(0.0, min(float(seconds), 600.0))
        # The reader thread sees the hold within its 0.5 s read timeout and closes the port itself.

    def _cable_back(self) -> bool:
        """The cable is there to take over (not while a wireless test holds it)."""
        if self.usb_held and self._hold_wireless:
            return False
        return bool(find_port()[0])

    @property
    def usb_held(self) -> bool:
        return time.monotonic() < self._usb_hold_until

    def start(self) -> None:
        if self.wifi:
            self.beacons.start()
        if self.bluetooth:
            self.ble.start()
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
                if isinstance(conn, (socket.socket, ble.BleConn)):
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
                if isinstance(self._conn, (socket.socket, ble.BleConn)):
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
            wl = self._hold_wireless if self.usb_held else None
            if self.usb_held and not wl:
                time.sleep(0.3)
                continue
            port, warning = find_port() if not wl else (None, None)
            if port:
                last_warning = None
                self._serial_session(port)
                sb, self._standby = self._standby, None
                self.standby_ready = False
                if sb and not self.usb_held and not find_port()[0]:
                    log.info("cable out: carrying on over the standby %s link", "Bluetooth" if sb[2][0] == "ble" else "Wi-Fi")
                    if sb[2][0] == "ble":
                        self._ble_session(None, sb[1], ready=sb)
                    else:
                        self._tcp_session(sb[2], ready=sb)
                elif sb:
                    self._close_sock(sb[0])
                continue
            found = self._ble_target() if wl != "wifi" else None
            if found:   # it advertises only while its radio is on Bluetooth: that is where it is now
                self._ble_session(*found)
                continue
            addr = self._wifi_target() if wl != "ble" else None
            if addr:
                self._tcp_session(addr)
                continue
            if warning and warning != last_warning:
                log.warning(warning)
                if self._wrong_side_cb:
                    self._wrong_side_cb(warning)
            last_warning = warning
            self.beacons.arrived.wait(0.75)
            self.ble.arrived.wait(0.75)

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
        standby_stop = threading.Event()
        standby = threading.Thread(target=self._standby_run, args=(standby_stop,), name="standby", daemon=True)
        standby.start()
        # Pair over the cable: the knob only accepts wireless hosts that prove they hold this key. Name and
        # system say who we are on the knob (and on its TF card, #31).
        self.send(pair_message(self.key))
        self._on_connect()

        def read() -> bytes:
            if self.usb_held:
                raise OSError("usb held for flashing")
            return ser.read(ser.in_waiting or 1)

        self._read_loop(read, on_raw=lambda text: self._check_download(ser, text))
        with self._lock:
            self._close()
        standby_stop.set()
        standby.join(timeout=3)
        if not self._standby:
            time.sleep(1.0)

    # ---------- Wi-Fi standby while on the cable ----------
    @staticmethod
    def _close_sock(sock) -> None:
        try:
            sock.shutdown(socket.SHUT_RDWR)
        except OSError:
            pass
        sock.close()

    @staticmethod
    def _readable(conn) -> bool:
        if isinstance(conn, ble.BleConn):
            return conn.pending()
        return bool(select.select([conn], [], [], 0)[0])

    def _standby_target(self) -> Optional[tuple[str, int]]:
        if not self.wifi:
            return None
        if self.knob_host:
            host, _, p = self.knob_host.partition(":")
            return host, int(p or link.TCP_PORT)
        addr = self.beacons.latest()
        if addr:
            return addr
        ip = self.remembered_ip()
        return (ip, link.TCP_PORT) if ip else None

    def _standby_run(self, stop: threading.Event) -> None:
        """Keeps an authenticated socket to the knob while it is on USB. The knob ignores what arrives on it
        while the cable is in, but the pings keep both ends' idle timeouts from closing it."""
        wait = 3.0
        while not stop.wait(wait) and not self._stop.is_set():
            sb = self._standby
            if sb:
                sock = sb[0]
                try:
                    while self._readable(sock):   # drain; the knob sends nothing while on USB
                        if not sock.recv(4096):
                            raise OSError("closed")
                    sock.sendall(b'{"t":"ping"}\n')
                    wait = 5.0
                    continue
                except OSError as e:
                    log.info("%s standby lost (%s)", "Bluetooth" if sb[2][0] == "ble" else "Wi-Fi", e)
                    self._standby = None
                    self.standby_ready = False
                    self._close_sock(sock)
            found = self._ble_target() if not self.usb_held else None
            if found:   # the knob's radio is on Bluetooth
                conn = self.ble.connect(found[0])
                knob_id = link.handshake(conn, self.key, bytearray()) if conn else None
                if knob_id and self.knob_id and knob_id != self.knob_id:   # another knob in range: not ours
                    log.info("Bluetooth standby: %s is not the knob on the cable (%s)", knob_id, self.knob_id)
                    knob_id = None
                if not knob_id or stop.is_set():
                    if conn:
                        conn.close()
                    self._ble_fail_until = time.monotonic() + 10
                    wait = 5.0
                    continue
                conn.settimeout(15)
                self._standby = (conn, knob_id, ("ble", knob_id))
                self.standby_ready = True
                log.info("Bluetooth standby ready (%s): pulling the cable switches over at once", knob_id)
                wait = 5.0
                continue
            addr = self._standby_target()
            if not addr or self.usb_held:
                wait = 5.0
                continue
            try:
                sock = socket.create_connection(addr, timeout=1.5)
            except OSError:
                wait = 10.0
                continue
            sock.setsockopt(socket.IPPROTO_TCP, socket.TCP_NODELAY, 1)
            sock.setsockopt(socket.SOL_SOCKET, socket.SO_KEEPALIVE, 1)
            buf = bytearray()
            knob_id = link.handshake(sock, self.key, buf)
            if not knob_id or stop.is_set():
                # Old firmware refuses Wi-Fi while the cable is in: try again much later.
                self._close_sock(sock)
                wait = 60.0
                continue
            sock.settimeout(15)
            self._standby = (sock, knob_id, addr)
            self.standby_ready = True
            log.info("Wi-Fi standby ready (%s at %s:%d): pulling the cable switches over at once", knob_id, *addr)
            wait = 5.0
        if stop.is_set() and self._standby and (self.usb_held or self._stop.is_set()):
            sb, self._standby = self._standby, None
            self._close_sock(sb[0])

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

    # ---------- Bluetooth (#31) ----------
    def _ble_target(self) -> Optional[tuple]:
        if self.ble.arrived.is_set():   # it just started advertising: earlier failures do not count
            self.ble.arrived.clear()
            self._ble_fail_until = 0.0
        if not self.bluetooth or not self.ble.available or time.monotonic() < self._ble_fail_until:
            return None
        return self.ble.latest(prefer=self.knob_id)

    def _ble_session(self, device, knob_id: str, ready: Optional[tuple] = None) -> None:
        if ready:
            conn = ready[0]
        else:
            conn = self.ble.connect(device)
            if not conn:
                log.debug("Bluetooth connect to %s failed", knob_id)
                self._ble_fail_until = time.monotonic() + 3
                return
            buf = bytearray()
            got = link.handshake(conn, self.key, buf)
            if not got:
                self._refused = getattr(self, "_refused", 0) + 1
                if self._refused in (3, 20):
                    log.warning("knob %s refused the link key over Bluetooth: plug it in with the USB cable once to pair it",
                                knob_id)
                conn.close()
                self._ble_fail_until = time.monotonic() + (4 if self._refused < 10 else 30)
                return
            knob_id = got
            if buf:
                conn.unread(bytes(buf))   # lines that came right after the handshake
        self.knob_id = knob_id
        self._refused = 0
        self._attach(conn, "ble", f"ble:{knob_id}")
        log.info("connected to %s over Bluetooth", knob_id)
        self._on_connect()
        t_up = time.monotonic()
        state = {"check": t_up, "rx": t_up}

        def read() -> bytes:
            now = time.monotonic()
            if now - state["check"] > 1.5:
                state["check"] = now
                if self._cable_back():
                    log.info("knob plugged in: leaving Bluetooth for USB")
                    raise OSError("usb")
                if self.ble.seen_after(t_up + 2.0, knob_id):   # advertising again: it restarted, our link is dead
                    log.info("knob restarted: reconnecting")
                    raise OSError("restarted")
            if now - state["rx"] > 45:
                raise OSError("silent")
            conn.settimeout(0.5)
            try:
                data = conn.recv(4096)
            except socket.timeout:
                return b""
            if not data:
                raise OSError("closed")
            state["rx"] = now
            return data

        self._read_loop(read)
        with self._lock:
            self._close()

    # ---------- Wi-Fi ----------
    def _wifi_target(self) -> Optional[tuple[str, int]]:
        if self.beacons.arrived.is_set():   # it just woke up: the earlier failures were its sleep (#29)
            self.beacons.arrived.clear()
            self._tcp_fail_until = 0.0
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

    def _tcp_session(self, addr: tuple[str, int], ready: Optional[tuple] = None) -> None:
        if ready:   # the standby socket: already authenticated
            sock, knob_id, _ = ready
            self.knob_id = knob_id
            self._refused = 0
            self._attach(sock, "wifi", f"{addr[0]}:{addr[1]}")
            log.info("connected to %s at %s:%d (Wi-Fi)", knob_id, *addr)
            self._on_connect()
            self._tcp_loop(sock, addr, b"")
            return
        try:
            sock = socket.create_connection(addr, timeout=1.5)
        except OSError as e:
            # Nobody there: most likely asleep. Keep knocking (about every 2 s) so a wake is picked up even
            # when a firewall eats the beacon (#29); a beacon that does arrive cuts the pause short.
            log.debug("connect %s:%d failed: %s", addr[0], addr[1], e)
            self.beacons.arrived.wait(0.5)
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
        self._tcp_loop(sock, addr, bytes(buf))

    def _tcp_loop(self, sock: socket.socket, addr: tuple[str, int], pending: bytes) -> None:
        t_up = time.monotonic()
        state = {"check": t_up, "rx": t_up, "pending": pending}

        def read() -> bytes:
            if state["pending"]:
                data, state["pending"] = state["pending"], b""
                return data
            now = time.monotonic()
            if now - state["check"] > 1.5:
                state["check"] = now
                if self._cable_back():   # the cable came back: it wins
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
            except (serial.SerialException, OSError) as e:
                if self.transport == "ble":   # why a wireless link ended: the knob's side is not in our log
                    log.info("Bluetooth link ended: %s", e or type(e).__name__)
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


def pair_message(key: bytes) -> dict:
    """The pair line sent on every cable connect: key, and who this computer is (#31)."""
    name = (socket.gethostname() or platform.node() or "computer").split(".")[0][:31]
    return {"t": "pair", "key": key.hex(), "name": name, "os": "darwin" if sys.platform == "darwin" else "linux"}
