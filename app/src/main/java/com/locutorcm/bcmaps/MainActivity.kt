package com.locutorcm.bcmaps

import android.Manifest
import android.app.Activity
import android.content.Intent
import android.content.pm.PackageManager
import android.graphics.Color
import android.graphics.Typeface
import android.graphics.drawable.GradientDrawable
import android.location.Geocoder
import android.location.Location
import android.location.LocationManager
import android.net.Uri
import android.os.Bundle
import android.view.Gravity
import android.view.inputmethod.EditorInfo
import android.widget.EditText
import android.widget.FrameLayout
import android.widget.HorizontalScrollView
import android.widget.LinearLayout
import android.widget.TextView
import android.widget.Toast
import org.maplibre.android.MapLibre
import org.maplibre.android.camera.CameraPosition
import org.maplibre.android.camera.CameraUpdateFactory
import org.maplibre.android.geometry.LatLng
import org.maplibre.android.geometry.LatLngBounds
import org.maplibre.android.maps.MapLibreMap
import org.maplibre.android.maps.MapView
import org.maplibre.android.offline.OfflineManager
import org.maplibre.android.offline.OfflineRegion
import org.maplibre.android.offline.OfflineRegionError
import org.maplibre.android.offline.OfflineRegionStatus
import org.maplibre.android.offline.OfflineTilePyramidRegionDefinition
import java.util.Locale
import kotlin.concurrent.thread

class MainActivity : Activity() {
    private lateinit var mapView: MapView
    private lateinit var searchBox: EditText
    private lateinit var offlineStatus: TextView
    private lateinit var saveOfflineButton: TextView
    private var map: MapLibreMap? = null
    private var lastDestination: LatLng? = null
    private val startPoint = LatLng(31.8667, -116.5964)
    private val lightStyle = "https://tiles.openfreemap.org/styles/liberty"
    private val darkStyle = "https://tiles.openfreemap.org/styles/dark"
    private var currentStyle = lightStyle
    private val blue = Color.rgb(22, 135, 255)
    private val turquoise = Color.rgb(0, 194, 168)
    private val purple = Color.rgb(124, 77, 255)
    private val ink = Color.rgb(15, 27, 43)
    private val offlineManager by lazy { OfflineManager.getInstance(applicationContext) }

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        MapLibre.getInstance(this)
        val root = FrameLayout(this).apply { setBackgroundColor(ink) }
        mapView = MapView(this)
        root.addView(mapView, FrameLayout.LayoutParams(-1, -1))
        mapView.onCreate(savedInstanceState)

        val header = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(dp(14), dp(12), dp(14), dp(12))
            background = panelBackground()
            elevation = dp(10).toFloat()
        }
        root.addView(header, FrameLayout.LayoutParams(-1, -2, Gravity.TOP).apply {
            setMargins(dp(12), dp(12), dp(12), 0)
        })

        val brandRow = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL; gravity = Gravity.CENTER_VERTICAL }
        brandRow.addView(TextView(this).apply {
            text = "BC"; textSize = 23f; typeface = Typeface.DEFAULT_BOLD; setTextColor(blue)
        })
        brandRow.addView(TextView(this).apply {
            text = " MAPS"; textSize = 23f; typeface = Typeface.DEFAULT_BOLD; setTextColor(Color.WHITE)
        })
        brandRow.addView(TextView(this).apply {
            text = "  MÉXICO"; textSize = 10f; typeface = Typeface.DEFAULT_BOLD
            setTextColor(turquoise); setPadding(dp(8), dp(5), dp(8), dp(5))
            background = rounded(Color.argb(35, 0, 194, 168), dp(20))
        })
        header.addView(brandRow)
        header.addView(TextView(this).apply {
            text = "Explora. Encuentra. Llega."; textSize = 11f
            setTextColor(Color.rgb(181, 199, 219)); setPadding(0, dp(2), 0, dp(9))
        })

        val searchRow = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL; gravity = Gravity.CENTER_VERTICAL }
        searchBox = EditText(this).apply {
            hint = "Buscar lugares, direcciones..."
            textSize = 14f; setSingleLine(true); imeOptions = EditorInfo.IME_ACTION_SEARCH
            setPadding(dp(12), 0, dp(8), 0); setTextColor(Color.WHITE)
            setHintTextColor(Color.rgb(154, 171, 191)); background = rounded(Color.rgb(37, 52, 72), dp(14))
        }
        searchRow.addView(searchBox, LinearLayout.LayoutParams(0, dp(48), 1f))
        val searchButton = actionButton("BUSCAR", blue)
        searchRow.addView(searchButton, LinearLayout.LayoutParams(dp(86), dp(48)).apply { marginStart = dp(7) })
        header.addView(searchRow)
        searchButton.setOnClickListener { searchPlace() }
        searchBox.setOnEditorActionListener { _, action, _ ->
            if (action == EditorInfo.IME_ACTION_SEARCH) { searchPlace(); true } else false
        }

        val categories = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL }
        val categoryNames = listOf("Restaurantes", "Cafés", "Gasolineras", "Hoteles", "Farmacias", "Playas")
        categoryNames.forEachIndexed { index, name ->
            val tint = if (index % 3 == 0) blue else if (index % 3 == 1) turquoise else purple
            val chip = TextView(this).apply {
                text = name; textSize = 11f; setTextColor(Color.WHITE)
                setPadding(dp(11), dp(8), dp(11), dp(8))
                background = rounded(Color.argb(42, Color.red(tint), Color.green(tint), Color.blue(tint)), dp(18))
            }
            categories.addView(chip, LinearLayout.LayoutParams(-2, -2).apply { marginEnd = dp(7) })
            chip.setOnClickListener { searchBox.setText(name); searchPlace() }
        }
        header.addView(HorizontalScrollView(this).apply {
            isHorizontalScrollBarEnabled = false; setPadding(0, dp(10), 0, 0); addView(categories)
        })

        val rightControls = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL; background = panelBackground(); elevation = dp(8).toFloat()
        }
        addMapControl(rightControls, "+") { map?.animateCamera(CameraUpdateFactory.zoomIn()) }
        addMapControl(rightControls, "−") { map?.animateCamera(CameraUpdateFactory.zoomOut()) }
        addMapControl(rightControls, "◎") { locateMe() }
        addMapControl(rightControls, "3D") { map?.animateCamera(CameraUpdateFactory.tiltTo(45.0)) }
        addMapControl(rightControls, "☀") { currentStyle = lightStyle; map?.setStyle(currentStyle) }
        addMapControl(rightControls, "☾") { currentStyle = darkStyle; map?.setStyle(currentStyle) }
        root.addView(rightControls, FrameLayout.LayoutParams(-2, -2, Gravity.END or Gravity.CENTER_VERTICAL).apply {
            setMargins(0, dp(80), dp(12), dp(30))
        })

        val footer = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL; setPadding(dp(15), dp(12), dp(15), dp(12))
            background = panelBackground(); elevation = dp(10).toFloat()
        }
        val footerTop = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL; gravity = Gravity.CENTER_VERTICAL }
        footerTop.addView(TextView(this).apply {
            text = "Ensenada, Baja California"; textSize = 15f
            typeface = Typeface.DEFAULT_BOLD; setTextColor(Color.WHITE)
        }, LinearLayout.LayoutParams(0, -2, 1f))
        footerTop.addView(TextView(this).apply {
            text = "OFFLINE"; textSize = 10f; typeface = Typeface.DEFAULT_BOLD; setTextColor(turquoise)
            setPadding(dp(9), dp(6), dp(9), dp(6)); background = rounded(Color.argb(35, 0, 194, 168), dp(20))
        })
        footer.addView(footerTop)
        offlineStatus = TextView(this).apply {
            text = "Mapa listo · Guarda una zona para usarla sin internet"; textSize = 11f
            setTextColor(Color.rgb(183, 199, 218)); setPadding(0, dp(5), 0, dp(9))
        }
        footer.addView(offlineStatus)
        val footerActions = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL }
        saveOfflineButton = actionButton("↓  GUARDAR ZONA", turquoise)
        footerActions.addView(saveOfflineButton, LinearLayout.LayoutParams(0, dp(43), 1f))
        val directionsButton = actionButton("IR A", purple)
        footerActions.addView(directionsButton, LinearLayout.LayoutParams(dp(82), dp(43)).apply { marginStart = dp(7) })
        footer.addView(footerActions)
        saveOfflineButton.setOnClickListener { downloadVisibleArea() }
        directionsButton.setOnClickListener { startNavigation() }
        footer.addView(TextView(this).apply {
            text = "© OpenStreetMap · OpenMapTiles · OpenFreeMap"; textSize = 9f
            setTextColor(Color.rgb(139, 157, 179)); setPadding(0, dp(8), 0, 0)
        })
        root.addView(footer, FrameLayout.LayoutParams(-1, -2, Gravity.BOTTOM).apply {
            setMargins(dp(12), 0, dp(12), dp(12))
        })

        setContentView(root)
        mapView.getMapAsync { mapbox ->
            map = mapbox
            mapbox.setStyle(lightStyle) {
                mapbox.cameraPosition = CameraPosition.Builder().target(startPoint).zoom(12.0).build()
                refreshOfflineList()
            }
        }
    }

    private fun searchPlace() {
        val query = searchBox.text.toString().trim()
        if (query.isEmpty()) return
        offlineStatus.text = "Buscando: $query"
        thread {
            try {
                @Suppress("DEPRECATION")
                val results = Geocoder(this, Locale("es", "MX")).getFromLocationName("$query, México", 5)
                runOnUiThread {
                    val place = results?.firstOrNull()
                    if (place != null) {
                        val destination = LatLng(place.latitude, place.longitude)
                        lastDestination = destination
                        map?.animateCamera(CameraUpdateFactory.newLatLngZoom(destination, 15.0))
                        offlineStatus.text = place.getAddressLine(0) ?: "Lugar encontrado"
                    } else {
                        offlineStatus.text = "No se encontró el lugar"
                        Toast.makeText(this, "No se encontró el lugar. Comprueba tu conexión.", Toast.LENGTH_LONG).show()
                    }
                }
            } catch (_: Exception) {
                runOnUiThread {
                    offlineStatus.text = "No fue posible buscar. El mapa guardado sigue disponible."
                    Toast.makeText(this, "La búsqueda requiere conexión a internet.", Toast.LENGTH_LONG).show()
                }
            }
        }
    }

    private fun locateMe() {
        if (checkSelfPermission(Manifest.permission.ACCESS_FINE_LOCATION) != PackageManager.PERMISSION_GRANTED &&
            checkSelfPermission(Manifest.permission.ACCESS_COARSE_LOCATION) != PackageManager.PERMISSION_GRANTED) {
            requestPermissions(arrayOf(Manifest.permission.ACCESS_FINE_LOCATION, Manifest.permission.ACCESS_COARSE_LOCATION), 44)
            return
        }
        try {
            val manager = getSystemService(LOCATION_SERVICE) as LocationManager
            val location: Location? = manager.getProviders(true).mapNotNull { provider ->
                try { manager.getLastKnownLocation(provider) } catch (_: SecurityException) { null }
            }.maxByOrNull { it.time }
            if (location != null) {
                val point = LatLng(location.latitude, location.longitude)
                lastDestination = point
                map?.animateCamera(CameraUpdateFactory.newLatLngZoom(point, 16.0))
                offlineStatus.text = "Ubicación actualizada"
            } else Toast.makeText(this, "Activa el GPS y espera una ubicación reciente.", Toast.LENGTH_LONG).show()
        } catch (_: SecurityException) {
            Toast.makeText(this, "Permiso de ubicación no concedido.", Toast.LENGTH_SHORT).show()
        }
    }

    private fun downloadVisibleArea() {
        val center = map?.cameraPosition?.target ?: startPoint
        val bounds = LatLngBounds.from(
            center.latitude + 0.07, center.longitude + 0.07,
            center.latitude - 0.07, center.longitude - 0.07
        )
        val definition = OfflineTilePyramidRegionDefinition(currentStyle, bounds, 10.0, 15.0, resources.displayMetrics.density)
        saveOfflineButton.isEnabled = false
        saveOfflineButton.alpha = 0.6f
        offlineStatus.text = "Preparando descarga de la zona..."
        val metadata = "BC Maps · ${center.latitude},${center.longitude}".toByteArray(Charsets.UTF_8)

        offlineManager.createOfflineRegion(definition, metadata, object : OfflineManager.CreateOfflineRegionCallback {
            override fun onCreate(region: OfflineRegion) {
                region.setObserver(object : OfflineRegion.OfflineRegionObserver {
                    override fun onStatusChanged(status: OfflineRegionStatus) {
                        val total = status.requiredResourceCount
                        val done = status.completedResourceCount
                        val percent = if (total > 0) (done * 100 / total).toInt().coerceIn(0, 100) else 0
                        runOnUiThread {
                            offlineStatus.text = if (status.isComplete) {
                                "Zona guardada · ${status.completedTileCount} mosaicos disponibles sin conexión"
                            } else "Descargando mapa offline: $percent% ($done/$total recursos)"
                            if (status.isComplete) {
                                region.setDownloadState(OfflineRegion.STATE_INACTIVE)
                                saveOfflineButton.isEnabled = true
                                saveOfflineButton.alpha = 1f
                            }
                        }
                    }
                    override fun onError(error: OfflineRegionError) {
                        runOnUiThread {
                            offlineStatus.text = "Error descargando: ${error.message}"
                            saveOfflineButton.isEnabled = true
                            saveOfflineButton.alpha = 1f
                        }
                    }
                    override fun mapboxTileCountLimitExceeded(limit: Long) {
                        runOnUiThread {
                            offlineStatus.text = "Límite de mosaicos alcanzado ($limit). Reduce el área o zoom."
                            saveOfflineButton.isEnabled = true
                            saveOfflineButton.alpha = 1f
                        }
                    }
                })
                region.setDownloadState(OfflineRegion.STATE_ACTIVE)
                runOnUiThread { offlineStatus.text = "Descargando mapas y etiquetas para uso offline..." }
            }
            override fun onError(error: String) {
                runOnUiThread {
                    offlineStatus.text = "No se pudo iniciar la descarga: $error"
                    saveOfflineButton.isEnabled = true
                    saveOfflineButton.alpha = 1f
                }
            }
        })
    }

    private fun refreshOfflineList() {
        offlineManager.listOfflineRegions(object : OfflineManager.ListOfflineRegionsCallback {
            override fun onList(regions: Array<OfflineRegion>?) {
                if (!regions.isNullOrEmpty()) offlineStatus.text = "${regions.size} zona(s) guardada(s) para uso sin conexión"
            }
            override fun onError(error: String) {
                offlineStatus.text = "Mapa listo · no se pudo consultar el almacenamiento offline"
            }
        })
    }

    private fun startNavigation() {
        val destination = lastDestination
        if (destination == null) {
            Toast.makeText(this, "Busca un destino primero.", Toast.LENGTH_SHORT).show()
            return
        }
        val uri = Uri.parse("google.navigation:q=${destination.latitude},${destination.longitude}&mode=d")
        val intent = Intent(Intent.ACTION_VIEW, uri).setPackage("com.google.android.apps.maps")
        try {
            startActivity(intent)
        } catch (_: Exception) {
            startActivity(Intent(Intent.ACTION_VIEW, Uri.parse(
                "https://www.google.com/maps/dir/?api=1&destination=${destination.latitude},${destination.longitude}"
            )))
        }
    }

    private fun addMapControl(parent: LinearLayout, label: String, action: () -> Unit) {
        val control = TextView(this).apply {
            text = label; textSize = 18f; typeface = Typeface.DEFAULT_BOLD
            gravity = Gravity.CENTER; setTextColor(Color.WHITE)
            setPadding(dp(9), dp(8), dp(9), dp(8)); setBackgroundColor(Color.TRANSPARENT)
        }
        parent.addView(control, LinearLayout.LayoutParams(dp(53), dp(48)))
        control.setOnClickListener { action() }
    }

    private fun actionButton(label: String, color: Int): TextView = TextView(this).apply {
        text = label; textSize = 11f; typeface = Typeface.DEFAULT_BOLD
        gravity = Gravity.CENTER; setTextColor(Color.WHITE); background = rounded(color, dp(13))
        isClickable = true; isFocusable = true
    }

    private fun panelBackground(): GradientDrawable = GradientDrawable().apply {
        setColor(Color.argb(238, 15, 27, 43)); cornerRadius = dp(20).toFloat()
        setStroke(dp(1), Color.argb(55, 117, 164, 214))
    }

    private fun rounded(color: Int, radius: Int): GradientDrawable = GradientDrawable().apply {
        setColor(color); cornerRadius = radius.toFloat()
    }

    private fun dp(value: Int) = (value * resources.displayMetrics.density).toInt()

    override fun onStart() { super.onStart(); mapView.onStart() }
    override fun onResume() { super.onResume(); mapView.onResume() }
    override fun onPause() { mapView.onPause(); super.onPause() }
    override fun onStop() { mapView.onStop(); super.onStop() }
    override fun onSaveInstanceState(outState: Bundle) { super.onSaveInstanceState(outState); mapView.onSaveInstanceState(outState) }
    override fun onLowMemory() { super.onLowMemory(); mapView.onLowMemory() }
    override fun onDestroy() { mapView.onDestroy(); super.onDestroy() }
}
