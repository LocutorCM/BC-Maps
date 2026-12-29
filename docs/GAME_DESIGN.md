# BC Frontline — Game design brief

## High concept
A realistic first-person military action game for Android, set in a fictional coastal city in Baja California. Its mobile presentation and touch ergonomics take inspiration from leading mobile FPS games, while all maps, characters, interface art, weapon designs and missions will be original.

## Core experience
- Landscape-only play.
- First-person camera with the weapon and hands visible.
- Responsive touch controls, adjustable HUD layout and sensitivity.
- Tactical movement, aiming, firing, reloading, weapon switching and equipment.
- A single-player campaign first. Multiplayer is a later possibility, not part of the first playable milestone.

## First playable milestone
1. Valid O3DE project and playable test level.
2. Coastal urban greybox with streets, alleys, buildings, interiors and cover.
3. First-person controller, touch HUD and landscape lock.
4. One fully animated placeholder-to-final weapon pipeline: equip, idle, aim, fire, reload and inspect.
5. Basic target AI, hit reactions and combat feedback.
6. One short mission, checkpoint, pause menu and settings.
7. Android profiling and testing on the target phone before expanding scope.

## COD Mobile-inspired feature direction (original implementation)
- HUD with left movement stick and right look area.
- Separate aim-down-sights and hip-fire controls; configurable fire button behaviour.
- Sprint, crouch, prone, jump, reload, weapon swap, grenade and interaction buttons.
- Weapon inspect animation, recoil, muzzle flash, shell ejection, impact effects and reload animations.
- Loadouts, weapon attachments, optics, reticles and cosmetic weapon customization.
- Adjustable camera sensitivity, ADS sensitivity, button positions/sizes/opacities and optional gyroscope aiming.
- Combat HUD with ammo, health, compass, objective markers, hit feedback and pause/settings.
- Campaign mission objectives, checkpoints, AI opponents and difficulty settings.
These are planned features, not implemented features. The game will use original UI, levels, assets and code rather than copying Call of Duty assets or branding.

## Visual target
Realistic PBR art direction: physically plausible albedo, normal, roughness and ambient-occlusion maps; high-detail weapon materials; believable concrete, asphalt, glass, metal, painted surfaces, sand and vegetation; decals for dirt, damage and wear; accurate scale; detailed silhouettes; high-quality animation; atmospheric lighting; particles, smoke and dust. Use a consistent texel density and avoid visibly blurry or stretched textures.

## Android quality strategy
- Quality presets (Low / Medium / High) with scalable render resolution, texture quality, effects and shadow distance.
- Texture compression and mipmaps; stream large environment textures where supported.
- LODs, occlusion culling, instancing and compact collision meshes.
- Baked lighting where it preserves visual quality; carefully budget dynamic lights and real-time shadows.
- Profile GPU, CPU, RAM, thermal behaviour and frame pacing on the actual target device.
- Do not promise desktop-level graphics on a phone; preserve the realistic art direction while scaling fidelity for stable play.

## World and campaign
Initial environment: a fictional coastal district inspired by Ensenada, with waterfront, commercial streets, residential blocks and industrial facilities. Build one dense, polished vertical slice before expanding. All factions, characters and missions are fictional.

## Technical direction
- Engine: O3DE 26.10.0 / Atom renderer.
- Platform: Android first.
- Input: O3DE Input System plus touch UI; optional gamepad.
- Physics: PhysX.
- Asset pipeline: O3DE Asset Processor, source assets retained under Assets.
- Multiplayer: out of scope for the first playable release.

## Current status
The repository now includes an O3DE DefaultProject-derived starter prefab at `Levels/DefaultLevel/DefaultLevel.prefab` with a ground plane, editor camera and directional sun. It is an editor starting environment, not yet a playable FPS mission. The touch layout remains a configuration/specification and is not wired to runtime input. No FPS player controller, in-game HUD, functional weapon, enemy AI, mission logic, original production art or Android APK has been delivered yet.
