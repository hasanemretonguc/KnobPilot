import Foundation
import SwiftUI

/// Live daemon state, polled over the socket every 3 s (and when the menu opens).
@MainActor
final class StatusModel: ObservableObject {
    @Published var reachable = false
    @Published var connected = false
    @Published var transport = ""
    @Published var batteryPct: Int?
    @Published var accessibility: Bool?
    @Published var ha: [String: Any] = [:]
    @Published var agentLoaded = false
    @Published var agentRunAtLoad: Bool?
    private var timer: Timer?
    var onChange: (() -> Void)?

    func start() {
        refresh()
        timer = Timer.scheduledTimer(withTimeInterval: 3, repeats: true) { [weak self] _ in Task { @MainActor in self?.refresh() } }
    }

    func refresh() {
        Task {
            let r = await Daemon.request(["op": "status"], timeout: 2)
            let loaded = await Task.detached { Daemon.agentLoaded() }.value
            apply(r, loaded: loaded)
        }
    }

    private func apply(_ r: [String: Any]?, loaded: Bool) {
        defer { onChange?() }
        agentLoaded = loaded
        agentRunAtLoad = Daemon.agentRunAtLoad()
        guard let r else {
            reachable = false; connected = false; transport = ""; batteryPct = nil; accessibility = nil; ha = [:]
            return
        }
        reachable = true
        connected = r["connected"] as? Bool ?? false
        transport = r["link"] as? String ?? ""
        batteryPct = ((r["knob_battery"] as? [String: Any])?["pct"] as? NSNumber)?.intValue
        accessibility = (r["jog"] as? [String: Any])?["accessibility"] as? Bool
        ha = r["ha"] as? [String: Any] ?? [:]
    }


    // MARK: text (same wording as ports/menubar.py)

    var linkLine: String {
        guard reachable else { return "Daemon: not running" }
        guard connected else { return "Knob: disconnected" }
        var s = "Knob: connected via " + (["usb": "USB", "wifi": "Wi-Fi"][transport] ?? (transport.isEmpty ? "?" : transport))
        if let p = batteryPct, p >= 0 { s += ", battery \(p)%" }
        return s
    }

    var haLine: String {
        guard reachable else { return "Home Assistant: unknown" }
        let url = ha["url"] as? Bool ?? false, token = ha["token"] as? Bool ?? false
        let state = ha["state"] as? String ?? "", page = ha["page"]
        if !url && !token && state == "noconf" { return "Home Assistant: not configured" }
        var parts: [String] = []
        if !url { parts.append("no URL in config.json") }
        if !token { parts.append("no token") }
        if !parts.isEmpty { return "Home Assistant: " + parts.joined(separator: ", ") }
        if page == nil || page is NSNull { return "Home Assistant: configured (polls when its page is open)" }
        let t = ["ok": "last poll OK", "noconf": "not configured", "auth": "token rejected (401/403)",
                 "offline": "unreachable", "error": "last poll failed"]
        return "Home Assistant: " + (t[state] ?? state)
    }

    var axLine: String {
        switch accessibility {
        case .some(true): return "Accessibility: granted"
        case .some(false): return "Accessibility: NOT granted (open settings)"
        case .none: return "Accessibility: unknown"
        }
    }
}
