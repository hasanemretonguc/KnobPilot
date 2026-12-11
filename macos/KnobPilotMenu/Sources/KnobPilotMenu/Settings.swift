import SwiftUI
import AppKit

enum SettingsPane: String, Hashable, CaseIterable {
    case general, wifi, homeAssistant, aiLimits
    var title: String { switch self { case .general: "General"; case .wifi: "Wi-Fi"; case .homeAssistant: "Home Assistant"; case .aiLimits: "AI limits" } }
    var icon: String { switch self { case .general: "gearshape"; case .wifi: "wifi"; case .homeAssistant: "house"; case .aiLimits: "gauge.with.dots.needle.50percent" } }
}

struct SettingsView: View {
    @ObservedObject var status: StatusModel
    @State private var pane: SettingsPane?
    init(status: StatusModel, initial: SettingsPane = .general) {
        self.status = status
        _pane = State(initialValue: initial)
    }

    var body: some View {
        NavigationSplitView {
            List(selection: $pane) {
                Section {
                    ForEach([SettingsPane.general, .wifi]) { Label($0.title, systemImage: $0.icon).tag($0) }
                }
                Section("Ports") {
                    ForEach([SettingsPane.homeAssistant, .aiLimits]) { Label($0.title, systemImage: $0.icon).tag($0) }
                }
            }
            .navigationSplitViewColumnWidth(190)
        } detail: {
            switch pane ?? .general {
            case .general: GeneralPane(status: status)
            case .wifi: WifiPane(status: status)
            case .homeAssistant: HomeAssistantPane()
            case .aiLimits: AILimitsPane()
            }
        }
        .frame(minWidth: 680, minHeight: 460)
    }
}

extension SettingsPane: Identifiable { var id: String { rawValue } }

/// Small status line used under buttons: green for success, red for failure, grey otherwise.
struct Msg: Equatable { var text = ""; var ok: Bool? = nil }
struct MsgText: View {
    let m: Msg
    var body: some View {
        if !m.text.isEmpty {
            Text(m.text).font(.callout).textSelection(.enabled)
                .foregroundStyle(m.ok == true ? Color.green : m.ok == false ? Color.red : Color.secondary)
        }
    }
}

// MARK: - General

private struct GeneralPane: View {
    @ObservedObject var status: StatusModel
    @State private var login = LoginItem.enabled
    var body: some View {
        Form {
            Section("Connection") {
                LabeledContent("Knob", value: status.linkLine.replacingOccurrences(of: "Knob: ", with: ""))
                LabeledContent("Daemon", value: status.reachable ? "running" : "not running")
                LabeledContent("Home Assistant", value: status.haLine.replacingOccurrences(of: "Home Assistant: ", with: ""))
            }
            Section("Permissions") {
                LabeledContent("Accessibility", value: status.accessibility == true ? "Granted" : status.accessibility == false ? "Not granted" : "Unknown (daemon not running)")
                HStack {
                    Button("Open Accessibility Settings") { SystemPane.open(.accessibility) }
                    Button("Open Full Disk Access Settings") { SystemPane.open(.fullDisk) }
                }
                Text("The knob presses media keys and moves the mouse through Accessibility, and notification mirroring reads the Notification Center database (Full Disk Access, which macOS does not let an app check). Both permissions belong to /Applications/KnobPilot.app, the daemon's launcher, not to this menu app. Full Disk Access applies after a daemon restart.")
                    .font(.callout).foregroundStyle(.secondary)
            }
            Section("Startup") {
                Toggle("Open KnobPilot Menu at login", isOn: Binding(get: { login }, set: { login = $0; LoginItem.set($0); login = LoginItem.enabled }))
                Text("Login item: \(LoginItem.statusText)").font(.callout).foregroundStyle(.secondary)
                if LoginItem.statusText.hasPrefix("Waiting") { Button("Open Login Items Settings") { LoginItem.openSystemSettings() } }
                LabeledContent("Daemon agent", value: agentText)
                HStack {
                    Button("Restart daemon") { DispatchQueue.global().async { Daemon.restart() } }
                    Button("Open logs") { NSWorkspace.shared.open(Daemon.logURL) }
                }
                if status.agentRunAtLoad == nil {
                    Text("Daemon service not installed: run `knobpilot install-service`.").font(.callout).foregroundStyle(.secondary)
                }
            }
        }
        .formStyle(.grouped)
        .navigationTitle("General")
    }
    private var agentText: String {
        let loaded = status.agentLoaded ? "loaded" : "not loaded"
        switch status.agentRunAtLoad {
        case .some(true): return loaded + ", starts at login"
        case .some(false): return loaded + ", does not start at login"
        case .none: return "not installed"
        }
    }
}

// MARK: - Wi-Fi

struct SavedNet: Identifiable, Hashable { let ssid: String; let cur: Bool; var id: String { ssid } }
struct ScanAP: Identifiable, Hashable { let ssid: String; let rssi: Int; let locked: Bool; let saved: Bool; var id: String { ssid }
    var bars: Int { rssi >= -60 ? 4 : rssi >= -70 ? 3 : rssi >= -80 ? 2 : 1 }
}

@MainActor
final class WifiModel: ObservableObject {
    @Published var saved: [SavedNet] = []
    @Published var aps: [ScanAP] = []
    @Published var state = ""
    @Published var rssi: Int?
    @Published var cached = false
    @Published var cachedNote = ""
    @Published var msg = Msg()
    @Published var busy = false
    var live: Bool { !cached }

    func send(_ m: [String: Any], scan: Bool = false) async {
        busy = true; defer { busy = false }
        guard let r = await Daemon.request(["op": "wifi", "msg": m], timeout: scan ? 12 : 7) else {
            msg = Msg(text: "Daemon not running.", ok: false); return
        }
        parse(r, scan: scan)
    }

    private func parse(_ r: [String: Any], scan: Bool) {
        if let nets = r["nets"] as? [[String: Any]] {
            saved = nets.map { SavedNet(ssid: $0["ssid"] as? String ?? "", cur: $0["cur"] as? Bool ?? (($0["cur"] as? NSNumber)?.intValue == 1)) }
        }
        cached = r["nets_cached"] as? Bool ?? false
        cachedNote = cached ? Self.cachedNote(r["nets_ts"] as? Double) : ""
        state = r["state"] as? String ?? ""
        rssi = (r["rssi"] as? NSNumber)?.intValue
        guard r["ok"] as? Bool == true else {
            msg = Msg(text: r["error"] as? String ?? "failed", ok: false); return
        }
        if scan {
            if let e = r["err"] as? String, !e.isEmpty { msg = Msg(text: "Scan failed: \(e)", ok: false); return }
            aps = (r["aps"] as? [[String: Any]] ?? []).map {
                ScanAP(ssid: $0["ssid"] as? String ?? "", rssi: ($0["rssi"] as? NSNumber)?.intValue ?? -100,
                       locked: ($0["auth"] as? String ?? "open") != "open", saved: ($0["saved"] as? NSNumber)?.boolValue ?? false)
            }.filter { !$0.ssid.isEmpty }
            msg = Msg(text: aps.isEmpty ? "No networks found." : "", ok: nil)
        } else { msg = Msg() }
    }

    static func cachedNote(_ ts: Double?) -> String {
        guard let ts else { return "last seen over USB" }
        let age = Int(Date().timeIntervalSince1970 - ts)
        if age < 90 { return "last seen over USB just now" }
        if age < 5400 { return "last seen over USB \(age / 60) min ago" }
        if age < 172800 { return "last seen over USB \(age / 3600) h ago" }
        return "last seen over USB \(age / 86400) days ago"
    }

    func forgetAll() async {
        busy = true
        for n in saved { _ = await Daemon.request(["op": "wifi", "msg": ["forget": n.ssid]], timeout: 7) }
        busy = false
        await send([:])
    }
}

private struct WifiPane: View {
    @ObservedObject var status: StatusModel
    @StateObject private var m = WifiModel()
    @State private var selected: String?
    @State private var ssid = ""
    @State private var password = ""

    var body: some View {
        Form {
            Section {
                Text(stateLine).foregroundStyle(.secondary)
                if !m.msg.text.isEmpty { MsgText(m: m.msg) }
            }
            Section("Saved networks") {
                if m.saved.isEmpty { Text("None").foregroundStyle(.secondary) }
                List(m.saved, selection: $selected) { n in
                    HStack {
                        Image(systemName: n.cur && m.live ? "circle.fill" : "circle").font(.system(size: 7))
                            .foregroundStyle(n.cur && m.live ? Color.green : Color.secondary.opacity(0.4))
                        Text(n.ssid)
                        if n.cur && m.live { Text(curText).foregroundStyle(.secondary) }
                    }.tag(n.ssid)
                }
                .frame(minHeight: 70, maxHeight: 120)
                if m.cached { Text(m.cachedNote).font(.callout).foregroundStyle(.secondary) }
                HStack {
                    Button("Forget selected") { if let s = selected { Task { await m.send(["forget": s]) } } }.disabled(selected == nil || m.busy)
                    Button("Forget all", role: .destructive) { Task { await m.forgetAll() } }.disabled(m.saved.isEmpty || m.busy)
                    Spacer()
                    Button("Refresh") { Task { await m.send([:]) } }.disabled(m.busy)
                }
            }
            Section("Nearby networks") {
                if m.aps.isEmpty { Text("Press Scan (knob on the USB cable).").foregroundStyle(.secondary) }
                List(m.aps, selection: Binding(get: { nil as String? }, set: { if let s = $0 { ssid = s; password = "" } })) { a in
                    HStack {
                        Image(systemName: "wifi", variableValue: Double(a.bars) / 4).frame(width: 22)
                        Text(a.ssid)
                        if a.locked { Image(systemName: "lock.fill").font(.caption).foregroundStyle(.secondary) }
                        if a.saved { Text("saved").font(.caption).foregroundStyle(.green) }
                        Spacer()
                        Text("\(a.rssi) dBm").foregroundStyle(.secondary).font(.callout)
                    }.tag(a.ssid)
                }
                .frame(minHeight: 90, maxHeight: 150)
                HStack { Spacer(); Button(m.busy ? "Scanning…" : "Scan") { Task { await m.send(["scan": 1], scan: true) } }.disabled(m.busy) }
            }
            Section("Add or update a network") {
                TextField("Network name (SSID)", text: $ssid)
                SecureField("Password (empty = open network)", text: $password)
                HStack {
                    Button("Save to knob") {
                        let s = ssid.trimmingCharacters(in: .whitespaces)
                        guard !s.isEmpty else { m.msg = Msg(text: "Enter the network name.", ok: false); return }
                        Task { await m.send(["ssid": s, "pass": password]); password = "" }
                    }.disabled(m.busy)
                    Button("Wi-Fi off (USB only)") { Task { await m.send(["off": 1]) } }.disabled(m.busy)
                }
                Text("The knob only accepts Wi-Fi changes over the USB cable. It keeps up to 5 networks and joins the strongest one in range.")
                    .font(.callout).foregroundStyle(.secondary)
            }
        }
        .formStyle(.grouped)
        .navigationTitle("Wi-Fi")
        .task { await m.send([:]) }
    }

    private var stateLine: String {
        if !status.reachable { return "Daemon not running." }
        if m.cached { return "Linked over \(status.transport == "wifi" ? "Wi-Fi" : "?"); the knob changes networks over USB only." }
        let names = ["off": "off (USB only)", "connecting": "connecting…", "up": "connected", "linked": "connected, host linked"]
        return "State: " + (names[m.state] ?? (m.state.isEmpty ? "unknown" : m.state))
    }
    private var curText: String {
        (m.state == "up" || m.state == "linked") ? "connected" + (m.rssi.map { ", \($0) dBm" } ?? "") : "connecting…"
    }
}

// MARK: - Home Assistant

private struct HomeAssistantPane: View {
    @State private var url = ""
    @State private var label = "knob"
    @State private var poll = "3"
    @State private var printerOn = false
    @State private var printerLabel = "knob_printer"
    @State private var token = ""
    @State private var hasToken = false
    @State private var msg = Msg()

    var body: some View {
        Form {
            Section("Server") {
                TextField("URL", text: $url, prompt: Text("http://homeassistant.local:8123"))
                TextField("Label prefix", text: $label)
                TextField("Poll interval (s)", text: $poll)
                Toggle("Printer page", isOn: $printerOn)
                if printerOn { TextField("Printer label prefix", text: $printerLabel) }
            }
            Section("Access token") {
                SecureField("Long-lived token", text: $token, prompt: Text(hasToken ? "stored in Keychain (type to replace)" : "paste token"))
                Text(hasToken ? "A token is stored in the login Keychain." : "No token yet. Create a long-lived token in your Home Assistant profile.")
                    .font(.callout).foregroundStyle(.secondary)
            }
            Section {
                HStack {
                    Button("Save") { Task { await save() } }.keyboardShortcut(.defaultAction)
                    Button("Test") { Task { await test() } }
                    Button("Remove token", role: .destructive) { Task { await removeToken() } }.disabled(!hasToken)
                }
                MsgText(m: msg)
            }
        }
        .formStyle(.grouped)
        .navigationTitle("Home Assistant")
        .task { await load() }
    }

    private func load() async {
        let ha = Daemon.readConfig()["ha"] as? [String: Any] ?? [:]
        let pr = ha["printer"] as? [String: Any] ?? [:]
        url = ha["url"] as? String ?? ""
        label = (ha["label"] as? String).flatMap { $0.isEmpty ? nil : $0 } ?? "knob"
        poll = (ha["poll_s"] as? NSNumber).map { "\($0)" } ?? "3"
        printerOn = pr["enabled"] as? Bool ?? false
        printerLabel = (pr["label"] as? String).flatMap { $0.isEmpty ? nil : $0 } ?? "knob_printer"
        hasToken = (await Daemon.request(["op": "secret", "action": "has", "name": "ha-token"]))?["has"] as? Bool ?? false
    }

    private func save() async {
        do {
            let u = try Daemon.normalizeURL(url, allowEmpty: true)
            guard let p = Double(poll), (1...300).contains(p) else { throw SimpleError("Poll interval must be between 1 and 300 seconds.") }
            let t = token.trimmingCharacters(in: .whitespacesAndNewlines)
            if !t.isEmpty {
                let r = await Daemon.request(["op": "secret", "action": "set", "name": "ha-token", "value": t])
                guard r?["ok"] as? Bool == true else { throw SimpleError("Token not saved: " + (r?["error"] as? String ?? "daemon not running")) }
                token = ""; hasToken = true
            }
            try Daemon.updateConfig(section: "ha", values: [
                "url": u, "label": label.trimmingCharacters(in: .whitespaces).isEmpty ? "knob" : label.trimmingCharacters(in: .whitespaces),
                "poll_s": p == p.rounded() ? Int(p) : p,
                "printer": ["enabled": printerOn, "label": printerLabel.trimmingCharacters(in: .whitespaces).isEmpty ? "knob_printer" : printerLabel.trimmingCharacters(in: .whitespaces)],
            ])
            url = u
            let applied = await Daemon.request(["op": "apply_config"]) != nil
            msg = Msg(text: applied ? "Saved and applied." : "Saved. The daemon is not running; it reads this at start.", ok: true)
        } catch { msg = Msg(text: "Not saved: \(error.localizedDescription)", ok: false) }
    }

    private func test() async {
        msg = Msg(text: "Testing…")
        let r = await Daemon.request(["op": "test", "kind": "ha", "url": url, "token": token], timeout: 10)
        guard let r else { msg = Msg(text: "Daemon not running.", ok: false); return }
        msg = Msg(text: ((r["ok"] as? Bool == true) ? "OK: " : "Failed: ") + (r["text"] as? String ?? r["error"] as? String ?? ""), ok: r["ok"] as? Bool)
    }

    private func removeToken() async {
        _ = await Daemon.request(["op": "secret", "action": "delete", "name": "ha-token"])
        hasToken = false; token = ""
        _ = await Daemon.request(["op": "apply_config"])
        msg = Msg(text: "Token removed.", ok: nil)
    }
}

// MARK: - AI limits

private struct AILimitsPane: View {
    @State private var url = ""
    @State private var token = ""
    @State private var hasToken = false
    @State private var msg = Msg()

    var body: some View {
        Form {
            Section("Usage hub") {
                TextField("Hub URL", text: $url, prompt: Text("https://hub.example.com"))
                SecureField("Hub token", text: $token, prompt: Text(hasToken ? "stored in Keychain (type to replace)" : "paste token"))
                Text("Create the token in Hub → Settings → Devices & tokens with the scope \"Read usage limits\". It is stored in the login Keychain only.")
                    .font(.callout).foregroundStyle(.secondary)
            }
            Section {
                HStack {
                    Button("Save") { Task { await save() } }.keyboardShortcut(.defaultAction)
                    Button("Test") { Task { await test() } }
                    Button("Remove token", role: .destructive) { Task { await remove() } }.disabled(!hasToken)
                }
                Button("Import from old KnobLink Companion") { Task { await importOld() } }
                MsgText(m: msg)
            }
            Section("Per-account selection") {
                Text("AI limits on the knob are not built yet (phase 3). For now these fields only store the hub address and token; choosing tools and 5 h / Week windows arrives with it.")
                    .font(.callout).foregroundStyle(.secondary)
            }
        }
        .formStyle(.grouped)
        .navigationTitle("AI limits")
        .task { await load() }
    }

    private func load() async {
        url = (Daemon.readConfig()["hub"] as? [String: Any])?["url"] as? String ?? ""
        hasToken = (await Daemon.request(["op": "secret", "action": "has", "name": "hub-token"]))?["has"] as? Bool ?? false
    }

    private func save() async {
        do {
            let u = try Daemon.normalizeURL(url, allowEmpty: true)
            let t = token.trimmingCharacters(in: .whitespacesAndNewlines)
            if !t.isEmpty {
                let r = await Daemon.request(["op": "secret", "action": "set", "name": "hub-token", "value": t])
                guard r?["ok"] as? Bool == true else { throw SimpleError("Token not saved: " + (r?["error"] as? String ?? "daemon not running")) }
                token = ""; hasToken = true
            }
            try Daemon.updateConfig(section: "hub", values: ["url": u])
            url = u
            msg = Msg(text: "Saved.", ok: true)
        } catch { msg = Msg(text: "Not saved: \(error.localizedDescription)", ok: false) }
    }

    private func test() async {
        msg = Msg(text: "Testing…")
        guard let r = await Daemon.request(["op": "test", "kind": "hub", "url": url, "token": token], timeout: 10) else {
            msg = Msg(text: "Daemon not running.", ok: false); return
        }
        msg = Msg(text: ((r["ok"] as? Bool == true) ? "OK: " : "Failed: ") + (r["text"] as? String ?? r["error"] as? String ?? ""), ok: r["ok"] as? Bool)
    }

    private func remove() async {
        _ = await Daemon.request(["op": "secret", "action": "delete", "name": "hub-token"])
        hasToken = false; token = ""
        msg = Msg(text: "Token removed.", ok: nil)
    }

    private func importOld() async {
        guard let r = await Daemon.request(["op": "hub_import"], timeout: 30) else { msg = Msg(text: "Daemon not running.", ok: false); return }
        if r["ok"] as? Bool == true { hasToken = true; msg = Msg(text: "Imported the old companion's token.", ok: true) }
        else { msg = Msg(text: r["error"] as? String ?? "not imported", ok: false) }
    }
}
