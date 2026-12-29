# BC Frontline — Game design brief

## High concept
A grounded first-person military action game set in a fictionalized coastal city in Baja California. The player moves through damaged streets, industrial waterfronts and dense urban blocks during a single-player campaign.

## First playable milestone
1. O3DE project opens in the Editor with a valid default level.
2. Greybox coastal blockout with streets, alleys, buildings and navigable cover.
3. First-person camera and mobile-friendly input layout.
4. Character movement, collision and interaction.
5. One training encounter with target AI and basic combat loop.
6. Save/checkpoint and pause/settings flow.
7. Android performance profile and device testing.

## Visual target
Use physically based materials, coherent texel density, high-quality normal/roughness maps, realistic scale, baked/real-time lighting appropriate to mobile budgets, contact shadows, fog and restrained post-processing. Use LODs, occlusion, instancing and texture streaming. Do not trade stable frame pacing for expensive effects on Android.

## Gameplay systems (planned, not yet implemented)
- First-person movement, sprint, crouch and jump.
- Weapon handling, aiming, reload and hit feedback.
- Health, damage, checkpoints and mission objectives.
- Basic enemy perception, cover and combat behaviours.
- HUD, pause menu, audio settings and graphics presets.
- Touch controls and optional gamepad support.

## World and campaign
Initial environment: fictional coastal district inspired by Ensenada, with a waterfront, commercial streets, residential blocks and industrial facilities. Build one compact vertical slice before expanding the map. Missions and factions will be fictional.

## Technical direction
- Engine: O3DE 26.10.0 / Atom renderer.
- Target: Android first; editor development on a supported desktop host.
- Input: O3DE Input System, with touch and controller mappings.
- Physics: PhysX.
- Assets: O3DE Asset Processor; source files retained under Assets.
- Multiplayer: explicitly out of scope for the first playable release.

## Performance gates
Profile on the actual target phone. Prioritize frame pacing, memory, thermal stability, shader compilation and load times. Use scalable quality presets, LODs, compressed textures and conservative real-time shadow settings.

## Current status
This is a design brief and clean project scaffold. There is no playable level, combat implementation, final 3D art or APK yet.
