"""macOS menu bar item (NSStatusItem) that runs inside the daemon process.

Sharing the process means it reads the live daemon state and reports the Accessibility permission the
daemon really has (the .app launcher's "responsible process"). The daemon's asyncio loop runs in a
worker thread, AppKit owns the main thread. Opt out with `"menubar": false` in config.json or
`knobpilot run --no-menubar`. Not used on Linux. The process is switched to the Accessory activation
policy, so there is no Dock icon.

`build_model()` is plain Python (no AppKit) so it can be tested anywhere.
"""
from __future__ import annotations

import os
import subprocess
import sys
from typing import Any, Optional

from ..paths import CONFIG, LOG

AX_PANE = "x-apple.systempreferences:com.apple.preference.security?Privacy_Accessibility"
LABEL = "com.knobpilot.daemon"

HA_TEXT = {"ok": "last poll OK", "noconf": "not configured", "auth": "token rejected (401/403)",
           "offline": "unreachable", "error": "last poll failed"}


def link_line(connected: bool, transport: str, bat: Optional[dict]) -> str:
    if not connected:
        s = "Knob: disconnected"
    else:
        s = "Knob: connected via " + {"usb": "USB", "wifi": "Wi-Fi"}.get(transport or "", transport or "?")
    pct = (bat or {}).get("pct")
    if connected and isinstance(pct, (int, float)):
        s += ", battery %d%%" % pct
    return s


def ha_line(st: dict) -> str:
    if not st.get("url") and not st.get("token") and st.get("state") == "noconf":
        return "Home Assistant: not configured"
    parts = []
    if not st.get("url"):
        parts.append("no URL in config.json")
    if not st.get("token"):
        parts.append("no token")
    if parts:
        return "Home Assistant: " + ", ".join(parts)
    if not st.get("page"):   # polls only while its page is on screen on the knob
        return "Home Assistant: configured (polls when its page is open)"
    return "Home Assistant: " + HA_TEXT.get(st.get("state"), str(st.get("state")))


def ax_line(trusted: Optional[bool]) -> str:
    return {True: "Accessibility: granted", False: "Accessibility: NOT granted (open settings)",
            None: "Accessibility: unknown"}[trusted]


def build_model(daemon: Any, trusted: Optional[bool]) -> list[dict]:
    """Menu as data: {"title", "action"?} items, "-" for a separator. Actions are method names."""
    dev = daemon.device
    return [
        {"title": link_line(dev.connected, dev.transport, daemon.knob_bat)},
        {"title": ha_line(daemon.ha.status())},
        {"title": "Settings…", "action": "openSettings:", "key": ","},
        {"title": "Set HA token…", "action": "setToken:"},
        {"title": "Open config.json", "action": "openConfig:"},
        "-",
        {"title": ax_line(trusted), "action": "openAX:" if trusted is not True else None},
        "-",
        {"title": "Restart daemon", "action": "restart:"},
        {"title": "Open logs", "action": "openLogs:"},
        {"title": "Quit KnobPilot", "action": "quit:"},
    ]


def _launchctl(*args: str) -> None:
    subprocess.Popen(["launchctl", *args], stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL,
                     start_new_session=True)


def run_with_daemon(daemon: Any) -> None:
    """Runs the daemon loop in a thread and the menu bar on the main thread until either ends."""
    import asyncio
    import threading

    import objc
    from AppKit import (NSAlert, NSAlertFirstButtonReturn, NSApplication, NSApplicationActivationPolicyAccessory,
                        NSBezierPath, NSColor, NSImage, NSMenu, NSMenuItem, NSSecureTextField, NSStatusBar,
                        NSVariableStatusItemLength, NSWorkspace)
    from Foundation import NSMakeRect, NSObject, NSURL

    from . import jog, secrets
    from .ha import TOKEN_NAME

    def glyph() -> Any:
        def draw(rect):
            NSColor.blackColor().set()
            ring = NSBezierPath.bezierPathWithOvalInRect_(NSMakeRect(2.0, 2.0, 14.0, 14.0))
            ring.setLineWidth_(1.6)
            ring.stroke()
            tick = NSBezierPath.bezierPath()   # indicator mark at 12 o'clock
            tick.moveToPoint_((9.0, 9.5))
            tick.lineToPoint_((9.0, 14.0))
            tick.setLineWidth_(1.8)
            tick.setLineCapStyle_(1)
            tick.stroke()
            return True
        img = NSImage.imageWithSize_flipped_drawingHandler_((18.0, 18.0), False, draw)
        img.setTemplate_(True)   # adapts to dark / light menu bars
        return img

    class Controller(NSObject):
        def init(self):
            self = objc.super(Controller, self).init()
            self.settings = None
            self.item = NSStatusBar.systemStatusBar().statusItemWithLength_(NSVariableStatusItemLength)
            self.item.button().setImage_(glyph())
            self.item.button().setToolTip_("KnobPilot")
            self.menu = NSMenu.alloc().init()
            self.menu.setDelegate_(self)
            self.item.setMenu_(self.menu)
            self.menuNeedsUpdate_(self.menu)
            return self

        def menuNeedsUpdate_(self, menu):   # rebuilt each time it opens, so it is always current
            menu.removeAllItems()
            try:
                model = build_model(daemon, jog.trusted())
            except Exception as e:
                model = [{"title": "KnobPilot: status unavailable (%s)" % e}]
            for it in model:
                if it == "-":
                    menu.addItem_(NSMenuItem.separatorItem())
                    continue
                mi = NSMenuItem.alloc().initWithTitle_action_keyEquivalent_(it["title"], it.get("action"), it.get("key", ""))
                if it.get("action"):
                    mi.setTarget_(self)
                else:
                    mi.setEnabled_(False)
                menu.addItem_(mi)

        def setToken_(self, _):
            NSApplication.sharedApplication().activateIgnoringOtherApps_(True)
            alert = NSAlert.alloc().init()
            alert.setMessageText_("Home Assistant access token")
            alert.setInformativeText_("Long-lived token from your HA profile. It is stored in the login Keychain.")
            field = NSSecureTextField.alloc().initWithFrame_(NSMakeRect(0, 0, 320, 24))
            alert.setAccessoryView_(field)
            alert.addButtonWithTitle_("Save")
            alert.addButtonWithTitle_("Cancel")
            alert.window().setInitialFirstResponder_(field)
            if alert.runModal() != NSAlertFirstButtonReturn:
                return
            try:
                secrets.set(TOKEN_NAME, str(field.stringValue()))
            except (ValueError, RuntimeError) as e:
                err = NSAlert.alloc().init()
                err.setMessageText_("Token not saved")
                err.setInformativeText_(str(e))
                err.runModal()

        def openSettings_(self, _):
            from . import settings_window
            if self.settings is None:
                self.settings = settings_window.make(daemon)
            self.settings.show()

        def openConfig_(self, _):
            subprocess.Popen(["open", "-t", str(CONFIG)])

        def openLogs_(self, _):
            subprocess.Popen(["open", str(LOG)])

        def openAX_(self, _):
            NSWorkspace.sharedWorkspace().openURL_(NSURL.URLWithString_(AX_PANE))

        def restart_(self, _):
            _launchctl("kickstart", "-k", "gui/%d/%s" % (os.getuid(), LABEL))

        def quit_(self, _):
            # KeepAlive would relaunch a plain exit, so unload the agent (it comes back at next login).
            _launchctl("bootout", "gui/%d/%s" % (os.getuid(), LABEL))
            NSApplication.sharedApplication().terminate_(None)

    app = NSApplication.sharedApplication()
    app.setActivationPolicy_(NSApplicationActivationPolicyAccessory)   # no Dock icon
    # Cmd+V/C/X/A in the token dialog are routed through the main menu's Edit items; an accessory app has none.
    main, edit_item, edit = NSMenu.alloc().init(), NSMenuItem.alloc().init(), NSMenu.alloc().initWithTitle_("Edit")
    for title, sel, key in (("Cut", "cut:", "x"), ("Copy", "copy:", "c"), ("Paste", "paste:", "v"),
                            ("Select All", "selectAll:", "a"), ("Undo", "undo:", "z")):
        edit.addItemWithTitle_action_keyEquivalent_(title, sel, key)
    edit_item.setSubmenu_(edit)
    main.addItem_(edit_item)
    app.setMainMenu_(main)
    ctl = Controller.alloc().init()   # keep a reference
    app_item, app_menu = NSMenuItem.alloc().init(), NSMenu.alloc().initWithTitle_("KnobPilot")
    pref = app_menu.addItemWithTitle_action_keyEquivalent_("Settings…", "openSettings:", ",")
    pref.setTarget_(ctl)   # Cmd+, while the Settings window is key
    app_item.setSubmenu_(app_menu)
    main.insertItem_atIndex_(app_item, 0)

    def work() -> None:
        try:
            asyncio.run(daemon.run())
        finally:
            app.performSelectorOnMainThread_withObject_waitUntilDone_("terminate:", None, False)

    threading.Thread(target=work, name="daemon", daemon=True).start()
    try:
        app.run()
    except KeyboardInterrupt:
        pass
    del ctl


def enabled(cfg: dict, flag: bool = True) -> bool:
    return sys.platform == "darwin" and flag and cfg.get("menubar", True) is not False
