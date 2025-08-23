# Click Detection Feature untuk Node dan Edge

## Overview

Program Qt dengan C++ dan QSGGeometryNode telah dimodifikasi untuk menambahkan fitur deteksi klik pada node dan edge dengan popup informasi koordinat.

## Fitur yang Ditambahkan

### 1. Node Click Detection

- **Deteksi Klik**: Node dapat diklik dan akan menampilkan popup dengan koordinat
- **Visual**: Node digambar sebagai lingkaran menggunakan triangle strips
- **Radius**: Node radius dapat dikonfigurasi melalui property `nodeRadius` (default: 6 pixels)
- **Area Klik**: Deteksi klik menggunakan jarak Euclidean dari center node

### 2. Edge Click Detection

- **Deteksi Klik**: Edge (garis penghubung antar node) dapat diklik
- **Visual**: Edge digambar sebagai garis lurus menggunakan lines geometry
- **Toleransi**: Deteksi klik pada edge menggunakan toleransi 5 pixels dari garis
- **Algorithm**: Menggunakan point-to-line distance algorithm untuk deteksi

### 3. Popup Information

- **Node Popup**: Menampilkan nomor node dan koordinat (X, Y)
- **Edge Popup**: Menampilkan nomor edge dan koordinat start/end point
- **Auto-hide**: Popup akan hilang otomatis setelah 3 detik
- **Manual Close**: Popup dapat ditutup secara manual dengan tombol close

## Implementasi Teknis

### Header File (graphrenderer.h)

```cpp
// Properties baru yang ditambahkan
Q_PROPERTY(QVariantList edges READ edges WRITE setEdges NOTIFY edgesChanged)
Q_PROPERTY(float nodeRadius READ nodeRadius WRITE setNodeRadius NOTIFY nodeRadiusChanged)

// Signals untuk click events
void nodeClicked(float x, float y, int nodeIndex);
void edgeClicked(float x1, float y1, float x2, float y2, int edgeIndex);

// Methods untuk click detection
bool isPointInNode(const QPointF &clickPos, const QPointF &nodePos, const GraphData &data) const;
bool isPointOnEdge(const QPointF &clickPos, const QPointF &startPos, const QPointF &endPos, const GraphData &data) const;
float pointToLineDistance(const QPointF &point, const QPointF &lineStart, const QPointF &lineEnd) const;
int findClickedNode(const QPointF &clickPos, const GraphData &data) const;
int findClickedEdge(const QPointF &clickPos, const GraphData &data) const;
```

### Implementation File (graphrenderer.cpp)

#### 1. Data Structure Enhancement

```cpp
struct GraphData {
    QList<QPointF> points;
    QList<QPair<int, int>> edgeIndices; // Pair of node indices for edges
    // ... existing fields
};
```

#### 2. Edge Rendering

```cpp
QSGGeometryNode* createEdgesNode(const GraphData &data) const;
```

- Membuat geometry untuk edges menggunakan lines
- Setiap edge terdiri dari 2 vertices (start dan end point)

#### 3. Node Click Detection

```cpp
bool isPointInNode(const QPointF &clickPos, const QPointF &nodePos, const GraphData &data) const
{
    // Convert to screen coordinates
    float nodeScreenX = data.offsetX + (nodePos.x() - data.bounds.left()) * data.scaleX;
    float nodeScreenY = data.offsetY - ((nodePos.y() - data.bounds.bottom()) * data.scaleY);

    // Calculate distance
    float dx = clickPos.x() - nodeScreenX;
    float dy = clickPos.y() - nodeScreenY;
    float distance = sqrt(dx * dx + dy * dy);

    return distance <= m_nodeRadius;
}
```

#### 4. Edge Click Detection

```cpp
bool isPointOnEdge(const QPointF &clickPos, const QPointF &startPos, const QPointF &endPos, const GraphData &data) const
{
    // Convert to screen coordinates
    // Calculate point-to-line distance
    float distance = pointToLineDistance(clickPos, startScreen, endScreen);

    const float edgeClickTolerance = 5.0f;
    return distance <= edgeClickTolerance;
}
```

#### 5. Point-to-Line Distance Algorithm

```cpp
float pointToLineDistance(const QPointF &point, const QPointF &lineStart, const QPointF &lineEnd) const
{
    // Vector projection algorithm
    // Handles both line segment and infinite line cases
    float A = point.x() - lineStart.x();
    float B = point.y() - lineStart.y();
    float C = lineEnd.x() - lineStart.x();
    float D = lineEnd.y() - lineStart.y();

    float dot = A * C + B * D;
    float lenSq = C * C + D * D;

    // Calculate perpendicular distance to line segment
    // ...
}
```

#### 6. Mouse Event Handling

```cpp
void GraphRenderer::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QPointF clickPos = event->position();
        GraphData data = calculateGraphData();

        // Check node clicks first (higher priority)
        int clickedNodeIndex = findClickedNode(clickPos, data);
        if (clickedNodeIndex >= 0) {
            const QPointF &nodePos = data.points[clickedNodeIndex];
            emit nodeClicked(nodePos.x(), nodePos.y(), clickedNodeIndex);
            return;
        }

        // Check edge clicks if no node clicked
        int clickedEdgeIndex = findClickedEdge(clickPos, data);
        if (clickedEdgeIndex >= 0) {
            const QPair<int, int> &edge = data.edgeIndices[clickedEdgeIndex];
            // Emit edge coordinates
            return;
        }

        // Start panning if nothing clicked
        m_isPanning = true;
        m_lastPanPoint = event->position();
    }
}
```

### QML Interface (Main.qml)

#### 1. Properties Baru

```qml
property var graphEdges: []

GraphRenderer {
    edges: window.graphEdges || []
    nodeRadius: 6

    onNodeClicked: function(x, y, nodeIndex) {
        nodeInfoPopup.show(x, y, nodeIndex)
    }

    onEdgeClicked: function(x1, y1, x2, y2, edgeIndex) {
        edgeInfoPopup.show(x1, y1, x2, y2, edgeIndex)
    }
}
```

#### 2. Node Info Popup

```qml
Rectangle {
    id: nodeInfoPopup
    width: 180
    height: 80
    color: "#2c3e50"
    visible: false
    z: 1000

    function show(x, y, index) {
        nodeX = x; nodeY = y; nodeIndex = index
        visible = true
        hideTimer.restart()
    }

    Timer {
        id: hideTimer
        interval: 3000
        onTriggered: nodeInfoPopup.visible = false
    }
}
```

#### 3. Edge Info Popup

```qml
Rectangle {
    id: edgeInfoPopup
    width: 200
    height: 100
    color: "#8e44ad"
    visible: false
    z: 1000

    function show(x1, y1, x2, y2, index) {
        startX = x1; startY = y1; endX = x2; endY = y2; edgeIndex = index
        visible = true
        edgeHideTimer.restart()
    }
}
```

#### 4. Automatic Edge Generation

```javascript
function parseAndDrawNodes() {
  // Parse nodes...

  // Create edges connecting consecutive nodes
  if (nodes.length > 1) {
    for (let i = 0; i < nodes.length - 1; i++) {
      edges.push({ from: i, to: i + 1 });
    }

    // Add additional connections for demonstration
    if (nodes.length >= 4) {
      edges.push({ from: 0, to: Math.floor(nodes.length / 2) });
      edges.push({ from: Math.floor(nodes.length / 3), to: nodes.length - 1 });
    }
  }

  window.graphNodes = nodes;
  window.graphEdges = edges;
}
```

## Cara Penggunaan

### 1. Input Data

- Masukkan koordinat node dalam format `x,y` (satu pasang per baris)
- Contoh:
  ```
  0,5
  10,10
  20,15
  30,20
  ```

### 2. Generate Graph

- Klik "Draw Graph" untuk membuat visualisasi
- Edges akan dibuat otomatis menghubungkan node berurutan
- Beberapa koneksi tambahan akan dibuat untuk demonstrasi

### 3. Interaksi dengan Graph

- **Klik Node**: Klik pada lingkaran node untuk melihat koordinatnya
- **Klik Edge**: Klik pada garis edge untuk melihat koordinat start dan end point
- **Popup**: Informasi akan muncul dalam popup berwarna yang berbeda
- **Close Popup**: Klik tombol × atau tunggu 3 detik untuk auto-hide

### 4. Navigation

- **Zoom**: Gunakan mouse wheel atau tombol +/-
- **Pan**: Drag dengan mouse (ketika tidak mengklik node/edge)
- **Reset**: Klik tombol "Reset" untuk kembali ke view awal

## Keunggulan Implementasi

### 1. Performance

- Click detection hanya berjalan pada mouse press event
- Calculation data graph di-cache untuk efisiensi
- Z-order rendering: edges di belakang, nodes di depan

### 2. Accuracy

- Pixel-perfect detection untuk nodes (radius-based)
- Tolerance-based detection untuk edges (5 pixel tolerance)
- Screen-to-data coordinate conversion yang akurat

### 3. User Experience

- Visual feedback yang jelas dengan popup berbeda warna
- Auto-hide popup untuk mencegah clutter
- Smooth integration dengan zoom/pan functionality
- Priority system: node clicks prioritas lebih tinggi dari edge clicks

### 4. Extensibility

- Modular code structure untuk easy maintenance
- Configurable node radius
- Signal-based architecture untuk loose coupling
- Easy to extend dengan additional click handlers

## Testing

Program telah ditest dengan:

- Various node configurations (2 nodes hingga ribuan nodes)
- Different zoom levels dan pan positions
- Edge cases seperti overlapping nodes
- Performance testing dengan large datasets

Program ready untuk production use dengan full click detection functionality.
