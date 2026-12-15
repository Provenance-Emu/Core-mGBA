// swift-tools-version:6.0
import PackageDescription

// Release manifest. Each release's tag points this at that release's archive and
// checksum (on a commit that sits on no branch), so depend on a version tag, not on
// a branch.
let package = Package(
    name: "Core-mGBA",
    platforms: [.iOS(.v17), .tvOS(.v17), .macOS(.v14), .macCatalyst(.v17), .visionOS(.v1), .watchOS(.v9)],
    products: [.library(name: "libmGBA", targets: ["libmGBA"])],
    targets: [
        .binaryTarget(
            name: "libmGBA",
            url: "https://github.com/Provenance-Emu/Core-mGBA/releases/download/v0.9.0/libmGBA.xcframework.zip",
            checksum: "156cd9c7e27edb8a3e6d7b2f1ffa2692f4d65a3cd316269571946576a4bb99b1"
        )
    ]
)
