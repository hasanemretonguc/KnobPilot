"""Jog Dial (ports/jog.py): message -> input mapping and the Accessibility guard."""
import logging

from knobpilot.ports import jog


def test_scroll_clockwise_goes_down_and_uses_the_multiplier():
    assert jog.plan({"mode": "scroll_v", "d": 3, "x": 4}) == [("wheel", -12, 0)]
    assert jog.plan({"mode": "scroll_v", "d": -1}) == [("wheel", 1, 0)]
    assert jog.plan({"mode": "scroll_h", "d": 2, "x": 2}) == [("wheel", 0, -4)]


def test_wheel_is_clamped_and_bad_input_ignored():
    assert jog.plan({"mode": "scroll_v", "d": 100, "x": 99}) == [("wheel", -127, 0)]
    assert jog.plan({"mode": "scroll_v", "d": 0}) == []
    assert jog.plan({"mode": "scroll_v", "d": "x"}) == []
    assert jog.plan({"mode": "nope", "d": 1}) == []


def test_zoom_and_frames_keys():
    assert jog.plan({"mode": "zoom", "d": 2}) == [("key", jog.VK_EQUAL, True, 2)]
    assert jog.plan({"mode": "zoom", "d": -1}) == [("key", jog.VK_MINUS, True, 1)]
    assert jog.plan({"mode": "frames", "d": 20}) == [("key", jog.VK_RIGHT, False, jog.MAX_KEYS)]
    assert jog.plan({"mode": "frames", "d": -3}) == [("key", jog.VK_LEFT, False, 3)]


def test_volume_is_relative():
    assert jog.plan({"mode": "volume", "d": 3}) == [("volume", 6)]
    assert jog.plan({"mode": "volume", "d": -2}) == [("volume", -4)]


class FakeInj:
    def __init__(self):
        self.calls = []

    def wheel(self, v, h):
        self.calls.append(("wheel", v, h))

    def key(self, vk, cmd, n):
        self.calls.append(("key", vk, cmd, n))


class FakeDaemon:
    def __init__(self):
        self.vol = []

    def jog_volume(self, d):
        self.vol.append(d)


def test_handle_injects_when_trusted():
    inj, dm = FakeInj(), FakeDaemon()
    jog.handle({"mode": "zoom", "d": 1}, dm, inj, lambda: True)
    jog.handle({"mode": "volume", "d": 1}, dm, inj, lambda: True)
    assert inj.calls == [("key", jog.VK_EQUAL, True, 1)] and dm.vol == [2]


def test_untrusted_drops_input_and_logs_once(caplog):
    inj, dm = FakeInj(), FakeDaemon()
    jog._warned = False
    with caplog.at_level(logging.ERROR, logger="jog"):
        for _ in range(3):
            jog.handle({"mode": "scroll_v", "d": 1}, dm, inj, lambda: False)
    assert inj.calls == []
    assert len(caplog.records) == 1 and "Accessibility" in caplog.text
    jog.handle({"mode": "volume", "d": 1}, dm, inj, lambda: False)   # volume needs no permission
    assert dm.vol == [2]
