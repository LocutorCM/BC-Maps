# BC Maps — realistic military FPS

BC Maps is being developed as a playable first-person action game using **Open 3D Engine (O3DE) 26.10.0**.

## Target
- Android APK as the primary deliverable.
- Single-player campaign first, with project structure kept extensible for future online multiplayer.
- Coastal urban environment, realistic PBR materials, cinematic lighting and atmospheric effects.
- Touch controls designed for phones.

## Development milestones
1. O3DE project foundation and engine registration.
2. First playable coastal test level.
3. First-person movement, camera, collision and mobile controls.
4. Interactions, objectives, AI opponents and sound.
5. Visual quality tiers, LODs, texture streaming and performance profiling.
6. Android export, device testing and verified APK artifact.

## Build requirements
O3DE Android export uses its Android project generation/export tooling and requires the Android SDK, NDK, Gradle, CMake, Ninja and Android asset processing. See the official [Android support guide](https://docs.o3de.org/docs/user-guide/platforms/android/) and [Android export guide](https://docs.o3de.org/docs/user-guide/packaging/project-export/project-export-android/).

## Current status
The repository now contains the initial O3DE project metadata and technical plan. This is **not yet a playable build**: the O3DE engine must be installed/registered, the canonical project folders and launcher generated, and a first level authored and tested before an APK can be produced.

## Repository layout
- `project.json` — O3DE project manifest.
- `CMakeLists.txt` — O3DE project CMake entry point.
- `game.cfg` — runtime configuration.
- `Assets/` — source game assets and level content.
- `docs/TECHNICAL_PLAN.md` — implementation plan.
