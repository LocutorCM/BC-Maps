# BC Frontline — migración a Unreal Engine 5 para macOS

## Decisión de plataforma
Esta rama queda dedicada a **macOS Intel**. Android, APK, controles táctiles y AndroidPermission quedan fuera del proyecto. La rama `main` permanece intacta como respaldo.

## Versión del motor
Se fija Unreal Engine **5.2** porque Epic documentó compatibilidad mínima con macOS Monterey 12.5 y soporte de binarios Intel x86_64. El proyecto se debe abrir con UE 5.2; no actualizar a UE 5.8/5.9 para este objetivo sin revisar antes los requisitos de macOS.

## Equipo de referencia
iMac Retina 4K 21.5-inch Late 2015:
- Intel Core i5 de cuatro núcleos.
- Intel Iris Pro Graphics 6200.
- 8 GB RAM.
- macOS Monterey 12.7.x.

Este equipo es el objetivo de compatibilidad inicial, no una plataforma para calidad gráfica máxima. El editor y el juego pueden sufrir presión de memoria; cerrar aplicaciones, usar mapas pequeños y probar primero un build empaquetado. El rendimiento debe medirse antes de fijar FPS/resolución definitivos.

## Perfil gráfico de referencia: Very Low / Low
- Desactivar Nanite, Lumen, ray tracing y Virtual Shadow Maps.
- Iluminación estática/horneada cuando sea posible.
- Pocos materiales y shaders por objeto; texturas compactas y mipmaps.
- Sombras dinámicas limitadas y distancia de dibujado controlada.
- Sin niebla volumétrica ni partículas costosas en el perfil mínimo.
- Resolución interna escalable, comenzando alrededor de 1280x720; permitir bajar más si la GPU lo requiere.
- LODs agresivos, instancing y geometría modular.
- Audio y efectos optimizados; limitar enemigos simultáneos.

## Perfil para Mac más potente
Se podrán ofrecer perfiles Medium/High con texturas y sombras superiores, más efectos y mayor resolución. No se debe activar Nanite/Lumen como requisito global: la compatibilidad y el coste varían entre generaciones de GPU Mac.

## Controles y juego
- FPS en pantalla panorámica.
- Teclado/ratón y mando.
- Movimiento, cámara, disparo, apuntado, recarga, salto, agacharse, correr, cambiar de arma e interacción.
- Campaña individual primero; multijugador después.

## Próximas integraciones
1. Abrir y compilar el esqueleto con Unreal Engine 5.2 en macOS.
2. Crear mapa de prueba pequeño, pawn FPS, cámara, colisión y controles.
3. Implementar armas, ADS, retroceso, recarga, munición y audio.
4. Añadir enemigos, navegación, daño y una misión completa.
5. Crear entorno costero con mallas modulares, PBR y LODs.
6. Empaquetar un build macOS x86_64 y medirlo en el iMac de referencia.

## Estado y límites
La rama actual solo contiene la base del proyecto y configuración inicial. No es un juego jugable ni existe todavía un .app/.dmg. No se ha ejecutado Unreal Build Tool ni se ha probado en el iMac. La calidad final y los FPS dependerán de las pruebas reales.
