# Line Intersection Detection Feature

## Overview

Fitur deteksi perpotongan antar garis (edge) telah ditambahkan ke program Qt dengan C++ dan QSGGeometryNode. Fitur ini menggunakan algoritma geometri untuk mendeteksi di mana dua garis berpotongan dan menggambar titik perpotongan tersebut.

## Fitur yang Ditambahkan

### 1. Algoritma Deteksi Perpotongan Garis

- **Metode**: Parametric line intersection algorithm
- **Input**: Dua garis yang didefinisikan oleh titik start dan end
- **Output**: Koordinat titik perpotongan (jika ada)
- **Akurasi**: Presisi double untuk perhitungan yang akurat

### 2. Visual Intersection Points

- **Rendering**: Titik perpotongan digambar sebagai lingkaran kecil berwarna merah
- **Radius**: 5 pixels (dapat disesuaikan dengan zoom level)
- **Warna**: Merah (#e74c3c) untuk visibility yang baik
- **Z-order**: Ditampilkan di atas edges dan nodes

### 3. Console Logging

- **Format**: "Intersection at (x, y) between Edge(start1 -> end1) and Edge(start2 -> end2)"
- **Precision**: 2 decimal places untuk koordinat
- **Debug Output**: Menggunakan qDebug() untuk output ke console

## Implementasi Teknis

### Header File (graphrenderer.h)

#### Struktur Data Baru:

```cpp
struct IntersectionPoint {
    QPointF point;           // Koordinat perpotongan
    int edge1Index;          // Index edge pertama
    int edge2Index;          // Index edge kedua
    Edge edge1;              // Data edge pertama
    Edge edge2;              // Data edge kedua
};
```

#### Method Signatures:

```cpp
// Core intersection algorithm
bool findLineIntersection(const QPointF &p1, const QPointF &p2,
                         const QPointF &p3, const QPointF &p4,
                         QPointF &intersection) const;

// Find all intersections between all edges
QList<IntersectionPoint> findAllIntersections(const GraphData &data) const;

// Render intersection points
QSGGeometryNode* createIntersectionPointsNode(const QList<IntersectionPoint> &intersections,
                                              const GraphData &data) const;
```

### Implementation File (graphrenderer.cpp)

#### 1. Algoritma Perpotongan Garis

```cpp
bool GraphRenderer::findLineIntersection(const QPointF &p1, const QPointF &p2,
                                        const QPointF &p3, const QPointF &p4,
                                        QPointF &intersection) const
{
    // Parametric line equations:
    // Line 1: P = p1 + t * (p2 - p1)
    // Line 2: P = p3 + s * (p4 - p3)

    double x1 = p1.x(), y1 = p1.y();
    double x2 = p2.x(), y2 = p2.y();
    double x3 = p3.x(), y3 = p3.y();
    double x4 = p4.x(), y4 = p4.y();

    // Calculate denominator
    double denom = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);

    // Check for parallel lines
    if (std::abs(denom) < 1e-10) {
        return false; // Lines are parallel
    }

    // Calculate parameters t and s
    double t = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / denom;
    double s = -((x1 - x2) * (y1 - y3) - (y1 - y2) * (x1 - x3)) / denom;

    // Check if intersection is within both line segments
    if (t >= 0.0 && t <= 1.0 && s >= 0.0 && s <= 1.0) {
        intersection.setX(x1 + t * (x2 - x1));
        intersection.setY(y1 + t * (y2 - y1));
        return true;
    }

    return false; // Intersection outside line segments
}
```

**Penjelasan Algoritma:**

1. **Parametric Equations**: Setiap garis direpresentasikan sebagai persamaan parametrik
2. **System of Linear Equations**: Menyelesaikan sistem persamaan untuk mencari parameter t dan s
3. **Segment Check**: Memastikan perpotongan berada dalam kedua segmen garis (0 ≤ t ≤ 1 dan 0 ≤ s ≤ 1)
4. **Parallel Line Handling**: Mendeteksi garis paralel dengan mengecek denominator mendekati nol

#### 2. Deteksi Semua Perpotongan

```cpp
QList<GraphRenderer::IntersectionPoint> GraphRenderer::findAllIntersections(const GraphData &data) const
{
    QList<IntersectionPoint> intersections;

    // Pairwise comparison of all edges
    for (int i = 0; i < data.edges.size(); ++i) {
        for (int j = i + 1; j < data.edges.size(); ++j) {
            const Edge &edge1 = data.edges[i];
            const Edge &edge2 = data.edges[j];

            // Skip edges that share a common node
            if (edge1.startNodeIndex == edge2.startNodeIndex ||
                edge1.startNodeIndex == edge2.endNodeIndex ||
                edge1.endNodeIndex == edge2.startNodeIndex ||
                edge1.endNodeIndex == edge2.endNodeIndex) {
                continue;
            }

            QPointF intersectionPoint;
            if (findLineIntersection(edge1.startPoint, edge1.endPoint,
                                   edge2.startPoint, edge2.endPoint,
                                   intersectionPoint)) {

                // Store intersection data
                IntersectionPoint intersection;
                intersection.point = intersectionPoint;
                intersection.edge1Index = i;
                intersection.edge2Index = j;
                intersection.edge1 = edge1;
                intersection.edge2 = edge2;

                intersections.append(intersection);

                // Log to console
                qDebug() << QString("Intersection at (%1, %2) between Edge(%3,%4 -> %5,%6) and Edge(%7,%8 -> %9,%10)")
                    .arg(intersectionPoint.x(), 0, 'f', 2)
                    .arg(intersectionPoint.y(), 0, 'f', 2)
                    .arg(edge1.startPoint.x(), 0, 'f', 2)
                    .arg(edge1.startPoint.y(), 0, 'f', 2)
                    .arg(edge1.endPoint.x(), 0, 'f', 2)
                    .arg(edge1.endPoint.y(), 0, 'f', 2)
                    .arg(edge2.startPoint.x(), 0, 'f', 2)
                    .arg(edge2.startPoint.y(), 0, 'f', 2)
                    .arg(edge2.endPoint.x(), 0, 'f', 2)
                    .arg(edge2.endPoint.y(), 0, 'f', 2);
            }
        }
    }

    return intersections;
}
```

**Optimisasi:**

- **Pairwise Comparison**: O(n²) complexity untuk n edges
- **Skip Adjacent Edges**: Mengabaikan edges yang berbagi node untuk menghindari false positive
- **Comprehensive Logging**: Detail lengkap untuk debugging

#### 3. Rendering Intersection Points

```cpp
QSGGeometryNode* GraphRenderer::createIntersectionPointsNode(const QList<IntersectionPoint> &intersections,
                                                            const GraphData &data) const
{
    if (intersections.isEmpty()) {
        return nullptr;
    }

    // Create small circles for intersection points
    int trianglesPerCircle = 8;
    int verticesPerCircle = trianglesPerCircle * 3;
    int totalVertices = intersections.size() * verticesPerCircle;

    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), totalVertices);
    geometry->setDrawingMode(QSGGeometry::DrawTriangles);

    QSGGeometry::Point2D *vertices = geometry->vertexDataAsPoint2D();
    int vertexIndex = 0;

    // Zoom-adaptive radius
    float intersectionRadius = 5.0f * static_cast<float>(m_zoomLevel);
    intersectionRadius = std::max(2.0f, intersectionRadius);

    for (const IntersectionPoint &intersection : intersections) {
        QPointF screenPos = worldToScreen(intersection.point, data);
        float centerX = screenPos.x();
        float centerY = screenPos.y();

        // Create circle using triangles
        for (int i = 0; i < trianglesPerCircle; ++i) {
            float angle1 = 2.0f * M_PI * i / trianglesPerCircle;
            float angle2 = 2.0f * M_PI * (i + 1) / trianglesPerCircle;

            vertices[vertexIndex++].set(centerX, centerY);
            vertices[vertexIndex++].set(centerX + intersectionRadius * std::cos(angle1),
                                       centerY + intersectionRadius * std::sin(angle1));
            vertices[vertexIndex++].set(centerX + intersectionRadius * std::cos(angle2),
                                       centerY + intersectionRadius * std::sin(angle2));
        }
    }

    // Red material for visibility
    QSGFlatColorMaterial *material = new QSGFlatColorMaterial;
    material->setColor(QColor("#e74c3c"));

    QSGGeometryNode *node = new QSGGeometryNode;
    node->setGeometry(geometry);
    node->setFlag(QSGNode::OwnsGeometry);
    node->setMaterial(material);
    node->setFlag(QSGNode::OwnsMaterial);

    return node;
}
```

#### 4. Integration dalam Rendering Pipeline

```cpp
QSGNode* GraphRenderer::updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *)
{
    // ... existing rendering code ...

    // Add intersection detection and rendering
    QList<IntersectionPoint> intersections = findAllIntersections(data);
    if (QSGGeometryNode *intersectionNode = createIntersectionPointsNode(intersections, data)) {
        rootNode->appendChildNode(intersectionNode);
    }

    return rootNode;
}
```

## Test Cases

### Test Case 1: Simple Cross Intersection

```
Input Nodes:
0,0
20,0
20,20
0,20
10,10

Expected Edges (consecutive):
(0,0) -> (20,0)
(20,0) -> (20,20)
(20,20) -> (0,20)
(0,20) -> (10,10)

Expected Intersection:
None (no crossing edges in consecutive connection)
```

### Test Case 2: Cross Pattern

```
Input Nodes:
0,0
20,0
20,20
0,20
10,10
10,30
30,10
30,30

Expected Intersections:
Multiple intersections depending on edge connectivity
```

### Test Case 3: Complex Grid

```
Input: Grid pattern 3x3
Expected: Multiple intersection points at grid intersections
Console Output: Detailed intersection coordinates
```

## Konsol Output Example

```
Intersection at (15.00, 10.00) between Edge(0.00,0.00 -> 30.00,20.00) and Edge(0.00,20.00 -> 30.00,0.00)
Intersection at (10.00, 15.00) between Edge(5.00,0.00 -> 15.00,30.00) and Edge(0.00,15.00 -> 20.00,15.00)
```

## Keunggulan Implementasi

### 1. Mathematical Accuracy

- **Double Precision**: Perhitungan menggunakan double untuk akurasi tinggi
- **Robust Algorithm**: Algoritma parametrik yang stabil untuk berbagai kasus
- **Edge Case Handling**: Menangani garis paralel dan bersinggungan

### 2. Performance Optimization

- **Early Exit**: Skip edges yang berbagi node untuk efisiensi
- **Minimal Memory**: Efficient data structure untuk intersection points
- **Zoom Adaptive**: Radius intersection points menyesuaikan zoom level

### 3. Visual Clarity

- **Distinct Color**: Merah untuk membedakan dari nodes dan edges
- **Appropriate Size**: 5 pixel radius yang visible tapi tidak mengganggu
- **Z-order Correct**: Intersection points di atas semua elemen lain

### 4. Debugging Support

- **Comprehensive Logging**: Informasi lengkap untuk setiap intersection
- **Formatted Output**: Koordinat dengan 2 decimal precision
- **Edge Information**: Detail edge yang berpotongan untuk analysis

## Use Cases

### 1. Graph Analysis

- Deteksi kompleksitas visual dalam graph
- Identifikasi titik-titik penting dalam network
- Analisis interseksi dalam layout algorithm

### 2. Engineering Applications

- Circuit layout verification
- Path crossing detection
- Geometric constraint analysis

### 3. Educational Tool

- Visualisasi algoritma geometri
- Demonstrasi line intersection theory
- Interactive geometry learning

## Future Enhancements

### 1. Performance Improvements

- Spatial indexing untuk datasets besar
- Parallel processing untuk intersection detection
- Caching hasil intersection

### 2. Additional Features

- Intersection angle calculation
- Near-miss detection (almost intersecting)
- Intersection clustering analysis

### 3. User Interface

- Click pada intersection point untuk detail
- Filter intersection berdasarkan kriteria
- Export intersection data

Program sekarang memiliki sistem deteksi intersection yang komprehensif dan akurat!
