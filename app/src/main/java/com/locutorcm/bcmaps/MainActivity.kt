package com.locutorcm.bcmaps

import android.Manifest
import android.app.Activity
import android.content.pm.PackageManager
import android.graphics.Color
import android.location.Geocoder
import android.location.Location
import android.location.LocationManager
import android.os.Bundle
import android.view.Gravity
import android.view.inputmethod.EditorInfo
import android.widget.Button
import android.widget.EditText
import android.widget.FrameLayout
import android.widget.LinearLayout
import android.widget.TextView
import android.widget.Toast
import org.maplibre.android.MapLibre
import org.maplibre.android.camera.CameraPosition
import org.maplibre.android.camera.CameraUpdateFactory
import org.maplibre.android.geometry.LatLng
import org.maplibre.android.maps.MapLibreMap
import org.maplibre.android.maps.MapView
import java.util.Locale
import kotlin.concurrent.thread

class MainActivity : Activity() {
    private lateinit var mapView: MapView
    private var map: MapLibreMap? = null
    private lateinit var searchBox: EditText
    private val startPoint = LatLng(31.8667, -116.5964)
    private val lightStyle = "https://tiles.openfreemap.org/styles/liberty"
    private val darkStyle = "https://tiles.openfreemap.org/styles/dark"

    override fun onCreate(savedInstanceState: Bundle?) {
        super.onCreate(savedInstanceState)
        MapLibre.getInstance(this)

        val root = FrameLayout(this)
        mapView = MapView(this)
        root.addView(mapView, FrameLayout.LayoutParams(-1, -1))
        mapView.onCreate(savedInstanceState)

        val header = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(dp(14), dp(10), dp(14), dp(10))
            background = rounded(Color.WHITE, dp(20))
            elevation = dp(8).toFloat()
        }
        val headerParams = FrameLayout.LayoutParams(-1, -2, Gravity.TOP)
        headerParams.setMargins(dp(12), dp(12), dp(12), 0)
        root.addView(header, headerParams)

        header.addView(TextView(this).apply {
            text = "📍  BC Maps"
            textSize = 21f
            setTextColor(Color.rgb(23, 33, 43))
            typeface = android.graphics.Typeface.DEFAULT_BOLD
            setPadding(dp(4), 0, 0, dp(7))
        })

        val searchRow = LinearLayout(this).apply { orientation = LinearLayout.HORIZONTAL }
        searchBox = EditText(this).apply {
            hint = "Buscar lugares o direcciones"
            textSize = 14f
            setSingleLine(true)
            imeOptions = EditorInfo.IME_ACTION_SEARCH
            setPadding(dp(12), 0, dp(8), 0)
            setTextColor(Color.rgb(23, 33, 43))
            background = rounded(Color.rgb(244, 247, 250), dp(13))
        }
        searchRow.addView(searchBox, LinearLayout.LayoutParams(0, dp(48), 1f))
        val search = Button(this).apply {
            text = "Buscar"
            isAllCaps = false
            textSize = 12f
            setTextColor(Color.WHITE)
            background = rounded(Color.rgb(22, 135, 255), dp(13))
        }
        searchRow.addView(search, LinearLayout.LayoutParams(dp(86), dp(48)))
        header.addView(searchRow)
        search.setOnClickListener { searchPlace() }
        searchBox.setOnEditorActionListener { _, action, _ ->
            if (action == EditorInfo.IME_ACTION_SEARCH) { searchPlace(); true } else false
        }

        val categories = LinearLayout(this).apply {
            orientation = LinearLayout.HORIZONTAL
            setPadding(0, dp(9), 0, 0)
        }
        listOf("Restaurantes", "Cafés", "Gasolineras", "Hoteles", "Farmacias", "Playas").forEach { name ->
            val chip = TextView(this).apply {
                text = name
                textSize = 11f
                setTextColor(Color.rgb(35, 70, 95))
                setPadding(dp(10), dp(8), dp(10), dp(8))
                background = rounded(Color.rgb(239, 246, 250), dp(18))
            }
            val lp = LinearLayout.LayoutParams(-2, -2)
            lp.marginEnd = dp(6)
            categories.addView(chip, lp)
            chip.setOnClickListener { searchBox.setText(name); searchPlace() }
        }
        val horizontal = android.widget.HorizontalScrollView(this).apply {
            isHorizontalScrollBarEnabled = false
            addView(categories)
        }
        header.addView(horizontal)

        val controls = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            background = rounded(Color.WHITE, dp(18))
            elevation = dp(7).toFloat()
        }
        addControl(controls, "＋") { map?.animateCamera(CameraUpdateFactory.zoomIn()) }
        addControl(controls, "－") { map?.animateCamera(CameraUpdateFactory.zoomOut()) }
        addControl(controls, "◎") { locateMe() }
        addControl(controls, "Mapa") { map?.setStyle(lightStyle) }
        addControl(controls, "Oscuro") { map?.setStyle(darkStyle) }
        root.addView(controls, FrameLayout.LayoutParams(-2, -2, Gravity.END or Gravity.CENTER_VERTICAL).apply {
            setMargins(0, dp(80), dp(13), dp(35))
        })

        val footer = LinearLayout(this).apply {
            orientation = LinearLayout.VERTICAL
            setPadding(dp(16), dp(13), dp(16), dp(13))
            background = rounded(Color.WHITE, dp(21))
            elevation = dp(9).toFloat()
        }
        footer.addView(TextView(this).apply {
            text = "Explora México"
            textSize = 17f
            setTextColor(Color.rgb(23, 33, 43))
            typeface = android.graphics.Typeface.DEFAULT_BOLD
        })
        footer.addView(TextView(this).apply {
            text = "Mapa vectorial · Ensenada, Baja California"
            textSize = 12f
            setTextColor(Color.rgb(91, 108, 122))
            setPadding(0, dp(4), 0, dp(7))
        })
        footer.addView(TextView(this).apply {
            text = "© OpenStreetMap contributors · OpenMapTiles · OpenFreeMap"
            textSize = 9f
            setTextColor(Color.DKGRAY)
        })
        root.addView(footer, FrameLayout.LayoutParams(-1, -2, Gravity.BOTTOM).apply {
            setMargins(dp(12), 0, dp(12), dp(12))
        })

        setContentView(root)
        mapView.getMapAsync { mapbox ->
            map = mapbox
            mapbox.setStyle(lightStyle) {
                mapbox.cameraPosition = CameraPosition.Builder().target(startPoint).zoom(12.0).build()
            }
        }
    }

    private fun addControl(parent: LinearLayout, label: String, action: () -> Unit) {
        val item = TextView(this).apply {
            text = label
            textSize = 13f
            gravity = Gravity.CENTER
            setTextColor(Color.rgb(27, 48, 66))
            setPadding(dp(10), dp(11), dp(10), dp(11))
        }
        parent.addView(item, LinearLayout.LayoutParams(dp(58), dp(47)))
        item.setOnClickListener { action() }
    }

    private fun searchPlace() {
        val query = searchBox.text.toString().trim()
        if (query.isEmpty()) return
        thread {
            try {
                @Suppress("DEPRECATION")
                val matches = Geocoder(this, Locale("es", "MX")).getFromLocationName("$query, México", 1)
                runOnUiThread {
                    val result = matches?.firstOrNull()
                    if (result != null) {
                        map?.animateCamera(CameraUpdateFactory.newLatLngZoom(
                            LatLng(result.latitude, result.longitude), 15.0
                        ))
                    } else Toast.makeText(this, "No se encontró el lugar", Toast.LENGTH_SHORT).show()
                }
            } catch (_: Exception) {
                runOnUiThread { Toast.makeText(this, "No fue posible buscar. Comprueba tu conexión.", Toast.LENGTH_LONG).show() }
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
            val last: Location? = manager.getProviders(true).mapNotNull { provider ->
                try { manager.getLastKnownLocation(provider) } catch (_: SecurityException) { null }
            }.maxByOrNull { it.time }
            if (last != null) {
                map?.animateCamera(CameraUpdateFactory.newLatLngZoom(LatLng(last.latitude, last.longitude), 16.0))
            } else Toast.makeText(this, "No hay una ubicación reciente. Activa el GPS y vuelve a tocar.", Toast.LENGTH_LONG).show()
        } catch (_: SecurityException) {
            Toast.makeText(this, "Permiso de ubicación no concedido", Toast.LENGTH_SHORT).show()
        }
    }

    private fun rounded(color: Int, radius: Int): android.graphics.drawable.Drawable =
        android.graphics.drawable.GradientDrawable().apply {
            setColor(color)
            cornerRadius = radius.toFloat()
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
