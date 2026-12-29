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

- The component moves the attached entity directly; it is not yet a PhysX Character Controller. It does not yet provide gravity, collision response, stairs, slopes or a real jump arc.
- Weapon fire now performs a PhysX hitscan query and can damage entities carrying BCFrontlineTargetComponent. It does **not** spawn physical projectiles, display hit markers, animate recoil, or render a weapon model. There is no enemy AI or mission scripting yet.
- Aim/crouch/prone/jump are captured as input state only; camera FOV, stance capsule and jump physics are not yet connected.
- The imported native canvas currently contains the two virtual thumbsticks only. Fire/reload/aim/jump/stance/sprint/grenade/weapon-switch buttons, ammo/health/objective HUD, pause/settings UI and HUD layout editor are not yet implemented.
- The imported VirtualGamepad canvas currently shows the two thumbsticks only; combat action buttons and the ammunition/health/objective HUD remain unfinished.
- The starter editor prefab is not a packaged playable mission. A runtime player prefab, mission scene, enemy AI, production art, audio, save system and Android export still need engine-editor integration and device testing.

## Attach the component

1. Register/enable the `BCFrontline` gem in Project Manager or with the O3DE CLI.
2. Create a runtime entity with Transform and Camera components.
3. Add `BCFrontlinePlayerComponent` from the Gameplay category.
4. Set its transform to approximately (0, 0, 1.7) and configure a camera FOV near 70 degrees.
5. Ensure the Asset Processor has processed `Assets/UI/BCFrontline/BCFrontline_Controls.uicanvas`; the component loads this canvas automatically when activated.
5. Ensure the project has the Camera, Atom and AzFramework runtime dependencies enabled.

This source is a gameplay foundation, not a promise that the current repository already builds an APK.
