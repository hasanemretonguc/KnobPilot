"""Native Settings window (AppKit via PyObjC), opened from the menu bar (Cmd+,). Main thread only.

Ported from the old KnobLink Companion's Settings.swift; all logic lives in settings_logic.py (tested).
"""
from __future__ import annotations

import asyncio
import subprocess
import threading
from typing import Any, Callable

from .. import wifi_view
from . import jog, secrets, settings_logic as sl
from .ha import TOKEN_NAME

AX_PANE = "x-apple.systempreferences:com.apple.preference.security?Privacy_Accessibility"
W, H = 540, 580


def make(daemon: Any):
    import objc
    from AppKit import (NSApplication, NSBackingStoreBuffered, NSButton, NSMakeRect, NSScrollView, NSSecureTextField,
                        NSSwitchButton, NSTableColumn, NSTableView, NSTabView, NSTabViewItem, NSTextField, NSWindow, NSWorkspace,
                        NSWindowStyleMaskClosable, NSWindowStyleMaskMiniaturizable, NSWindowStyleMaskTitled)
    from Foundation import NSObject, NSURL
    from PyObjCTools import AppHelper

    def bg(work: Callable, done: Callable) -> None:
        def run() -> None:
            try:
                r = work()
            except Exception as e:   # shown in the window, never raised into the thread
                r = (False, str(e))
            AppHelper.callAfter(done, r)
        threading.Thread(target=run, daemon=True).start()

    class Page:
        """Absolute-layout helper: rows go top to bottom."""
        def __init__(self, view):
            self.v, self.y = view, H - 80

        def label(self, text, x=20, w=480, h=17, bold=False, grey=False):
            t = NSTextField.labelWithString_(text)
            t.setFrame_(NSMakeRect(x, self.y, w, h))
            if grey:
                from AppKit import NSColor
                t.setTextColor_(NSColor.secondaryLabelColor())
            self.v.addSubview_(t)
            return t

        def note(self, text, lines=2):
            t = self.label(text, h=14 * lines, grey=True)
            t.setLineBreakMode_(0)
            t.setUsesSingleLineMode_(False)
            self.y -= 14 * lines - 17
            return t

        def field(self, caption, value="", secure=False):
            self.label(caption, w=120)
            f = (NSSecureTextField if secure else NSTextField).alloc().initWithFrame_(NSMakeRect(145, self.y - 3, 350, 22))
            f.setStringValue_(value)
            self.v.addSubview_(f)
            self.y -= 30
            return f

        def check(self, title, on, target=None, action=None):
            b = NSButton.alloc().initWithFrame_(NSMakeRect(18, self.y - 2, 480, 20))
            b.setButtonType_(NSSwitchButton)
            b.setTitle_(title)
            b.setState_(1 if on else 0)
            if action:
                b.setTarget_(target)
                b.setAction_(action)
            self.v.addSubview_(b)
            self.y -= 28
            return b

        def buttons(self, *items):   # (title, target, action)
            x, out = 20, []
            for title, tgt, act in items:
                b = NSButton.alloc().initWithFrame_(NSMakeRect(x, self.y - 4, 20 + 8 * len(title), 26))
                b.setTitle_(title)
                b.setBezelStyle_(1)
                b.setTarget_(tgt)
                b.setAction_(act)
                self.v.addSubview_(b)
                x += 28 + 8 * len(title)
                out.append(b)
            self.y -= 34
            return out

    class Rows(NSObject):
        """Data source of a one-column list; rows = [(key, text)]."""
        def init(self):
            self = objc.super(Rows, self).init()
            self.rows = []
            return self

        def numberOfRowsInTableView_(self, tv):
            return len(self.rows)

        def tableView_objectValueForTableColumn_row_(self, tv, col, row):
            return self.rows[row][1]

    class Settings(NSObject):
        def init(self):
            self = objc.super(Settings, self).init()
            mask = NSWindowStyleMaskTitled | NSWindowStyleMaskClosable | NSWindowStyleMaskMiniaturizable
            self.win = NSWindow.alloc().initWithContentRect_styleMask_backing_defer_(
                NSMakeRect(0, 0, W, H), mask, NSBackingStoreBuffered, False)
            self.win.setTitle_("KnobPilot Settings")
            self.win.setReleasedWhenClosed_(False)   # closing must not quit or free the window
            self.win.center()
            tabs = NSTabView.alloc().initWithFrame_(NSMakeRect(0, 0, W, H))
            self.win.setContentView_(tabs)
            for name, build in (("General", self.buildGeneral), ("Wi-Fi", self.buildWifi),
                                ("Home Assistant", self.buildHA), ("AI limits", self.buildAI)):
                item = NSTabViewItem.alloc().initWithIdentifier_(name)
                item.setLabel_(name)
                from AppKit import NSView
                v = NSView.alloc().initWithFrame_(NSMakeRect(0, 0, W, H - 40))
                item.setView_(v)
                tabs.addTabViewItem_(item)
                build(Page(v))
            return self

        @objc.python_method
        def show(self):
            self.refresh()
            self._wifi({})
            NSApplication.sharedApplication().activateIgnoringOtherApps_(True)
            self.win.makeKeyAndOrderFront_(None)

        @objc.python_method
        def refresh(self):
            dev = daemon.device
            from .menubar import ax_line, link_line
            self.link.setStringValue_(link_line(dev.connected, dev.transport, daemon.knob_bat))
            self.ax.setStringValue_(ax_line(jog.trusted()))
            li = sl.login_item_enabled()
            self.login.setState_(1 if li else 0)
            self.login.setEnabled_(li is not None)
            self.loginNote.setStringValue_("" if li is not None else
                                           "Service not installed: run `knobpilot install-service`.")
            self.haToken.setStringValue_("token stored in Keychain" if secrets.get(TOKEN_NAME) else "no token yet")
            self.hubState.setStringValue_("token stored in Keychain" if secrets.get(sl.HUB_TOKEN_NAME) else "no token yet")

        # ------------------------------------------------ General
        @objc.python_method
        def buildGeneral(self, p):
            p.label("Connection", bold=True); p.y -= 22
            self.link = p.label("")
            p.y -= 24
            self.ax = p.label("")
            p.y -= 26
            p.buttons(("Open Accessibility Settings", self, "openAX:"))
            p.note("Accessibility lets the knob press media keys and move the mouse. Grant it to /Applications/KnobPilot.app.")
            p.y -= 14
            p.note(sl.full_disk_access_hint(), 3)
            p.y -= 20
            p.label("Startup", bold=True); p.y -= 22
            self.login = p.check("Open KnobPilot at login", False, self, "toggleLogin:")
            self.loginNote = p.label("", grey=True)
            p.y -= 24
            p.note("The menu bar item runs inside the daemon. Turn it off with \"menubar\": false in config.json "
                   "(restart the daemon). Now Playing and album artwork follow the system automatically; "
                   "there is no setting for them.", 3)
            p.y -= 28
            p.buttons(("Restart daemon", self, "restartDaemon:"))

        def openAX_(self, _):
            NSWorkspace.sharedWorkspace().openURL_(NSURL.URLWithString_(AX_PANE))

        def toggleLogin_(self, sender):
            try:
                sl.set_login_item(sender.state() == 1)
            except OSError as e:
                self.loginNote.setStringValue_("Failed: %s" % e)
                sender.setState_(1 - sender.state())

        def restartDaemon_(self, _):
            import os
            subprocess.Popen(["launchctl", "kickstart", "-k", "gui/%d/%s" % (os.getuid(), sl.LAUNCH_LABEL)],
                             stdout=subprocess.DEVNULL, stderr=subprocess.DEVNULL, start_new_session=True)

        # ------------------------------------------------ Wi-Fi
        @objc.python_method
        def _table(self, p, h, src):
            sv = NSScrollView.alloc().initWithFrame_(NSMakeRect(20, p.y - h + 17, 480, h))
            sv.setHasVerticalScroller_(True)
            sv.setBorderType_(2)
            tv = NSTableView.alloc().initWithFrame_(sv.bounds())
            col = NSTableColumn.alloc().initWithIdentifier_("c")
            col.setWidth_(460)
            tv.addTableColumn_(col)
            tv.setHeaderView_(None)
            tv.setDataSource_(src)
            tv.setDelegate_(self)
            sv.setDocumentView_(tv)
            p.v.addSubview_(sv)
            p.y -= h + 8
            return tv

        @objc.python_method
        def buildWifi(self, p):
            p.label("Saved on the knob (up to 5)", bold=True); p.y -= 22
            self.wifiState = p.label("State: press Refresh")
            p.y -= 24
            self.savedSrc = Rows.alloc().init()
            self.savedTable = self._table(p, 90, self.savedSrc)
            p.buttons(("Forget selected", self, "wifiForget:"), ("Refresh", self, "wifiRefresh:"),
                      ("Forget all", self, "wifiOff:"))
            p.label("Nearby networks", bold=True); p.y -= 22
            self.scanSrc = Rows.alloc().init()
            self.scanTable = self._table(p, 100, self.scanSrc)
            p.buttons(("Scan", self, "wifiScan:"))
            self.ssid = p.field("Network (SSID)")
            self.wpass = p.field("Password", secure=True)
            p.buttons(("Save to knob", self, "wifiSave:"))
            self.wifiMsg = p.label("", grey=True)
            p.y -= 26
            p.note("Changes and scans need the USB cable. Saving a name that is already saved updates its password. "
                   "The knob joins the strongest saved network it can see. Pick a scan result to fill the name.", 3)

        def tableViewSelectionDidChange_(self, note):
            tv = note.object()
            if tv is self.scanTable and tv.selectedRow() >= 0:
                self.ssid.setStringValue_(self.scanSrc.rows[tv.selectedRow()][0])
                self.win.makeFirstResponder_(self.wpass)

        @objc.python_method
        def _wifi(self, msg):
            self.wifiMsg.setStringValue_("scanning..." if msg.get("scan") else "working...")

            def work():
                fut = asyncio.run_coroutine_threadsafe(daemon._wifi_cmd(msg), daemon.loop)
                return fut.result(timeout=12)

            def done(r):
                if isinstance(r, tuple):
                    r = {"ok": False, "error": r[1]}
                if r.get("ok") and "aps" in r:
                    self.scanSrc.rows = wifi_view.scan_rows(r["aps"])
                    self.scanTable.reloadData()
                    self.wifiMsg.setStringValue_("scan failed: %s" % r["err"] if r.get("err") else
                                                 "" if r["aps"] else "no networks found")
                    return
                if r.get("nets") is not None:
                    self.savedSrc.rows = wifi_view.saved_rows(r)
                    self.savedTable.reloadData()
                if r.get("ok"):
                    self.wifiState.setStringValue_("State: %s%s" % (r.get("state"), ", ip " + r["ip"] if r.get("ip") else ""))
                    self.wifiMsg.setStringValue_("")
                elif r.get("link") == "wifi":
                    note = ", " + wifi_view.cached_note(r.get("nets_ts")) if r.get("nets_cached") else ""
                    self.wifiState.setStringValue_("State: linked over Wi-Fi to %s%s" % (r.get("knob"), note))
                    self.wifiMsg.setStringValue_(r.get("error", ""))
                else:
                    self.wifiMsg.setStringValue_(r.get("error", "failed"))
            bg(work, done)

        def wifiRefresh_(self, _):
            self._wifi({})

        def wifiScan_(self, _):
            self._wifi({"scan": 1})

        def wifiOff_(self, _):
            self._wifi({"off": 1})

        def wifiForget_(self, _):
            row = self.savedTable.selectedRow()
            if row < 0:
                self.wifiMsg.setStringValue_("select a saved network first")
                return
            self._wifi({"forget": self.savedSrc.rows[row][0]})

        def wifiSave_(self, _):
            ssid = str(self.ssid.stringValue()).strip()
            if not ssid:
                self.wifiMsg.setStringValue_("enter the network name")
                return
            self._wifi({"ssid": ssid, "pass": str(self.wpass.stringValue())})
            self.wpass.setStringValue_("")

        # ------------------------------------------------ Home Assistant
        @objc.python_method
        def buildHA(self, p):
            v = sl.ha_form_values(sl.read_user_config())
            self.haUrl = p.field("URL", v["url"])
            self.haLabel = p.field("Entity label", v["label"])
            self.haPoll = p.field("Poll interval (s)", str(v["poll_s"]))
            self.haPrinter = p.check("3D printer page enabled", v["printer_on"])
            self.haPrinterLabel = p.field("Printer label", v["printer_label"])
            self.haTokenField = p.field("Access token", "", secure=True)
            self.haToken = p.label("", grey=True)
            p.y -= 30
            p.buttons(("Save", self, "haSave:"), ("Test", self, "haTest:"), ("Remove token", self, "haRemove:"))
            self.haMsg = p.label("")
            p.y -= 24
            p.note("The token goes to the login Keychain, never to config.json. Saving applies at once, no restart.", 2)

        def haSave_(self, _):
            try:
                vals = sl.ha_save_values(str(self.haUrl.stringValue()), str(self.haLabel.stringValue()),
                                         str(self.haPoll.stringValue()), self.haPrinter.state() == 1,
                                         str(self.haPrinterLabel.stringValue()))
                tok = str(self.haTokenField.stringValue()).strip()
                if tok:
                    secrets.set(TOKEN_NAME, tok)
                    self.haTokenField.setStringValue_("")
                sl.update_config("ha", vals)
            except (ValueError, RuntimeError, OSError) as e:
                self.haMsg.setStringValue_("Not saved: %s" % e)
                return
            daemon.apply_config()
            self.refresh()
            self.haMsg.setStringValue_("Saved and applied.")

        def haTest_(self, _):
            url = str(self.haUrl.stringValue())
            tok = str(self.haTokenField.stringValue()).strip() or secrets.get(TOKEN_NAME) or ""
            if not tok:
                self.haMsg.setStringValue_("No token entered or stored.")
                return
            self.haMsg.setStringValue_("testing...")
            bg(lambda: sl.test_ha(url, tok), lambda r: self.haMsg.setStringValue_(("OK: " if r[0] else "Failed: ") + r[1]))

        def haRemove_(self, _):
            secrets.delete(TOKEN_NAME)
            self.refresh()
            self.haMsg.setStringValue_("Token removed.")

        # ------------------------------------------------ AI limits (phase 3 placeholder)
        @objc.python_method
        def buildAI(self, p):
            cfg = sl.read_user_config().get("hub") or {}
            self.hubUrl = p.field("Hub URL", str(cfg.get("url") or "") if isinstance(cfg, dict) else "")
            self.hubTokenField = p.field("Hub token", "", secure=True)
            self.hubState = p.label("", grey=True)
            p.y -= 30
            p.buttons(("Save", self, "hubSave:"), ("Test", self, "hubTest:"), ("Remove token", self, "hubRemove:"))
            p.buttons(("Import from old companion", self, "hubImport:"))
            self.hubMsg = p.label("")
            p.y -= 24
            p.note("AI limits on the knob are not built yet (phase 3). These fields only store the hub address and "
                   "token (Keychain name \"hub-token\") so it works when it ships; per-tool and 5h/Week selection comes then.", 3)

        def hubSave_(self, _):
            try:
                url = sl.normalize_url(str(self.hubUrl.stringValue()), allow_empty=True)
                tok = str(self.hubTokenField.stringValue()).strip()
                if tok:
                    secrets.set(sl.HUB_TOKEN_NAME, tok)
                    self.hubTokenField.setStringValue_("")
                sl.update_config("hub", {"url": url})
            except (ValueError, RuntimeError, OSError) as e:
                self.hubMsg.setStringValue_("Not saved: %s" % e)
                return
            self.refresh()
            self.hubMsg.setStringValue_("Saved.")

        def hubTest_(self, _):
            url = str(self.hubUrl.stringValue())
            tok = str(self.hubTokenField.stringValue()).strip() or secrets.get(sl.HUB_TOKEN_NAME) or ""
            if not tok:
                self.hubMsg.setStringValue_("No token entered or stored.")
                return
            self.hubMsg.setStringValue_("testing...")
            bg(lambda: sl.test_hub(url, tok), lambda r: self.hubMsg.setStringValue_(("OK: " if r[0] else "Failed: ") + r[1]))

        def hubRemove_(self, _):
            secrets.delete(sl.HUB_TOKEN_NAME)
            self.refresh()
            self.hubMsg.setStringValue_("Token removed.")

        def hubImport_(self, _):
            tok = sl.read_old_hub_token()
            if not tok:
                self.hubMsg.setStringValue_("No old companion token in the Keychain (or access was denied).")
                return
            try:
                secrets.set(sl.HUB_TOKEN_NAME, tok)
            except (ValueError, RuntimeError) as e:
                self.hubMsg.setStringValue_("Not imported: %s" % e)
                return
            self.refresh()
            self.hubMsg.setStringValue_("Imported the old companion's token.")

    return Settings.alloc().init()
