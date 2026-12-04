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
                # dsrdtr/rtscts off and DTR/RTS deasserted: toggling them on this port resets the chip.
                ser = serial.Serial()
                ser.port = port
                ser.baudrate = 115200
                ser.timeout = 0.5
                ser.dtr = False
                ser.rts = False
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

    def _read_loop(self, ser: serial.Serial) -> None:
        buf = b""
        while not self._stop.is_set():
            try:
                chunk = ser.read(512)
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
