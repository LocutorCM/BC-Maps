# BC Frontline

**BC Frontline** es un shooter militar 3D en primera persona para Android, desarrollado con Open 3D Engine (O3DE). Este repositorio ya no contiene la aplicación de mapas.

## Dirección del juego
- Cámara en primera persona y campaña individual como primera etapa.
- Orientación obligatoria horizontal (landscape).
- Controles táctiles configurables inspirados en los shooters móviles modernos: stick izquierdo para movimiento y zona derecha para cámara, con botones contextuales para apuntar, disparar, recargar, saltar, agacharse, tumbarse, correr, lanzar granadas y usar/interactuar.
- Armas visibles en pantalla con modelos 3D, animaciones de inspección, apuntado por miras, disparo, retroceso, recarga y cambio de arma.
- Personalización de armas, clases/equipamientos, accesorios, sensibilidad y giroscopio opcional.
- HUD de combate, brújula, indicadores de objetivos, munición, salud, pausa y ajustes.
- Escenarios costeros urbanos ficticios inspirados en Baja California.

## Objetivo visual
Buscamos una presentación militar realista: materiales PBR, texturas detalladas, mapas normales y de rugosidad, superficies con desgaste creíble, iluminación físicamente coherente, sombras, partículas, humo, polvo, impactos, animaciones y audio espacial. La calidad debe escalar según el dispositivo; no se usarán imágenes planas como sustituto de escenarios 3D.

## Tecnología
- Motor: Open 3D Engine (O3DE) 26.10.0 / Atom.
- Proyecto O3DE: `BCFrontline`.
- Android package: `com.locutorcm.bcfrontline`.
- Orientación Android: `landscape`.
- Física: PhysX.
- Entrada: O3DE Input System, controles táctiles y soporte opcional de gamepad.

## Estado real
La base O3DE ya incluye un prefab inicial de entorno (`Levels/DefaultLevel/DefaultLevel.prefab`) con suelo físico, cámara de editor e iluminación direccional, basado en el DefaultProject de O3DE. También están configurados el manifiesto Android horizontal y la especificación de controles táctiles. Esto todavía no es una misión jugable: faltan el controlador FPS, HUD táctil conectado al Input System, arma funcional, enemigos, objetivos, arte propio y exportación Android. Todavía no hay APK.

## Documentos
- [Diseño general](docs/GAME_DESIGN.md)
- [Controles táctiles y HUD](docs/TOUCH_CONTROLS.md)
- [Dirección de arte y texturas](docs/ART_DIRECTION.md)

## O3DE y Android
La creación y exportación del juego requiere el motor O3DE registrado, Asset Processor y el SDK/NDK de Android compatibles. El workflow de validación de este repositorio no compila el motor ni genera un APK.
