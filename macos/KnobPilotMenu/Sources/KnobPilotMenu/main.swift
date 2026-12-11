import AppKit
import SwiftUI

@MainActor final class AppDelegate: NSObject, NSApplicationDelegate, NSMenuDelegate {
    let status = StatusModel()
    let item = NSStatusBar.system.statusItem(withLength: NSStatusItem.variableLength)
    let menu = NSMenu()
    let linkLine = NSMenuItem(), haLine = NSMenuItem(), axLine = NSMenuItem()
    var window: NSWindow?
    var pane: SettingsPane = .general

    func applicationDidFinishLaunching(_ n: Notification) {
        installMainMenu()
        item.button?.image = Self.glyph()
        item.button?.toolTip = "KnobPilot"
        for i in [linkLine, haLine] { i.isEnabled = false }
        axLine.target = self; axLine.action = #selector(openAccessibility)
        let settings = NSMenuItem(title: "Settings…", action: #selector(openSettings), keyEquivalent: ",")
        settings.target = self
        let restart = NSMenuItem(title: "Restart daemon", action: #selector(restartDaemon), keyEquivalent: "")
        restart.target = self
        let logs = NSMenuItem(title: "Open logs", action: #selector(openLogs), keyEquivalent: "")
        logs.target = self
        let quit = NSMenuItem(title: "Quit menu app", action: #selector(NSApplication.terminate(_:)), keyEquivalent: "q")
        [linkLine, haLine, axLine, .separator(), settings, .separator(), restart, logs, .separator(), quit].forEach { menu.addItem($0) }
        menu.delegate = self
        item.menu = menu
        LoginItem.applyDefaultOnce()
        status.start()
        refreshMenu()
        status.onChange = { [weak self] in self?.refreshMenu() }
        if CommandLine.arguments.contains("--settings") { openSettings() }
        if let i = CommandLine.arguments.firstIndex(of: "--snapshot"), i + 1 < CommandLine.arguments.count {
            snapshot(dir: CommandLine.arguments[i + 1])
        }
    }

    func menuNeedsUpdate(_ menu: NSMenu) { status.refresh(); refreshMenu() }
    func refreshMenu() {
        linkLine.title = status.linkLine
        haLine.title = status.haLine
        axLine.title = status.axLine
        axLine.isEnabled = status.accessibility != true
        axLine.action = status.accessibility == true ? nil : #selector(openAccessibility)
    }

    @objc func openAccessibility() { SystemPane.open(.accessibility) }
    @objc func restartDaemon() { DispatchQueue.global().async { Daemon.restart() } }
    @objc func openLogs() { NSWorkspace.shared.open(Daemon.logURL) }
    @objc func openSettings() { show(nil) }

    func show(_ p: SettingsPane?) {
        if window == nil {
            let w = NSWindow(contentViewController: NSHostingController(rootView: SettingsView(status: status)))
            w.title = "KnobPilot Settings"
            w.styleMask = [.titled, .closable, .miniaturizable, .resizable, .fullSizeContentView]
            w.setContentSize(NSSize(width: 720, height: 520))
            w.isReleasedWhenClosed = false
            w.center()
            window = w
        }
        NSApp.activate(ignoringOtherApps: true)
        window?.makeKeyAndOrderFront(nil)
    }

    /// Developer aid: `KnobPilotMenu --snapshot DIR` renders every Settings pane to DIR/kpmenu-<pane>.png and exits
    /// (works without the Screen Recording permission that screencapture needs).
    func snapshot(dir: String) {
        var wins: [NSWindow] = []
        for (n, p) in SettingsPane.allCases.enumerated() {
            let w = NSWindow(contentViewController: NSHostingController(rootView: SettingsView(status: status, initial: p)))
            w.styleMask = [.titled, .closable, .resizable, .fullSizeContentView]
            w.setContentSize(NSSize(width: 720, height: 520))
            w.setFrameOrigin(NSPoint(x: 40 + n * 30, y: 80))
            w.makeKeyAndOrderFront(nil)
            wins.append(w)
        }
        DispatchQueue.main.asyncAfter(deadline: .now() + 4) {
            for (w, p) in zip(wins, SettingsPane.allCases) {
                guard let cg = CGWindowListCreateImage(.null, .optionIncludingWindow, CGWindowID(w.windowNumber), [.boundsIgnoreFraming]) else { continue }
                try? NSBitmapImageRep(cgImage: cg).representation(using: .png, properties: [:])?.write(to: URL(fileURLWithPath: "\(dir)/kpmenu-\(p.rawValue).png"))
            }
            NSApp.terminate(nil)
        }
    }

    /// Knob glyph: a ring with an indicator tick at 12 o'clock, template so it follows the menu bar appearance.
    static func glyph() -> NSImage {
        let img = NSImage(size: NSSize(width: 18, height: 18), flipped: false) { _ in
            NSColor.black.set()
            let ring = NSBezierPath(ovalIn: NSRect(x: 2, y: 2, width: 14, height: 14))
            ring.lineWidth = 1.6
            ring.stroke()
            let tick = NSBezierPath()
            tick.move(to: NSPoint(x: 9, y: 9.5)); tick.line(to: NSPoint(x: 9, y: 14))
            tick.lineWidth = 1.8; tick.lineCapStyle = .round
            tick.stroke()
            return true
        }
        img.isTemplate = true
        return img
    }

    /// An accessory app has no main menu, so Cmd+V/C/X/A/Z would reach no text field: install an invisible one.
    private func installMainMenu() {
        let main = NSMenu()
        let appItem = NSMenuItem(), app = NSMenu(title: "KnobPilot Menu")
        let pref = NSMenuItem(title: "Settings…", action: #selector(openSettings), keyEquivalent: ",")
        pref.target = self
        app.addItem(pref)
        appItem.submenu = app; main.addItem(appItem)
        let editItem = NSMenuItem(), edit = NSMenu(title: "Edit")
        edit.addItem(withTitle: "Undo", action: Selector(("undo:")), keyEquivalent: "z")
        edit.addItem(withTitle: "Redo", action: Selector(("redo:")), keyEquivalent: "Z")
        edit.addItem(.separator())
        edit.addItem(withTitle: "Cut", action: #selector(NSText.cut(_:)), keyEquivalent: "x")
        edit.addItem(withTitle: "Copy", action: #selector(NSText.copy(_:)), keyEquivalent: "c")
        edit.addItem(withTitle: "Paste", action: #selector(NSText.paste(_:)), keyEquivalent: "v")
        edit.addItem(withTitle: "Select All", action: #selector(NSText.selectAll(_:)), keyEquivalent: "a")
        editItem.submenu = edit; main.addItem(editItem)
        let winItem = NSMenuItem(), win = NSMenu(title: "Window")
        win.addItem(withTitle: "Close", action: #selector(NSWindow.performClose(_:)), keyEquivalent: "w")
        winItem.submenu = win; main.addItem(winItem)
        NSApp.mainMenu = main
    }
}

enum SystemPane {
    case accessibility, fullDisk
    static func open(_ p: SystemPane) {
        let q = p == .accessibility ? "Privacy_Accessibility" : "Privacy_AllFiles"
        NSWorkspace.shared.open(URL(string: "x-apple.systempreferences:com.apple.preference.security?\(q)")!)
    }
}

let app = NSApplication.shared
let delegate = MainActor.assumeIsolated { AppDelegate() }
app.delegate = delegate
app.setActivationPolicy(.accessory)
app.run()
