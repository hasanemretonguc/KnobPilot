"""Serial link to the knob: newline-delimited JSON over the ESP32-S3 USB-Serial-JTAG port."""
from __future__ import annotations

import json
import logging
import threading
import time
from typing import Callable, Optional

import serial
from serial.tools import list_ports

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
    """Owns the serial port, reconnects on unplug, and delivers parsed messages to on_message."""

    def __init__(self, on_message: Callable[[dict], None], on_connect: Callable[[], None]):
        self._on_message = on_message
        self._on_connect = on_connect
        self._ser: Optional[serial.Serial] = None
        self._lock = threading.Lock()
        self._stop = threading.Event()
        self.connected = False
        self.port: Optional[str] = None

    def start(self) -> None:
        threading.Thread(target=self._run, name="serial", daemon=True).start()

    def stop(self) -> None:
        self._stop.set()

    def send(self, msg: dict) -> bool:
        data = (json.dumps(msg, ensure_ascii=False, separators=(",", ":")) + "\n").encode()
        with self._lock:
            if not self._ser:
                return False
            try:
                self._ser.write(data)
                return True
            except (serial.SerialException, OSError) as e:
                log.warning("write failed: %s", e)
                self._close()
                return False

    def _close(self) -> None:
        if self._ser:
            try:
                self._ser.close()
            except Exception:
                pass
        self._ser = None
        if self.connected:
            log.info("disconnected")
        self.connected = False

    def _run(self) -> None:
        last_warning = None
        while not self._stop.is_set():
            port, warning = find_port()
            if not port:
                if warning and warning != last_warning:
                    log.warning(warning)
                last_warning = warning
                time.sleep(1.5)
                continue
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
                continue
            with self._lock:
                self._ser = ser
            self.port = port
            self.connected = True
            log.info("connected on %s", port)
            self._on_connect()
            self._read_loop(ser)
            with self._lock:
                self._close()
            time.sleep(1.0)

    _last_rescue = 0.0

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

    def _read_loop(self, ser: serial.Serial) -> None:
        buf = b""
        while not self._stop.is_set():
            try:
                # read(512) would wait for 512 bytes or the 0.5 s timeout: a 50-byte knob event arrived
                # half a second late. Block for the first byte, then take whatever is already there.
                chunk = ser.read(ser.in_waiting or 1)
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
                        if "DOWNLOAD(" in text:
                            self._reset_from_download(ser)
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
