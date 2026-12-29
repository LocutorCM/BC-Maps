# BC Frontline

**BC Frontline** es un shooter FPS militar para Android. La nueva línea de desarrollo usa **Unreal Engine 5.8** y se orienta a una campaña individual con presentación 3D realista y controles táctiles estilo shooter móvil.

## Objetivo de juego
- Primera persona, pantalla horizontal y campaña individual como primera entrega.
- Controles dual-stick configurables: movimiento a la izquierda y cámara a la derecha.
- Botones táctiles para disparar, apuntar, recargar, saltar, agacharse, correr, cambiar de arma, granadas e interacción.
- Armas 3D visibles con ADS, retroceso, recarga, cambio de arma, animaciones y audio.
- Enemigos con IA, salud, munición, objetivos y misiones.
- Escenarios ficticios de ciudad costera e instalaciones industriales inspirados en Baja California.

## Motor y plataforma
- Motor principal de la nueva rama: **Unreal Engine 5.8**.
- Proyecto: `BCFrontlineUE5.uproject`.
- Android ARM64, paquete `com.locutorcm.bcfrontline`, orientación horizontal.
- Enhanced Input para controles táctiles y gamepad.
- Renderizado móvil conservador como punto de partida; calidad escalable Low / Medium / High.

## Estado actual
La rama `ue5-migration` contiene el descriptor UE5, módulo C++, targets Game/Editor, GameMode inicial y configuración Android básica. **Es un esqueleto de migración, no un juego terminado**: todavía no se ha compilado con Unreal Build Tool ni se ha generado/probado un APK.

La rama `main` conserva la base O3DE anterior como respaldo. No se elimina hasta que la nueva base UE5 pueda abrirse, compilarse y probarse correctamente.

## Demo auxiliar
`PlayablePrototype/` contiene una demo FPS 2.5D para navegador con controles táctiles y caché offline. Es solo una prueba auxiliar del bucle de juego: no es el juego 3D de UE5 ni un APK nativo.

## Documentación
- [Plan de migración UE5](docs/UE5_MIGRATION_PLAN.md)
- [Base de arte 3D anterior](docs/NATIVE_3D_ASSETS.md)
- [Diseño general](docs/GAME_DESIGN.md)
- [Controles táctiles](docs/TOUCH_CONTROLS.md)

## Licencia de Unreal Engine
UE5 es gratuito para comenzar a desarrollar juegos. Para un juego comercial, se aplican los términos de licencia de Epic: normalmente una regalía del 5% sobre ingresos brutos de por vida atribuibles al producto que superen el primer millón de USD, con las excepciones y condiciones indicadas por Epic.
