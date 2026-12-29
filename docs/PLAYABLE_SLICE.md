# BC Frontline — first playable slice

## Runtime code added

The `BCFrontline` O3DE gem registers `BCFrontlinePlayerComponent`. Attach it to a **runtime player entity that also has a Camera component and Transform component**.

Implemented in this first code slice:
- WASD movement, mouse look and sprint for desktop/editor testing.
- Two-finger mobile movement/look: a touch beginning on the left half controls movement; a touch beginning on the right half controls view direction.
- Pitch clamping to prevent camera inversion.
- Local rifle/sidearm selection, magazine counts, fire cadence and timed reload state.
- Input state for aim, crouch, prone and jump requests.

## Known limitations — do not mistake these for completed features

- The component moves the attached entity directly; it is not yet a PhysX Character Controller. It does not yet provide gravity, collision response, stairs, slopes or a real jump arc.
- Weapon firing currently updates local ammunition and cadence and writes a diagnostic log. It does **not** spawn a projectile, perform hit detection, damage targets or render a weapon model.
- Aim/crouch/prone/jump are captured as input state only; camera FOV, stance capsule and jump physics are not yet connected.
- The two-thumb touch areas work as movement/look input, but the on-screen fire/reload/aim/jump buttons, HUD rendering and HUD layout editor are not yet wired into O3DE runtime UI.
- The starter editor prefab is not a packaged playable mission. A runtime player prefab, mission scene, enemy AI, production art, audio, save system and Android export still need engine-editor integration and device testing.

## Attach the component

1. Register/enable the `BCFrontline` gem in Project Manager or with the O3DE CLI.
2. Create a runtime entity with Transform and Camera components.
3. Add `BCFrontlinePlayerComponent` from the Gameplay category.
4. Set its transform to approximately (0, 0, 1.7) and configure a camera FOV near 70 degrees.
5. Ensure the project has the Camera, Atom and AzFramework runtime dependencies enabled.

This source is a gameplay foundation, not a promise that the current repository already builds an APK.
