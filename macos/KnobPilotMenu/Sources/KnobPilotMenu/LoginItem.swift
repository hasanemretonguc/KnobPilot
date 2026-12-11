import Foundation
import ServiceManagement

/// "Open at login" for this menu app (SMAppService.mainApp; needs the app to live in ~/Applications).
enum LoginItem {
    private static let appliedKey = "loginItemDefaultApplied"

    /// First launch only: enable it. Later launches respect the user's choice.
    static func applyDefaultOnce() {
        let d = UserDefaults.standard
        guard !d.bool(forKey: appliedKey) else { return }
        d.set(true, forKey: appliedKey)
        set(true)
    }
    static func set(_ on: Bool) {
        do {
            if on { if SMAppService.mainApp.status != .enabled { try SMAppService.mainApp.register() } }
            else { try SMAppService.mainApp.unregister() }
        } catch { NSLog("login item %@ failed: %@", on ? "register" : "unregister", error.localizedDescription) }
    }
    static var enabled: Bool { SMAppService.mainApp.status == .enabled }
    static var statusText: String {
        switch SMAppService.mainApp.status {
        case .enabled: return "Enabled"
        case .requiresApproval: return "Waiting for approval in System Settings"
        case .notRegistered: return "Not registered"
        case .notFound: return "Not found (run ./build.sh install to put the app in ~/Applications)"
        @unknown default: return "Unknown"
        }
    }
    static func openSystemSettings() { SMAppService.openSystemSettingsLoginItems() }
}
