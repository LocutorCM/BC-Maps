# BC Frontline — migración a Unreal Engine 5

## Decisión
La nueva línea de desarrollo del juego nativo se establece en Unreal Engine 5. La rama `ue5-migration` conserva intacta `main` mientras se prepara y valida la sustitución del proyecto O3DE.

## Base creada
- Descriptor `BCFrontlineUE5.uproject` para Unreal Engine 5.8.
- Módulo C++ de runtime y targets Game/Editor.
- GameMode inicial.
- Configuración Android ARM64, orientación horizontal y renderizado móvil de bajo coste como punto de partida.
- Enhanced Input habilitado para preparar controles táctiles y gamepad.

## Objetivo de plataforma
- Android ARM64, pantalla horizontal.
- Perfil inicial conservador para probar en el Motorola Moto G14.
- Escalabilidad Low / Medium / High; no se activarán Nanite, Lumen ni el renderer de escritorio como requisitos del dispositivo objetivo.
- Primera entrega: campaña individual, combate FPS y controles táctiles. El multijugador queda para una fase posterior.

## Próximas integraciones
1. Crear mapa de prueba y pawn FPS con cámara, colisión y movimiento.
2. Implementar Enhanced Input y HUD táctil: movimiento, cámara, disparo, apuntado, recarga, salto, agacharse, correr y cambio de arma.
3. Integrar armas con mallas, animaciones, retroceso, ADS, munición y audio.
4. Crear enemigos, navegación, daño, objetivos y una misión completa.
5. Importar el distrito costero y rehacer materiales/iluminación para el renderer móvil.
6. Configurar SDK/NDK Android, compilar APK arm64, instalar y perfilar en el Moto G14.

## Límites de esta etapa
Esta rama es un esqueleto inicial de proyecto UE5, no un juego completo ni un APK. Todavía no se ha compilado con Unreal Build Tool ni probado en Android. La rama `main` y la implementación O3DE anterior se mantienen como respaldo hasta que la nueva base UE5 se valide.
