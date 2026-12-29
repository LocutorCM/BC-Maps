# BC Frontline — first playable slice

## Runtime code added

The `BCFrontline` O3DE gem registers `BCFrontlinePlayerComponent`. Attach it to a **runtime player entity that also has a Camera component and Transform component**.

Implemented in this first code slice:
- WASD movement, mouse look and sprint for desktop/editor testing.
- Native O3DE VirtualGamepad/LyShine canvas is loaded when the player component activates. Its left virtual stick drives movement and its right virtual stick drives view direction. Direct two-finger movement/look input remains as a fallback.
- Pitch clamping to prevent camera inversion.
- Local rifle/sidearm selection, magazine counts, fire cadence and timed reload state.
- Hitscan queries against the active O3DE PhysX scene. Hits apply damage through an entity-addressed damage bus to targets carrying BCFrontlineTargetComponent; target health and elimination are logged.
- Input state for aim, crouch, prone and jump requests.

## Known limitations — do not mistake these for completed features

- Collision-aware movement, gravity, jump and crouch/prone resizing are used when the player entity has O3DE's PhysX CharacterControllerComponent. Without that component, the code falls back to direct transform movement, which has no collision response.
- Weapon fire now performs a PhysX hitscan query and can damage entities carrying BCFrontlineTargetComponent. It does **not** spawn physical projectiles, display hit markers, animate recoil, or render a weapon model. There is no enemy AI or mission scripting yet.
- Aim/crouch/prone/jump are captured as input state only; camera FOV, stance capsule and jump physics are not yet connected.
- The imported native canvas currently contains the two virtual thumbsticks only. Fire/reload/aim/jump/stance/sprint/grenade/weapon-switch buttons, ammo/health/objective HUD, pause/settings UI and HUD layout editor are not yet implemented.
- The imported VirtualGamepad canvas currently shows the two thumbsticks only; combat action buttons and the ammunition/health/objective HUD remain unfinished. The player and enemy components require manual attachment to runtime entities in the O3DE editor; the current starter prefab does not contain a configured mission.
- The starter editor prefab is not a packaged playable mission. A runtime player prefab, mission scene, enemy AI, production art, audio, save system and Android export still need engine-editor integration and device testing.

## Attach the component

1. Register/enable the `BCFrontline` gem in Project Manager or with the O3DE CLI.
2. Create a runtime entity with Transform and Camera components.
3. Add `BCFrontlinePlayerComponent` from the Gameplay category.
4. Add O3DE's PhysX CharacterControllerComponent and a capsule collider to the player entity; set the camera height/FOV and player transform for a standing eye height near 1.7 m.
5. Add BCFrontlineTargetComponent to the player so enemy hits can reduce its health.
6. Ensure the Asset Processor has processed `Assets/UI/BCFrontline/BCFrontline_Controls.uicanvas`; the component loads this canvas automatically when activated.
7. Create an enemy entity with Transform, a collider, BCFrontlineTargetComponent and BCFrontlineEnemyComponent. Set the enemy component's Player entity field to the player's entity ID.
5. Ensure the project has the Camera, Atom and AzFramework runtime dependencies enabled.

This source is a gameplay foundation, not a promise that the current repository already builds an APK.
