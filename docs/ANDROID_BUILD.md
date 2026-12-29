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

The gameplay gem source is present, but no Android APK is published. The component still requires integration into a runtime player prefab and validation against the exact O3DE 26.10 engine build before APK packaging.
