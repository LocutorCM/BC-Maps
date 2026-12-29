# BC Maps — technical plan

## Engine
Open 3D Engine (O3DE) 26.10.0, Atom renderer, CMake project workflow.

## Target
Android APK. Android project generation is performed by O3DE's Android export tooling after the project is registered with a compatible O3DE engine and its assets are processed for Android.

## First playable milestone
1. Load a small coastal urban test level.
2. First-person camera, movement, jump and collision.
3. Touchscreen virtual stick and look controls.
4. Basic interaction and objective marker.
5. Stable frame pacing and graphics quality presets.
6. Package and install a debug APK on a physical Android device.

## Visual direction
PBR materials, physically based lighting, high quality baked environment detail where mobile performance requires it, realistic scale, atmospheric fog, controlled post-processing, detailed but optimized geometry, LODs and texture streaming.

## Important constraints
- O3DE Android export requires Android SDK, NDK, Gradle, CMake, Ninja and Android asset processing.
- The official Android guide currently specifies Android API level 28 as the minimum supported level.
- Building the full engine from source is resource-intensive. CI must use bounded parallelism and cache dependencies where possible.
- Do not claim a feature is playable until it is implemented and tested on a device.
- Do not publish an APK until a successful Android package build and artifact verification.

## Next production tasks
- Install/register the O3DE 26.10 engine in a controlled build environment.
- Generate the canonical O3DE project folders and launcher targets.
- Author the first test level in the Editor.
- Add game-specific C++/ScriptCanvas gameplay systems only after the project baseline opens correctly.
