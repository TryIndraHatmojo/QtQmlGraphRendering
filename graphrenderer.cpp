#include "graphrenderer.h"
#include <QtQuick/QSGGeometry>
#include <QtQuick/QQuickWindow>
#include <QtGui/QColor>
#include <QtGui/QPainter>
#include <QtGui/QPixmap>
#include <QtCore/QDebug>
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

GraphRenderer::GraphRenderer(QQuickItem *parent)
    : QQuickItem(parent)
    , m_gridColor("#f0f0f0")
    , m_axisColor("#333333")
    , m_lineColor("#2196f3")
    , m_nodeColor("#ff5722")
    , m_tickLabelColor("#666666")
    , m_tickLabelSize(10)
    , m_zoomLevel(1.0)
    , m_geometryChanged(false)
{
    setFlag(ItemHasContents, true);
    setAcceptedMouseButtons(Qt::LeftButton);
    m_tickFont.setPixelSize(m_tickLabelSize);
    m_tickFont.setFamily("Arial");
}

void GraphRenderer::setNodes(const QVariantList &nodes)
{
    if (m_nodes != nodes) {
        m_nodes = nodes;
        m_geometryChanged = true;
        emit nodesChanged();
        update();
    }
}

void GraphRenderer::setGridColor(const QColor &color)
{
    if (m_gridColor != color) {
        m_gridColor = color;
        emit gridColorChanged();
        update();
    }
}

void GraphRenderer::setAxisColor(const QColor &color)
{
    if (m_axisColor != color) {
        m_axisColor = color;
        emit axisColorChanged();
        update();
    }
}

void GraphRenderer::setLineColor(const QColor &color)
{
    if (m_lineColor != color) {
        m_lineColor = color;
        emit lineColorChanged();
        update();
    }
}

void GraphRenderer::setNodeColor(const QColor &color)
{
    if (m_nodeColor != color) {
        m_nodeColor = color;
        emit nodeColorChanged();
        update();
    }
}

void GraphRenderer::setTickLabelColor(const QColor &color)
{
    if (m_tickLabelColor != color) {
        m_tickLabelColor = color;
        emit tickLabelColorChanged();
        update();
    }
}

void GraphRenderer::setTickLabelSize(int size)
{
    if (m_tickLabelSize != size) {
        m_tickLabelSize = size;
        m_tickFont.setPixelSize(size);
        emit tickLabelSizeChanged();
        update();
    }
}

void GraphRenderer::setZoomLevel(qreal level)
{
    if (qAbs(m_zoomLevel - level) > 0.001) {
        m_zoomLevel = level;
        m_geometryChanged = true;
        emit zoomLevelChanged();
        update();
    }
}

GraphRenderer::GraphData GraphRenderer::calculateGraphData() const
{
    GraphData data;
    
    // Convert QVariantList to QPointF list
    for (const QVariant &nodeVar : m_nodes) {
        QVariantMap nodeMap = nodeVar.toMap();
        if (nodeMap.contains("x") && nodeMap.contains("y")) {
            float x = nodeMap["x"].toFloat();
            float y = nodeMap["y"].toFloat();
            data.points.append(QPointF(x, y));
        }
    }
    
    if (data.points.isEmpty()) {
        return data;
    }
    
    // Create edges connecting consecutive nodes
    for (int i = 0; i < data.points.size() - 1; ++i) {
        Edge edge;
        edge.startNodeIndex = i;
        edge.endNodeIndex = i + 1;
        edge.startPoint = data.points[i];
        edge.endPoint = data.points[i + 1];
        data.edges.append(edge);
    }
    
    // Calculate bounds for data
    float minX = data.points[0].x();
    float maxX = data.points[0].x();
    float minY = data.points[0].y();
    float maxY = data.points[0].y();
    
    for (const QPointF &point : data.points) {
        minX = std::min(minX, (float)point.x());
        maxX = std::max(maxX, (float)point.x());
        minY = std::min(minY, (float)point.y());
        maxY = std::max(maxY, (float)point.y());
    }
    
    // Extend bounds to include origin (0,0) and add padding
    minX = std::min(minX, 0.0f) - 2.0f;
    minY = std::min(minY, 0.0f) - 2.0f;
    maxX = std::max(maxX, 0.0f) + 2.0f;
    maxY = std::max(maxY, 0.0f) + 2.0f;
    
    data.bounds = QRectF(minX, minY, maxX - minX, maxY - minY);
    
    // Use available widget size to fit the graph optimally
    float availableWidth = width() - 80;  // Leave 40px margin on each side
    float availableHeight = height() - 80; // Leave 40px margin top/bottom
    
    // Calculate scale based on available space and desired fit
    float scaleFromWidth = availableWidth / data.bounds.width();
    float scaleFromHeight = availableHeight / data.bounds.height();
    
    // Use the smaller scale to fit everything in view, but apply zoom
    float baseScale = std::min(scaleFromWidth, scaleFromHeight);
    data.scaleX = data.scaleY = baseScale * m_zoomLevel;
    
    // Center the coordinate system in the widget
    // Position (0,0) appropriately within the available space
    float graphWidth = data.bounds.width() * data.scaleX;
    float graphHeight = data.bounds.height() * data.scaleY;
    
    // Center horizontally
    data.offsetX = (width() - graphWidth) / 2.0f - data.bounds.left() * data.scaleX;
    
    // 🔧 PERBAIKAN: Naikkan base sumbu Y agar lebih terlihat
    // Position with (0,0) at bottom-left of the coordinate system + BASE OFFSET
    const float Y_BASE_OFFSET = 450.0f; // Base offset untuk memastikan sumbu Y terlihat
    data.offsetY = height() - Y_BASE_OFFSET + data.bounds.bottom() * data.scaleY;
    
    // 🔧 MODIFIKASI: Grid spacing dengan detail yang lebih baik
    float unitSpacing = 1.0f;
    
    // Adjust grid density based on effective scale - lebih granular
    if (data.scaleX < 10) {
        unitSpacing = 10.0f; // 10 unit spacing when very zoomed out
    } else if (data.scaleX < 20) {
        unitSpacing = 5.0f;  // 5 unit spacing when zoomed out
    } else if (data.scaleX < 50) {
        unitSpacing = 2.0f;  // 2 unit spacing for medium zoom
    } else if (data.scaleX < 100) {
        unitSpacing = 1.0f;  // 1 unit spacing for normal zoom
    } else {
        unitSpacing = 0.5f;  // 0.5 unit spacing when zoomed in
    }
    
    data.tickSpacingX = data.tickSpacingY = unitSpacing;
    
    // Calculate tick counts based on bounds
    data.tickCountX = static_cast<int>(std::ceil(data.bounds.width() / unitSpacing));
    data.tickCountY = static_cast<int>(std::ceil(data.bounds.height() / unitSpacing));
    
    // 🔧 ENHANCED: Calculate tick values and positions dengan detail lebih
    data.xTickValues.clear();
    data.xTickPositions.clear();
    data.yTickValues.clear();
    data.yTickPositions.clear();
    
    // X-axis ticks (including 0) - Enhanced positioning
    float startX = std::floor(data.bounds.left() / unitSpacing) * unitSpacing;
    for (float x = startX; x <= data.bounds.right() + unitSpacing; x += unitSpacing) {
        float screenX = data.offsetX + x * data.scaleX;
        if (screenX >= 0 && screenX <= width()) {
            data.xTickValues.append(x);
            // Position tick labels below X-axis
            data.xTickPositions.append(QPointF(screenX, data.offsetY + 20));
        }
    }
    
    // 🔧 ENHANCED: Y-axis ticks dengan positioning yang lebih baik
    float startY = std::floor(data.bounds.bottom() / unitSpacing) * unitSpacing;
    for (float y = startY; y <= data.bounds.top() + unitSpacing; y += unitSpacing) {
        float screenY = data.offsetY - y * data.scaleY;
        if (screenY >= 0 && screenY <= height()) {
            data.yTickValues.append(y);
            // Position tick labels to the left of Y-axis dengan spacing optimal untuk readability
            data.yTickPositions.append(QPointF(data.offsetX - 50, screenY + 4)); // +4 untuk center alignment yang lebih baik
        }
    }
    
    return data;
}

QSGGeometryNode* GraphRenderer::createGridNode(const GraphData &data) const
{
    if (data.points.isEmpty()) return nullptr;
    
    // 🔧 ENHANCED: Grid lines dengan coverage yang lebih luas
    // Count valid grid lines within bounds
    int validXLines = 0, validYLines = 0;
    
    // Count valid X-axis grid lines (vertical lines)
    for (float x : data.xTickValues) {
        float screenX = data.offsetX + x * data.scaleX;
        if (screenX >= 0 && screenX <= width()) {
            validXLines++;
        }
    }
    
    // Count valid Y-axis grid lines (horizontal lines)  
    for (float y : data.yTickValues) {
        float screenY = data.offsetY - y * data.scaleY;
        if (screenY >= 0 && screenY <= height()) {
            validYLines++;
        }
    }
    
    int totalLines = validXLines + validYLines;
    if (totalLines == 0) return nullptr;
    
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), 
                                           totalLines * 2);
    geometry->setLineWidth(1);
    geometry->setDrawingMode(QSGGeometry::DrawLines);
    
    QSGGeometry::Point2D *vertices = geometry->vertexDataAsPoint2D();
    int vertexIndex = 0;
    
    // 🔧 ENHANCED: Vertical grid lines untuk sumbu X (X-axis grid) - Full height coverage
    for (float x : data.xTickValues) {
        float screenX = data.offsetX + x * data.scaleX;
        if (screenX >= 0 && screenX <= width()) {
            // Draw from top to bottom of widget untuk full coverage
            float topY = 0.0f;
            float bottomY = height();
            
            vertices[vertexIndex++].set(screenX, topY);
            vertices[vertexIndex++].set(screenX, bottomY);
        }
    }
    
    // 🔧 ENHANCED: Horizontal grid lines untuk sumbu Y (Y-axis grid) - Full width coverage  
    for (float y : data.yTickValues) {
        float screenY = data.offsetY - y * data.scaleY;
        if (screenY >= 0 && screenY <= height()) {
            // Draw from left to right of widget untuk full coverage
            float leftX = 0.0f;
            float rightX = width();
            
            vertices[vertexIndex++].set(leftX, screenY);
            vertices[vertexIndex++].set(rightX, screenY);
        }
    }
    
    // Final geometry allocation with exact vertex count
    if (vertexIndex > 0) {
        geometry->allocate(vertexIndex);
    } else {
        delete geometry;
        return nullptr;
    }
    
    QSGFlatColorMaterial *material = new QSGFlatColorMaterial;
    material->setColor(m_gridColor);
    
    QSGGeometryNode *node = new QSGGeometryNode;
    node->setGeometry(geometry);
    node->setFlag(QSGNode::OwnsGeometry);
    node->setMaterial(material);
    node->setFlag(QSGNode::OwnsMaterial);
    
    return node;
}

QSGGeometryNode* GraphRenderer::createAxisNode(const GraphData &data) const
{
    if (data.points.isEmpty()) return nullptr;
    
    // 🔧 ENHANCED: Calculate total lines needed untuk axis + tick marks
    int totalAxisLines = 2; // Main X and Y axis
    int totalTickMarks = data.xTickValues.size() + data.yTickValues.size(); // Tick marks on both axes
    int totalLines = totalAxisLines + totalTickMarks;
    
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), totalLines * 2);
    geometry->setLineWidth(2); // Slightly thicker for better visibility
    geometry->setDrawingMode(QSGGeometry::DrawLines);
    
    QSGGeometry::Point2D *vertices = geometry->vertexDataAsPoint2D();
    int vertexIndex = 0;
    
    // 🔧 MAIN AXES: X-axis at Y=0 (horizontal line through origin)
    float originY = data.offsetY - 0 * data.scaleY;  // Y=0 in world coordinates
    float axisLeftX = 0.0f; // Full width coverage
    float axisRightX = width();
    
    vertices[vertexIndex++].set(axisLeftX, originY);
    vertices[vertexIndex++].set(axisRightX, originY);
    
    // 🔧 MAIN AXES: Y-axis at X=0 (vertical line through origin)
    float originX = data.offsetX + 0 * data.scaleX;  // X=0 in world coordinates
    float axisTopY = 0.0f; // Full height coverage
    float axisBottomY = height();
    
    vertices[vertexIndex++].set(originX, axisTopY);
    vertices[vertexIndex++].set(originX, axisBottomY);
    
    // 🔧 TICK MARKS: X-axis tick marks (vertical lines on X-axis)
    const float TICK_SIZE = 8.0f;
    for (float x : data.xTickValues) {
        float screenX = data.offsetX + x * data.scaleX;
        if (screenX >= 0 && screenX <= width()) {
            vertices[vertexIndex++].set(screenX, originY - TICK_SIZE/2);
            vertices[vertexIndex++].set(screenX, originY + TICK_SIZE/2);
        }
    }
    
    // 🔧 TICK MARKS: Y-axis tick marks (horizontal lines on Y-axis) 
    for (float y : data.yTickValues) {
        float screenY = data.offsetY - y * data.scaleY;
        if (screenY >= 0 && screenY <= height()) {
            vertices[vertexIndex++].set(originX - TICK_SIZE/2, screenY);
            vertices[vertexIndex++].set(originX + TICK_SIZE/2, screenY);
        }
    }
    
    // Adjust geometry to actual vertex count
    geometry->allocate(vertexIndex);
    
    QSGFlatColorMaterial *material = new QSGFlatColorMaterial;
    material->setColor(m_axisColor);
    
    QSGGeometryNode *node = new QSGGeometryNode;
    node->setGeometry(geometry);
    node->setFlag(QSGNode::OwnsGeometry);
    node->setMaterial(material);
    node->setFlag(QSGNode::OwnsMaterial);
    
    return node;
}

QSGGeometryNode* GraphRenderer::createGraphLineNode(const GraphData &data) const
{
    if (data.points.size() < 2) return nullptr;
    
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), 
                                           data.points.size());
    geometry->setLineWidth(std::max(1.0f, 3.0f * static_cast<float>(m_zoomLevel)));
    geometry->setDrawingMode(QSGGeometry::DrawLineStrip);
    
    QSGGeometry::Point2D *vertices = geometry->vertexDataAsPoint2D();
    
    for (int i = 0; i < data.points.size(); ++i) {
        const QPointF &point = data.points[i];
        // New coordinate system: (0,0) at bottom-left, 1 unit = 20 pixels
        float screenX = data.offsetX + point.x() * data.scaleX;
        float screenY = data.offsetY - point.y() * data.scaleY;  // Flip Y: higher Y values go up
        vertices[i].set(screenX, screenY);
    }
    
    QSGFlatColorMaterial *material = new QSGFlatColorMaterial;
    material->setColor(m_lineColor);
    
    QSGGeometryNode *node = new QSGGeometryNode;
    node->setGeometry(geometry);
    node->setFlag(QSGNode::OwnsGeometry);
    node->setMaterial(material);
    node->setFlag(QSGNode::OwnsMaterial);
    
    return node;
}

QSGGeometryNode* GraphRenderer::createNodesNode(const GraphData &data) const
{
    if (data.points.isEmpty()) return nullptr;
    
    // Create circles for each node (approximated with triangles)
    int trianglesPerCircle = 12;
    int verticesPerCircle = trianglesPerCircle * 3;
    int totalVertices = data.points.size() * verticesPerCircle;
    
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), 
                                           totalVertices);
    geometry->setDrawingMode(QSGGeometry::DrawTriangles);
    
    QSGGeometry::Point2D *vertices = geometry->vertexDataAsPoint2D();
    int vertexIndex = 0;
    
    float nodeRadius = std::max(3.0f, 6.0f * static_cast<float>(m_zoomLevel));
    
    for (const QPointF &point : data.points) {
        // New coordinate system: (0,0) at bottom-left, 1 unit = 20 pixels
        float centerX = data.offsetX + point.x() * data.scaleX;
        float centerY = data.offsetY - point.y() * data.scaleY;  // Flip Y: higher Y values go up
        
        // Create circle using triangles
        for (int i = 0; i < trianglesPerCircle; ++i) {
            float angle1 = 2.0f * M_PI * i / trianglesPerCircle;
            float angle2 = 2.0f * M_PI * (i + 1) / trianglesPerCircle;
            
            // Triangle: center, point1, point2
            vertices[vertexIndex++].set(centerX, centerY);
            vertices[vertexIndex++].set(centerX + nodeRadius * cos(angle1), 
                                       centerY + nodeRadius * sin(angle1));
            vertices[vertexIndex++].set(centerX + nodeRadius * cos(angle2), 
                                       centerY + nodeRadius * sin(angle2));
        }
    }
    
    QSGFlatColorMaterial *material = new QSGFlatColorMaterial;
    material->setColor(m_nodeColor);
    
    QSGGeometryNode *node = new QSGGeometryNode;
    node->setGeometry(geometry);
    node->setFlag(QSGNode::OwnsGeometry);
    node->setMaterial(material);
    node->setFlag(QSGNode::OwnsMaterial);
    
    return node;
}

QSGSimpleTextureNode* GraphRenderer::createTextNode(const QString &text, const QPointF &position, const QColor &color) const
{
    if (text.isEmpty() || m_zoomLevel < 0.3) return nullptr;
    
    // Adjust font size based on zoom level
    QFont zoomFont = m_tickFont;
    int adjustedSize = std::max(8, std::min(16, static_cast<int>(m_tickLabelSize * m_zoomLevel)));
    zoomFont.setPixelSize(adjustedSize);
    
    QFontMetrics fm(zoomFont);
    QRect textRect = fm.boundingRect(text);
    
    // Create a pixmap to render text
    QPixmap textPixmap(textRect.width() + 4, textRect.height() + 4);
    textPixmap.fill(Qt::transparent);
    
    QPainter painter(&textPixmap);
    painter.setFont(zoomFont);
    painter.setPen(color);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.drawText(2, textRect.height(), text);
    
    // Create texture from pixmap
    QSGTexture *texture = window()->createTextureFromImage(textPixmap.toImage());
    
    QSGSimpleTextureNode *textNode = new QSGSimpleTextureNode;
    textNode->setTexture(texture);
    textNode->setFlag(QSGNode::OwnedByParent);
    
    // Position the text node
    QRectF rect(position.x() - textRect.width() / 2, 
                position.y() - textRect.height() / 2,
                textRect.width() + 4, 
                textRect.height() + 4);
    textNode->setRect(rect);
    
    return textNode;
}

QSGNode* GraphRenderer::createTickLabelsNode(const GraphData &data) const
{
    if (data.points.isEmpty()) return nullptr;
    
    QSGNode *labelsNode = new QSGNode;
    
    // 🔧 ENHANCED: X-axis tick labels dengan formatting yang lebih baik
    for (int i = 0; i < data.xTickValues.size(); ++i) {
        float value = data.xTickValues[i];
        QString text;
        
        // Smart formatting berdasarkan nilai
        if (qAbs(value) < 0.001f) {
            text = "0"; // Display zero tanpa decimal
        } else if (qAbs(value) >= 1000.0f) {
            text = QString::number(value, 'f', 0); // No decimal untuk nilai besar
        } else if (qAbs(value) >= 10.0f) {
            text = QString::number(value, 'f', 1); // 1 decimal untuk nilai sedang
        } else {
            text = QString::number(value, 'f', 2); // 2 decimal untuk nilai kecil
        }
        
        QSGSimpleTextureNode *textNode = createTextNode(text, data.xTickPositions[i], m_tickLabelColor);
        if (textNode) {
            labelsNode->appendChildNode(textNode);
        }
    }
    
    // 🔧 ENHANCED: Y-axis tick labels dengan formatting yang lebih baik
    // 🔧 ENHANCED: Y-axis tick labels dengan formatting optimal untuk readability
    for (int i = 0; i < data.yTickValues.size(); ++i) {
        float value = data.yTickValues[i];
        QString text;
        
        // Smart formatting untuk Y-axis dengan enhanced precision control
        if (qAbs(value) < 0.001f) {
            text = "0"; // Display zero tanpa decimal
        } else if (qAbs(value) >= 1000.0f) {
            text = QString::number(value, 'f', 0); // No decimal untuk nilai besar (≥1000)
        } else if (qAbs(value) >= 100.0f) {
            text = QString::number(value, 'f', 0); // No decimal untuk nilai ≥100
        } else if (qAbs(value) >= 10.0f) {
            text = QString::number(value, 'f', 1); // 1 decimal untuk nilai 10-99.9
        } else if (qAbs(value) >= 1.0f) {
            text = QString::number(value, 'f', 1); // 1 decimal untuk nilai 1-9.9  
        } else {
            text = QString::number(value, 'f', 2); // 2 decimal untuk nilai <1
        }
        
        QSGSimpleTextureNode *textNode = createTextNode(text, data.yTickPositions[i], m_tickLabelColor);
        if (textNode) {
            labelsNode->appendChildNode(textNode);
        }
    }
    
    return labelsNode;
}

QSGNode* GraphRenderer::updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *)
{
    QSGNode *rootNode = oldNode;
    if (!rootNode) {
        rootNode = new QSGNode;
    } else {
        // Clear old children
        rootNode->removeAllChildNodes();
    }
    
    if (m_nodes.isEmpty()) {
        return rootNode;
    }
    
    GraphData data = calculateGraphData();
    
    // Add grid node
    if (QSGGeometryNode *gridNode = createGridNode(data)) {
        rootNode->appendChildNode(gridNode);
    }
    
    // Add axis node
    if (QSGGeometryNode *axisNode = createAxisNode(data)) {
        rootNode->appendChildNode(axisNode);
    }
    
    // Add tick labels node
    if (QSGNode *tickLabelsNode = createTickLabelsNode(data)) {
        rootNode->appendChildNode(tickLabelsNode);
    }
    
    // Add graph line node
    if (QSGGeometryNode *lineNode = createGraphLineNode(data)) {
        rootNode->appendChildNode(lineNode);
    }
    
    // Add nodes
    if (QSGGeometryNode *nodesNode = createNodesNode(data)) {
        rootNode->appendChildNode(nodesNode);
    }
    
    // Find and render intersection points
    QList<IntersectionPoint> intersections = findAllIntersections(data);
    if (QSGGeometryNode *intersectionNode = createIntersectionPointsNode(intersections, data)) {
        rootNode->appendChildNode(intersectionNode);
    }
    
    return rootNode;
}

void GraphRenderer::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        QPointF clickPos = event->position();
        GraphData data = calculateGraphData();
        
        // Check for node clicks first (nodes have higher priority)
        int clickedNodeIndex = findClickedNode(clickPos, data);
        if (clickedNodeIndex != -1) {
            QPointF nodeCoord = data.points[clickedNodeIndex];
            qDebug() << "Node clicked at coordinates:" << nodeCoord.x() << "," << nodeCoord.y();
            
            // Emit signal for QML to handle popup
            emit nodeClicked(nodeCoord.x(), nodeCoord.y());
            return;
        }
        
        // Check for edge clicks
        int clickedEdgeIndex = findClickedEdge(clickPos, data);
        if (clickedEdgeIndex != -1) {
            const Edge &edge = data.edges[clickedEdgeIndex];
            qDebug() << "Edge clicked - Start:" << edge.startPoint.x() << "," << edge.startPoint.y() 
                     << "End:" << edge.endPoint.x() << "," << edge.endPoint.y();
            
            // Emit signal for QML to handle popup
            emit edgeClicked(edge.startPoint.x(), edge.startPoint.y(), 
                           edge.endPoint.x(), edge.endPoint.y());
            return;
        }
        
        qDebug() << "No node or edge clicked at position:" << clickPos.x() << "," << clickPos.y();
    }
    
    QQuickItem::mousePressEvent(event);
}

bool GraphRenderer::isPointInNode(const QPointF &clickPos, const QPointF &nodePos, const GraphData &data) const
{
    QPointF screenNodePos = worldToScreen(nodePos, data);
    float nodeRadius = std::max(3.0f, 6.0f * static_cast<float>(m_zoomLevel));
    
    float dx = clickPos.x() - screenNodePos.x();
    float dy = clickPos.y() - screenNodePos.y();
    float distance = std::sqrt(dx * dx + dy * dy);
    
    return distance <= nodeRadius;
}

bool GraphRenderer::isPointNearEdge(const QPointF &clickPos, const Edge &edge, const GraphData &data) const
{
    QPointF screenStart = worldToScreen(edge.startPoint, data);
    QPointF screenEnd = worldToScreen(edge.endPoint, data);
    
    double distance = distancePointToLine(clickPos, screenStart, screenEnd);
    
    // Allow clicking within 8 pixels of the line
    const double tolerance = 8.0;
    return distance <= tolerance;
}

double GraphRenderer::distancePointToLine(const QPointF &point, const QPointF &lineStart, const QPointF &lineEnd) const
{
    // Calculate distance from point to line segment
    double A = point.x() - lineStart.x();
    double B = point.y() - lineStart.y();
    double C = lineEnd.x() - lineStart.x();
    double D = lineEnd.y() - lineStart.y();
    
    double dot = A * C + B * D;
    double lenSq = C * C + D * D;
    
    if (lenSq == 0.0) {
        // Line start and end are the same point
        return std::sqrt(A * A + B * B);
    }
    
    double param = dot / lenSq;
    
    double xx, yy;
    
    if (param < 0) {
        xx = lineStart.x();
        yy = lineStart.y();
    } else if (param > 1) {
        xx = lineEnd.x();
        yy = lineEnd.y();
    } else {
        xx = lineStart.x() + param * C;
        yy = lineStart.y() + param * D;
    }
    
    double dx = point.x() - xx;
    double dy = point.y() - yy;
    return std::sqrt(dx * dx + dy * dy);
}

QPointF GraphRenderer::worldToScreen(const QPointF &worldPoint, const GraphData &data) const
{
    float screenX = data.offsetX + worldPoint.x() * data.scaleX;
    float screenY = data.offsetY - worldPoint.y() * data.scaleY;
    return QPointF(screenX, screenY);
}

int GraphRenderer::findClickedNode(const QPointF &clickPos, const GraphData &data) const
{
    for (int i = 0; i < data.points.size(); ++i) {
        if (isPointInNode(clickPos, data.points[i], data)) {
            return i;
        }
    }
    return -1;
}

int GraphRenderer::findClickedEdge(const QPointF &clickPos, const GraphData &data) const
{
    for (int i = 0; i < data.edges.size(); ++i) {
        if (isPointNearEdge(clickPos, data.edges[i], data)) {
            return i;
        }
    }
    return -1;
}

// Line intersection implementation
bool GraphRenderer::findLineIntersection(const QPointF &p1, const QPointF &p2, const QPointF &p3, const QPointF &p4, QPointF &intersection) const
{
    // Line intersection algorithm using parametric equations
    // Line 1: P = p1 + t * (p2 - p1)
    // Line 2: P = p3 + s * (p4 - p3)
    
    double x1 = p1.x(), y1 = p1.y();
    double x2 = p2.x(), y2 = p2.y();
    double x3 = p3.x(), y3 = p3.y();
    double x4 = p4.x(), y4 = p4.y();
    
    double denom = (x1 - x2) * (y3 - y4) - (y1 - y2) * (x3 - x4);
    
    // Lines are parallel if denominator is zero
    if (std::abs(denom) < 1e-10) {
        return false;
    }
    
    double t = ((x1 - x3) * (y3 - y4) - (y1 - y3) * (x3 - x4)) / denom;
    double s = -((x1 - x2) * (y1 - y3) - (y1 - y2) * (x1 - x3)) / denom;
    
    // Check if intersection point lies within both line segments
    if (t >= 0.0 && t <= 1.0 && s >= 0.0 && s <= 1.0) {
        intersection.setX(x1 + t * (x2 - x1));
        intersection.setY(y1 + t * (y2 - y1));
        return true;
    }
    
    return false;
}

QList<GraphRenderer::IntersectionPoint> GraphRenderer::findAllIntersections(const GraphData &data) const
{
    QList<IntersectionPoint> intersections;
    
    // Check all pairs of edges for intersections
    for (int i = 0; i < data.edges.size(); ++i) {
        for (int j = i + 1; j < data.edges.size(); ++j) {
            const Edge &edge1 = data.edges[i];
            const Edge &edge2 = data.edges[j];
            
            // Skip if edges share a common endpoint (node)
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
                
                IntersectionPoint intersection;
                intersection.point = intersectionPoint;
                intersection.edge1Index = i;
                intersection.edge2Index = j;
                intersection.edge1 = edge1;
                intersection.edge2 = edge2;
                
                intersections.append(intersection);
                
                // Log intersection to console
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

QSGGeometryNode* GraphRenderer::createIntersectionPointsNode(const QList<IntersectionPoint> &intersections, const GraphData &data) const
{
    if (intersections.isEmpty()) {
        return nullptr;
    }
    
    // Create circles for each intersection point (approximated with triangles)
    int trianglesPerCircle = 8; // Smaller circles, fewer triangles needed
    int verticesPerCircle = trianglesPerCircle * 3;
    int totalVertices = intersections.size() * verticesPerCircle;
    
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), totalVertices);
    geometry->setDrawingMode(QSGGeometry::DrawTriangles);
    
    QSGGeometry::Point2D *vertices = geometry->vertexDataAsPoint2D();
    int vertexIndex = 0;
    
    // Intersection point radius - smaller than nodes
    float intersectionRadius = 5.0f * static_cast<float>(m_zoomLevel);
    intersectionRadius = std::max(2.0f, intersectionRadius); // Minimum 2 pixels
    
    for (const IntersectionPoint &intersection : intersections) {
        // Convert world coordinates to screen coordinates
        QPointF screenPos = worldToScreen(intersection.point, data);
        float centerX = screenPos.x();
        float centerY = screenPos.y();
        
        // Create circle using triangles
        for (int i = 0; i < trianglesPerCircle; ++i) {
            float angle1 = 2.0f * M_PI * i / trianglesPerCircle;
            float angle2 = 2.0f * M_PI * (i + 1) / trianglesPerCircle;
            
            // Triangle: center, point1, point2
            vertices[vertexIndex++].set(centerX, centerY);
            vertices[vertexIndex++].set(centerX + intersectionRadius * std::cos(angle1),
                                       centerY + intersectionRadius * std::sin(angle1));
            vertices[vertexIndex++].set(centerX + intersectionRadius * std::cos(angle2),
                                       centerY + intersectionRadius * std::sin(angle2));
        }
    }
    
    QSGFlatColorMaterial *material = new QSGFlatColorMaterial;
    material->setColor(QColor("#e74c3c")); // Red color for intersection points
    
    QSGGeometryNode *node = new QSGGeometryNode;
    node->setGeometry(geometry);
    node->setFlag(QSGNode::OwnsGeometry);
    node->setMaterial(material);
    node->setFlag(QSGNode::OwnsMaterial);
    
    return node;
}
