# BC Maps

**BC Maps** es una aplicación Android nativa de mapas para México. Usa Kotlin y MapLibre Native, con un diseño oscuro translúcido en azul (#1687FF), turquesa (#00C2A8) y morado (#7C4DFF).

## Funciones integradas
- Mapa vectorial interactivo basado en OpenFreeMap / OpenStreetMap.
- Punto inicial en Ensenada, Baja California.
- Zoom, inclinación 3D de cámara y cambio entre estilos claro y oscuro.
- Búsqueda geográfica de lugares y direcciones mediante el servicio de geocodificación disponible en Android.
- Accesos rápidos a categorías (restaurantes, cafés, gasolineras, hoteles, farmacias y playas).
- Centrado en la última ubicación GPS disponible con permisos del usuario.
- Descarga de una zona del mapa para usarla sin conexión, con progreso y almacenamiento local de MapLibre.
- Botón de navegación que entrega el destino a Google Maps si está instalado, con alternativa web.

## Mapas sin conexión
El botón **GUARDAR ZONA** descarga una zona local alrededor del centro actual del mapa (área limitada y zoom 10–15). Las zonas guardadas permanecen en la base de datos offline de MapLibre y se muestran desde el almacenamiento local cuando no hay conexión.

No se descarga todo México de una sola vez: hacerlo sería una descarga masiva, muy grande y dependiente de los límites/licencia del proveedor. La cobertura de todo México se construye guardando zonas/ciudades de forma individual. La búsqueda y el cálculo externo de rutas siguen requiriendo conexión; el mapa ya descargado sí puede mostrarse sin internet.

## Datos y atribución
El mapa usa el estilo Liberty de OpenFreeMap y datos de OpenStreetMap/OpenMapTiles. Se muestra atribución dentro de la aplicación. Los servicios públicos pueden tener límites de uso y no ofrecen SLA; para producción a gran escala se debe revisar sus términos o contratar/alojar infraestructura de mapas.

- MapLibre Native Android: https://github.com/maplibre/maplibre-native
- OpenFreeMap: https://openfreemap.org/
- OpenStreetMap copyright: https://www.openstreetmap.org/copyright

## Compilar
GitHub Actions compila el APK de depuración con JDK 17 y Gradle 8.9. El archivo se publica como artefacto **BC-Maps-debug**. También se puede compilar desde Android Studio con Gradle 8.9 mediante la tarea assembleDebug.

Paquete Android: com.locutorcm.bcmaps.
