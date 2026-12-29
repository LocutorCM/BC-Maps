# BC Frontline

**BC Frontline** es un shooter FPS 3D para **macOS Intel**, desarrollado con Unreal Engine 5. La prioridad es que funcione en iMacs Intel compatibles con macOS Monterey, con un perfil gráfico ligero y escalable.

## Objetivo de juego
- Primera persona, pantalla panorámica y campaña individual.
- Controles de teclado y ratón, con compatibilidad para mando.
- Movimiento, apuntado, disparo, recarga, salto, agacharse, correr y cambio de arma.
- Armas 3D visibles con ADS, retroceso, recarga, animaciones y audio.
- Enemigos con IA, salud, munición, objetivos y misiones.
- Escenarios ficticios de ciudad costera e instalaciones industriales inspirados en Baja California.

## Plataforma y motor
- **Solo macOS Intel** en esta línea de desarrollo; no se generarán APK ni builds Android.
- Unreal Engine **5.2**, elegido por su compatibilidad documentada con macOS Monterey 12.5 o posterior y binarios Intel.
- Arquitectura objetivo: x86_64.
- Renderizado de escritorio conservador: sin Nanite, Lumen ni trazado de rayos; iluminación horneada, materiales PBR optimizados y escalabilidad Low / Medium.
- Resolución dinámica y límites de efectos para priorizar estabilidad en equipos con GPU integrada.

## Compatibilidad del iMac de 2015
El objetivo inicial de prueba es el iMac Retina 4K 21.5-inch Late 2015 con Intel Core i5, Intel Iris Pro Graphics 6200 y 8 GB RAM. Se usará el perfil **Very Low / Low**: resolución reducida, sombras limitadas, efectos volumétricos desactivados y texturas compactas. El rendimiento real todavía debe medirse en ese equipo; no se promete 60 FPS ni calidad alta en esa GPU.

Unreal Engine 5.2 documentó macOS Monterey 12.5 como mínimo y distribución universal Intel/Apple Silicon. Las versiones UE5 más recientes pueden exigir macOS más nuevo, por eso no se mantiene el motor 5.8 en esta rama.

## Estado actual
La rama contiene el descriptor UE5, módulo C++, targets Game/Editor y configuración inicial macOS Intel. **Todavía es un esqueleto de migración, no un juego terminado**: falta compilar con Unreal Engine 5.2, crear el mapa/pawn FPS, integrar armas, IA, misión y probar rendimiento en el iMac.

La rama `main` conserva la base O3DE anterior como respaldo. No se elimina hasta validar la nueva base.

## Documentación
- [Plan de migración UE5](docs/UE5_MIGRATION_PLAN.md)
- [Base de arte 3D anterior](docs/NATIVE_3D_ASSETS.md)
- [Diseño general](docs/GAME_DESIGN.md)

## Licencia
UE5 es gratuito para comenzar a desarrollar juegos. Para un juego comercial se aplican los términos de licencia de Epic, incluidas las condiciones de regalías cuando correspondan.
