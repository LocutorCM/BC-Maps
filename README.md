# BC Frontline

**BC Frontline** es el nombre de trabajo del videojuego desarrollado en Open 3D Engine (O3DE). Este repositorio ya no contiene la aplicación de mapas.

## Visión del juego
- Shooter militar en primera persona.
- Campaña individual como primera etapa.
- Entorno costero urbano de Baja California, devastado y explorable.
- Objetivo visual: materiales PBR, texturas de alta resolución, iluminación y sombras realistas, atmósfera volumétrica, animaciones y audio espacial.
- Android es la plataforma objetivo inicial; el rendimiento se ajustará al hardware móvil.
- Multijugador se considera una fase posterior, no una función implementada.

## Motor y estructura
- Motor: Open 3D Engine (O3DE) 26.10.0.
- Proyecto O3DE: `BCFrontline`.
- Manifiesto: `project.json`.
- Configuración CMake: `CMakeLists.txt`.
- Configuración Android: `Platform/Android/`.
- Diseño y alcance: `docs/GAME_DESIGN.md`.

## Estado real
Este commit establece una base limpia de proyecto O3DE y documentación de producción. Todavía no contiene una campaña jugable, personajes animados, armas funcionales, escenarios 3D terminados ni APK. El workflow de validación comprueba estructura y manifiestos; no compila el motor ni el juego.

## Crear el proyecto con O3DE
Instala/descarga O3DE 26.10.0 y registra el motor. O3DE crea proyectos a partir de su plantilla oficial `DefaultProject`; abre este proyecto desde Project Manager o usa la CLI de O3DE después de registrar el motor.

Documentación:
- https://docs.o3de.org/docs/user-guide/build/templates/
- https://docs.o3de.org/docs/user-guide/project-config/cli-reference/
- https://docs.o3de.org/docs/user-guide/build/configure-and-build/

## Plataforma Android
La exportación Android de O3DE requiere configurar Android SDK, NDK y las herramientas de compilación compatibles. El primer objetivo de CI será validar el proyecto; el empaquetado APK se incorporará cuando el engine SDK y las dependencias Android estén disponibles en el runner.
