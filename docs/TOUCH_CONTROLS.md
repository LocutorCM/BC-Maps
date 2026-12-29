# Touch controls — landscape FPS

The game is designed for landscape orientation and two-thumb play. This document defines the target interaction layout; it does not claim the controls are implemented yet.

## Default HUD layout

- **Left thumb:** floating movement joystick in the lower-left quadrant. Forward/back and strafe movement; sprint can be triggered by pushing fully forward or by a separate sprint control.
- **Right thumb:** camera/look drag zone occupying most of the right half.
- **Fire:** large primary fire button on the right, reachable without covering the target.
- **Aim:** ADS button near fire; hold-to-aim by default, with a toggle option.
- **Reload:** separate button near the weapon controls.
- **Movement actions:** jump, crouch and prone buttons grouped near the right edge.
- **Utility:** grenade/equipment and interact/use buttons, shown contextually.
- **Weapon selection:** weapon switch and optional quick weapon slots.
- **System:** pause/settings button at the top edge; never overlap the central sight picture.

## Customization
- Drag to reposition HUD controls.
- Resize and adjust opacity per button.
- Separate look, hip-fire and ADS sensitivity.
- Invert vertical look.
- Optional gyroscope aiming with sensitivity and activation modes.
- Left-handed layout preset.
- Presets for button arrangement and a reset-to-default action.

## Combat feedback
- Ammo and magazine count, reload state, hit marker, damage direction, objective indicator and compass.
- Clear pressed/disabled states, haptic feedback where supported, and audio cues that remain distinguishable in combat.
- UI scaling and safe-area margins for different phone aspect ratios.

## Input rules
- Touch actions must not block camera movement outside their hit areas.
- Multi-touch must allow moving, looking and firing simultaneously.
- Buttons need generous hit targets and must be tested on real devices.
- Pause and settings must release movement/fire input safely.
- Landscape orientation must remain locked during gameplay and menus.


## Input implementado en la base actual

- Desktop: WASD, Shift para correr, mouse para mirar, clic izquierdo para disparar, clic derecho para apuntar, R para recargar, Q para cambiar arma, Space para solicitar salto, C para agacharse y Z para tumbarse.
- Android: un dedo en la mitad izquierda controla movimiento y otro en la mitad derecha controla la mirada.
- Las acciones de apuntar, saltar y posturas todavía no están conectadas a animaciones, física o un HUD visible. El componente no sustituye un controlador de personaje PhysX.


## VirtualGamepad action-button binding

When adding UI button elements to the LyShine canvas in the O3DE UI Editor, attach the O3DE VirtualGamepadButtonComponent and assign the matching input channel from Config/mobile_fps_controls.json. The player component already listens for those named channels (fire, aim, reload, jump, crouch, prone, sprint, switch, grenade, interact and pause). The current imported canvas still contains only the two sticks, so the button elements themselves must still be authored and visually positioned.
