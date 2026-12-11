import Foundation
import Darwin

/// One JSON line in, one JSON line out over ~/.knobpilot/knobpilot.sock (the protocol of `knobpilot` CLI / hooks).
enum Daemon {
    static let home = FileManager.default.homeDirectoryForCurrentUser.appendingPathComponent(".knobpilot")
    static var socketPath: String { home.appendingPathComponent("knobpilot.sock").path }
    static var configURL: URL { home.appendingPathComponent("config.json") }
    static var logURL: URL { home.appendingPathComponent("daemon.log") }
    static let label = "com.knobpilot.daemon"

    /// Blocking round trip; nil when the daemon is not running or does not answer in time.
    static func requestSync(_ payload: [String: Any], timeout: TimeInterval = 4) -> [String: Any]? {
        let fd = socket(AF_UNIX, SOCK_STREAM, 0)
        guard fd >= 0 else { return nil }
        defer { close(fd) }
        var tv = timeval(tv_sec: Int(timeout), tv_usec: 0)
        setsockopt(fd, SOL_SOCKET, SO_RCVTIMEO, &tv, socklen_t(MemoryLayout<timeval>.size))
        setsockopt(fd, SOL_SOCKET, SO_SNDTIMEO, &tv, socklen_t(MemoryLayout<timeval>.size))
        var addr = sockaddr_un()
        addr.sun_family = sa_family_t(AF_UNIX)
        let path = socketPath
        guard path.utf8.count < MemoryLayout.size(ofValue: addr.sun_path) else { return nil }
        withUnsafeMutableBytes(of: &addr.sun_path) { buf in
            for (i, b) in path.utf8.enumerated() { buf[i] = b }
        }
        let ok = withUnsafePointer(to: &addr) {
            $0.withMemoryRebound(to: sockaddr.self, capacity: 1) { connect(fd, $0, socklen_t(MemoryLayout<sockaddr_un>.size)) }
        }
        guard ok == 0, var data = try? JSONSerialization.data(withJSONObject: payload) else { return nil }
        data.append(0x0A)
        let sent = data.withUnsafeBytes { send(fd, $0.baseAddress, data.count, 0) }
        guard sent == data.count else { return nil }
        var buf = Data()
        var chunk = [UInt8](repeating: 0, count: 8192)
        while !buf.contains(0x0A) {
            let n = recv(fd, &chunk, chunk.count, 0)
            if n <= 0 { break }
            buf.append(chunk, count: n)
        }
        guard let line = buf.split(separator: 0x0A, maxSplits: 1).first else { return nil }
        return (try? JSONSerialization.jsonObject(with: Data(line))) as? [String: Any]
    }

    static func request(_ payload: [String: Any], timeout: TimeInterval = 4) async -> [String: Any]? {
        await Task.detached { requestSync(payload, timeout: timeout) }.value
    }

    // MARK: config.json (read-modify-write, other keys untouched)

    static func readConfig() -> [String: Any] {
        guard let d = try? Data(contentsOf: configURL),
              let o = try? JSONSerialization.jsonObject(with: d) as? [String: Any] else { return [:] }
        return o
    }

    /// Merges `values` into config[section] (NSNull deletes a key), then writes atomically.
    static func updateConfig(section: String, values: [String: Any]) throws {
        var cfg = readConfig()
        var sec = cfg[section] as? [String: Any] ?? [:]
        for (k, v) in values {
            if v is NSNull { sec.removeValue(forKey: k) }
            else if let nv = v as? [String: Any], var old = sec[k] as? [String: Any] { for (a, b) in nv { old[a] = b }; sec[k] = old }
            else { sec[k] = v }
        }
        cfg[section] = sec
        try FileManager.default.createDirectory(at: home, withIntermediateDirectories: true)
        let data = try JSONSerialization.data(withJSONObject: cfg, options: [.prettyPrinted, .sortedKeys, .withoutEscapingSlashes])
        let tmp = home.appendingPathComponent("config.json.tmp")
        try data.write(to: tmp)
        _ = try FileManager.default.replaceItemAt(configURL, withItemAt: tmp)
    }

    static func normalizeURL(_ s: String, allowEmpty: Bool) throws -> String {
        var u = s.trimmingCharacters(in: .whitespacesAndNewlines)
        while u.hasSuffix("/") { u.removeLast() }
        if u.isEmpty { if allowEmpty { return "" }; throw SimpleError("URL is empty") }
        if !u.contains("://") { u = "http://" + u }
        guard u.lowercased().hasPrefix("http://") || u.lowercased().hasPrefix("https://") else {
            throw SimpleError("URL must start with http:// or https://")
        }
        return u
    }

    // MARK: launchd

    static func run(_ tool: String, _ args: [String]) -> (Int32, String) {
        let p = Process()
        p.executableURL = URL(fileURLWithPath: tool)
        p.arguments = args
        let out = Pipe()
        p.standardOutput = out; p.standardError = out
        do { try p.run() } catch { return (-1, error.localizedDescription) }
        let d = out.fileHandleForReading.readDataToEndOfFile()
        p.waitUntilExit()
        return (p.terminationStatus, String(decoding: d, as: UTF8.self))
    }

    static func restart() {
        _ = run("/bin/launchctl", ["kickstart", "-k", "gui/\(getuid())/\(label)"])
    }

    static var plistURL: URL {
        FileManager.default.homeDirectoryForCurrentUser.appendingPathComponent("Library/LaunchAgents/\(label).plist")
    }
    /// nil when the agent plist does not exist; else its RunAtLoad.
    static func agentRunAtLoad() -> Bool? {
        guard let d = try? Data(contentsOf: plistURL),
              let o = try? PropertyListSerialization.propertyList(from: d, format: nil) as? [String: Any] else { return nil }
        return (o["RunAtLoad"] as? Bool) ?? false
    }
    static func agentLoaded() -> Bool {
        run("/bin/launchctl", ["print", "gui/\(getuid())/\(label)"]).0 == 0
    }
}

struct SimpleError: LocalizedError {
    let message: String
    init(_ m: String) { message = m }
    var errorDescription: String? { message }
}
