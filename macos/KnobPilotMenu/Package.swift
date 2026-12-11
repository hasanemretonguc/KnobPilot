// swift-tools-version:6.0
import PackageDescription
let package = Package(
    name: "KnobPilotMenu",
    platforms: [.macOS(.v14)],
    targets: [
        .executableTarget(name: "KnobPilotMenu", path: "Sources/KnobPilotMenu")
    ],
    swiftLanguageModes: [.v5]
)
