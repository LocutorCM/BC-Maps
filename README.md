# BC Maps

Aplicación Android de mapas para México, basada en Kotlin y MapLibre Native.

## Estado inicial
Este repositorio estaba vacío. Se incorpora una base Android compilable con mapa vectorial, ubicación del dispositivo (con permiso), búsqueda geográfica básica y controles visuales de capas.

- Mapa base: OpenFreeMap / OpenStreetMap.
- Punto inicial: Ensenada, Baja California.
- SDK de mapas: MapLibre Native Android.
- APK de depuración: generado automáticamente por GitHub Actions.

## Compilar
Abre el proyecto en Android Studio o ejecuta:

```bash
./gradlew assembleDebug
```

El APK se genera en `app/build/outputs/apk/debug/app-debug.apk`.

## Funciones aún no implementadas
La navegación giro a giro, tráfico en vivo, Street View propio, descarga de regiones offline y modo 3D de edificios no se consideran terminados en esta primera base. Se añadirán con proveedores/datos y pruebas apropiadas; no se simularán como funciones reales.

## Datos y atribución
El estilo Liberty de OpenFreeMap utiliza datos de OpenStreetMap/OpenMapTiles. La atribución del mapa se muestra en pantalla. El servicio público está sujeto a sus términos y disponibilidad. Para producción a gran escala conviene alojar tiles propios o contratar un proveedor.

- MapLibre Native: BSD 2-Clause.
- OpenFreeMap: https://openfreemap.org/
- OpenStreetMap: https://www.openstreetmap.org/copyright

## Identificador
`com.locutorcm.bcmaps`
