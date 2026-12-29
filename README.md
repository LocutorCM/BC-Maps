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

## Prototipo jugable de prueba (navegador)

Se añadió `PlayablePrototype/`: una demo FPS 2.5D autónoma, en horizontal y compatible con pantalla táctil, con movimiento, giro de cámara, disparo, apuntado, recarga, cambio de rifle/pistola, enemigos que persiguen y atacan, salud, munición y objetivo de ocho enemigos. Incluye caché de service worker para volver a abrirla sin conexión después de la primera carga. Esta demo sirve para probar el bucle de juego y los controles en el teléfono; **no es todavía el juego 3D final de O3DE ni un APK**. El workflow `playable-prototype.yml` valida JavaScript y publica la carpeta en GitHub Pages cuando Pages está habilitado en el repositorio.

## Estado real
La base O3DE ya incluye un prefab inicial de entorno (`Levels/DefaultLevel/DefaultLevel.prefab`) con suelo físico, cámara de editor e iluminación direccional, basado en el DefaultProject de O3DE. También están configurados el manifiesto Android horizontal y la especificación de controles táctiles. Se añadió el gem local `Gem/BCFrontline` con `BCFrontlinePlayerComponent`: movimiento WASD, sprint, cámara con mouse y dos zonas táctiles para movimiento/mirada, además de estado local de cargador, cadencia y recarga para rifle y pistola. Es una base de control, no una misión lista: el disparo aún no crea proyectiles ni aplica daño, y faltan colisiones del jugador, botones de combate y HUD de munición/salud, modelos/animaciones de armas, enemigos, objetivos, arte de producción y exportación Android. Todavía no hay APK.

## Documentos
- [Primera base jugable y limitaciones](docs/PLAYABLE_SLICE.md)
- [Preparación Android y perfil de rendimiento](docs/ANDROID_BUILD.md)
- [Preparación de Android y perfil de rendimiento](docs/ANDROID_BUILD.md)
- [Diseño general](docs/GAME_DESIGN.md)
- [Controles táctiles y HUD](docs/TOUCH_CONTROLS.md)
- [Dirección de arte y texturas](docs/ART_DIRECTION.md)

## O3DE y Android
La creación y exportación del juego requiere el motor O3DE registrado, Asset Processor y el SDK/NDK de Android compatibles. El workflow de validación de este repositorio no compila el motor ni genera un APK.

### Cómo probar la demo
1. Abre [la ejecución de validación y empaquetado](https://github.com/LocutorCM/BC-Maps/actions/runs/52496194511).
2. Descarga el artefacto `bc-frontline-browser-demo` en la sección **Artifacts**.
3. Extrae el ZIP en el teléfono y abre `index.html` con Chrome en horizontal. Si Android pregunta, elige Chrome.
4. Pulsa **INICIAR MISIÓN**. El stick izquierdo mueve, el derecho gira la cámara y los botones ejecutan las acciones.

El paquete es una demo web local; no se instala como APK y no contiene todavía el juego 3D nativo.
