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

## Estado real del juego nativo
La base O3DE y el gem `Gem/BCFrontline` contienen componentes C++ iniciales para entrada, movimiento, cámara, estado de armas, hitscan, daño y un enemigo de persecución. También están definidos el paquete Android horizontal y los controles táctiles. Esta base todavía no constituye una misión jugable completa: falta integrar y probar el jugador en un prefab runtime con Character Controller, cámara y colisiones correctas; completar el HUD y los botones táctiles de combate; conectar modelos y animaciones; crear navegación/IA de producción, objetivos y campaña; importar y optimizar los assets en O3DE; compilar el proyecto con O3DE 26.10.0 y exportar/probar un APK nativo.

Se eliminó el empaquetado Capacitor que convertía la demo web en un APK. No se presentará esa demo como juego nativo. La demo 2.5D de navegador se conserva únicamente como prueba auxiliar de controles.

## Primer paquete de arte 3D nativo
Se añadió `Tools/Art/generate_coastal_scene.py`, que genera un FBX modular del distrito portuario costero y un prop de carabina en primera persona, con materiales PBR y texturas de color. El workflow `native-assets.yml` genera y publica el arte como artefacto `BC-Frontline-Native-3D-Assets`. Este primer pase es geometría modular de entorno y un modelo de arma sin rig/animación; todavía debe importarse con O3DE Asset Processor, integrarse en un prefab de nivel y recibir arte hero, mapas normales/roughness dedicados, personajes y animaciones.

## Documentos
- [Primera base jugable y limitaciones](docs/PLAYABLE_SLICE.md)
- [Preparación Android y perfil de rendimiento](docs/ANDROID_BUILD.md)
- [Preparación de Android y perfil de rendimiento](docs/ANDROID_BUILD.md)
- [Diseño general](docs/GAME_DESIGN.md)
- [Controles táctiles y HUD](docs/TOUCH_CONTROLS.md)
- [Dirección de arte y texturas](docs/ART_DIRECTION.md)
- [Generación e integración de assets 3D nativos](docs/NATIVE_3D_ASSETS.md)

## O3DE y Android
La creación y exportación del juego requiere el motor O3DE registrado, Asset Processor y el SDK/NDK de Android compatibles. El workflow de validación de este repositorio no compila el motor ni genera un APK.

### Cómo probar la demo auxiliar
La demo web se mantiene separada del juego nativo. Puedes obtener su paquete desde el workflow `playable-prototype.yml` y abrir `PlayablePrototype/index.html` en Chrome. No es un APK, no usa O3DE y no representa la calidad final del juego.
