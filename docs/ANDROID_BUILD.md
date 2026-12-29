# Android build and device target

## Target device profile

BC Frontline targets landscape Android. The first performance profile is a mid-range device:
- Start at 1280x720 internal resolution and 30 FPS target.
- Use scalable Atom quality settings; reduce shadow resolution and post-processing before reducing geometry visibility.
- Keep texture streaming enabled and prefer ASTC when supported, ETC2 fallback otherwise.
- Use 1K textures for common props and reserve 2K for hero assets.
- Avoid high-cost transparency, excessive dynamic lights and large numbers of shadow casters.
- Profile CPU/GPU frame time, memory, thermal throttling and input latency on physical hardware before raising quality.

## Build prerequisites

A real APK export requires a registered O3DE engine compatible with the project, Android SDK, NDK, Gradle, CMake/Ninja and a successfully processed asset cache. The repository validation workflow only validates project metadata and source structure. It does not compile O3DE or export an APK.

## Current status

The gameplay gem source and a generated 3D FBX art pass are present, but no native Android APK is published. The Capacitor wrapper workflow was removed so a browser build cannot be mistaken for the native game. Before APK packaging, the FBX must be imported by O3DE Asset Processor, the runtime player/camera/weapon/enemy prefabs and level must be assembled and tested, and the project must compile against the exact O3DE 26.10 Android toolchain. The repository's current GitHub workflows validate source and generate art; they do not yet compile O3DE or export a native APK.
