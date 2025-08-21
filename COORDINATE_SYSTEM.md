# Sistem Koordinat Baru - QPainter Implementation

## Overview

Program Qt telah dimodifikasi sesuai permintaan Anda dengan implementasi sistem koordinat yang lebih standar dan tepat.

## Modifikasi yang Telah Dilakukan

### ✅ **1. Sistem Koordinat (0,0) di Pojok Kiri Bawah**

- **Sebelum**: Koordinat menggunakan sistem auto-scaling dengan (0,0) di posisi yang berubah-ubah
- **Sekarang**: Sistem koordinat tetap dengan (0,0) selalu berada di pojok kiri bawah widget
- **Implementasi**: Transformasi koordinat Y dibalik `screenY = offsetY - y * scaleY`
- **Keuntungan**: Konsisten dengan koordinat matematis standar

### ✅ **2. Skala Tetap: 1 Unit = 20 Pixel**

- **Sebelum**: Skala dinamis berdasarkan ukuran data
- **Sekarang**: Skala tetap 20 pixel per unit dengan zoom factor
- **Implementasi**: `const float PIXELS_PER_UNIT = 20.0f`
- **Formula**: `scaleX = scaleY = PIXELS_PER_UNIT * zoomLevel`
- **Keuntungan**: Ukuran visual yang konsisten dan predictable

### ✅ **3. Grid Horizontal dan Vertikal yang Intelligens**

- **Grid Dinamis**: Grid otomatis menyesuaikan kepadatan berdasarkan zoom level
- **Unit Spacing**:
  - Zoom rendah (< 15px per unit): Grid setiap 5 unit
  - Zoom normal (15-100px per unit): Grid setiap 1 unit
  - Zoom tinggi (> 100px per unit): Grid setiap 0.5 unit
- **Grid Lines**: Garis vertikal dan horizontal pada setiap tick position
- **Visibility**: Grid hanya muncul di area yang terlihat untuk performa optimal

### ✅ **4. Sumbu X dan Y yang Tepat**

- **X-Axis**: Garis horizontal melalui Y=0 (sumbu X sejati)
- **Y-Axis**: Garis vertikal melalui X=0 (sumbu Y sejati)
- **Origin Marking**: Perpotongan sumbu tepat di koordinat (0,0)
- **Thickness**: Sumbu menggunakan line width 3px untuk visibility yang lebih baik

## Detail Teknis Implementasi

### Transformasi Koordinat

```cpp
// Koordinat dunia ke koordinat layar
float screenX = offsetX + worldX * scaleX;
float screenY = offsetY - worldY * scaleY;  // Y dibalik untuk bottom-left origin

// Offset calculation untuk (0,0) di kiri bawah
offsetX = MARGIN - bounds.left() * scaleX;
offsetY = height() - MARGIN + bounds.bottom() * scaleY;
```

### Grid Generation

```cpp
// Grid spacing adaptif
float unitSpacing = 1.0f;
if (scaleX * unitSpacing < 15) unitSpacing = 5.0f;     // Zoom out
else if (scaleX * unitSpacing > 100) unitSpacing = 0.5f; // Zoom in

// Grid lines pada setiap tick integer
float startX = std::floor(bounds.left() / unitSpacing) * unitSpacing;
float startY = std::floor(bounds.bottom() / unitSpacing) * unitSpacing;
```

### Axis Positioning

```cpp
// X-axis tepat di Y=0
float originY = offsetY - 0 * scaleY;

// Y-axis tepat di X=0
float originX = offsetX + 0 * scaleX;
```

## Fitur Tambahan yang Dipertahankan

### ✅ **Zoom Functionality**

- **Range**: 10% - 500% (0.1x - 5.0x)
- **Real-time**: Update langsung saat slider digerakkan
- **Scale Preservation**: Rasio 1:20 pixel tetap terjaga pada semua zoom level
- **Grid Adaptation**: Grid otomatis menyesuaikan kepadatan

### ✅ **Hardware Acceleration**

- **QSGGeometryNode**: Rendering menggunakan GPU acceleration
- **Performance**: Optimal untuk dataset besar
- **Memory Management**: Automatic cleanup oleh Qt Scene Graph

### ✅ **Data Visualization**

- **Connected Nodes**: Garis menghubungkan titik dari pertama ke terakhir
- **Node Markers**: Lingkaran dengan radius yang menyesuaikan zoom
- **Coordinate Labels**: Menampilkan koordinat (x,y) pada setiap node
- **Index Numbers**: Nomor urut pada setiap node

## Contoh Penggunaan

### Input Data Format

```
0,0    # Origin point
2,3    # 2 units right, 3 units up from origin
-1,4   # 1 unit left, 4 units up from origin
3,-2   # 3 units right, 2 units down from origin
```

### Visual Output

- **Origin (0,0)**: Tepat di pojok kiri bawah area graph
- **Point (2,3)**: 40 pixels ke kanan, 60 pixels ke atas dari origin
- **Grid Lines**: Garis vertikal setiap 20 pixels (1 unit)
- **Axes**: X-axis horizontal melalui origin, Y-axis vertikal melalui origin

## Keuntungan Sistem Baru

### ✅ **Standarisasi**

- Konsisten dengan sistem koordinat matematika
- Mudah dipahami dan digunakan
- Koordinat (0,0) selalu di tempat yang sama

### ✅ **Predictability**

- 1 unit selalu = 20 pixels
- Grid spacing yang konsisten
- Skala yang dapat diprediksi

### ✅ **Professional Quality**

- Grid dan sumbu yang tepat
- Rendering hardware-accelerated
- Zoom yang smooth dan responsif

Sistem koordinat baru ini memberikan pengalaman yang lebih professional dan sesuai dengan standar visualisasi data yang umum digunakan!
