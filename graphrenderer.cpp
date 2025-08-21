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
    
    // Position with (0,0) at bottom-left of the coordinate system
    // Bottom margin + space for the coordinate system height
    data.offsetY = height() - (height() - graphHeight) / 2.0f + data.bounds.bottom() * data.scaleY;
    
    // Calculate grid spacing based on scale
    float unitSpacing = 1.0f;
    
    // Adjust grid density based on effective scale
    if (data.scaleX < 15) {
        unitSpacing = 5.0f; // 5 unit spacing when zoomed out
    } else if (data.scaleX > 100) {
        unitSpacing = 0.5f; // 0.5 unit spacing when zoomed in
    }
    
    data.tickSpacingX = data.tickSpacingY = unitSpacing;
    
    // Calculate tick counts based on bounds
    data.tickCountX = static_cast<int>(std::ceil(data.bounds.width() / unitSpacing));
    data.tickCountY = static_cast<int>(std::ceil(data.bounds.height() / unitSpacing));
    
    // Calculate tick values and positions
    data.xTickValues.clear();
    data.xTickPositions.clear();
    data.yTickValues.clear();
    data.yTickPositions.clear();
    
    // X-axis ticks (including 0)
    float startX = std::floor(data.bounds.left() / unitSpacing) * unitSpacing;
    for (float x = startX; x <= data.bounds.right() + unitSpacing; x += unitSpacing) {
        float screenX = data.offsetX + x * data.scaleX;
        if (screenX >= 0 && screenX <= width()) {
            data.xTickValues.append(x);
            data.xTickPositions.append(QPointF(screenX, data.offsetY + 15));
        }
    }
    
    // Y-axis ticks (including 0)
    float startY = std::floor(data.bounds.bottom() / unitSpacing) * unitSpacing;
    for (float y = startY; y <= data.bounds.top() + unitSpacing; y += unitSpacing) {
        float screenY = data.offsetY - y * data.scaleY;
        if (screenY >= 0 && screenY <= height()) {
            data.yTickValues.append(y);
            data.yTickPositions.append(QPointF(data.offsetX - 35, screenY));
        }
    }
    
    return data;
}

QSGGeometryNode* GraphRenderer::createGridNode(const GraphData &data) const
{
    if (data.points.isEmpty()) return nullptr;
    
    // Calculate total number of grid lines (both from ticks)
    int totalLines = data.xTickValues.size() + data.yTickValues.size();
    if (totalLines == 0) return nullptr;
    
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), 
                                           totalLines * 2);
    geometry->setLineWidth(1);
    geometry->setDrawingMode(QSGGeometry::DrawLines);
    
    QSGGeometry::Point2D *vertices = geometry->vertexDataAsPoint2D();
    int vertexIndex = 0;
    
    // Vertical grid lines (at X tick positions)
    for (float x : data.xTickValues) {
        float screenX = data.offsetX + x * data.scaleX;
        if (screenX >= 0 && screenX <= width()) {
            // Draw from bottom to top of visible area
            float topY = std::max(0.0f, static_cast<float>(data.offsetY - data.bounds.top() * data.scaleY));
            float bottomY = std::min(static_cast<float>(height()), static_cast<float>(data.offsetY - data.bounds.bottom() * data.scaleY));
            
            vertices[vertexIndex++].set(screenX, topY);
            vertices[vertexIndex++].set(screenX, bottomY);
        }
    }
    
    // Horizontal grid lines (at Y tick positions)
    for (float y : data.yTickValues) {
        float screenY = data.offsetY - y * data.scaleY;
        if (screenY >= 0 && screenY <= height()) {
            // Draw from left to right of visible area
            float leftX = std::max(0.0f, static_cast<float>(data.offsetX + data.bounds.left() * data.scaleX));
            float rightX = std::min(static_cast<float>(width()), static_cast<float>(data.offsetX + data.bounds.right() * data.scaleX));
            
            vertices[vertexIndex++].set(leftX, screenY);
            vertices[vertexIndex++].set(rightX, screenY);
        }
    }
    
    // Adjust geometry vertex count to actual used vertices
    geometry->allocate(vertexIndex);
    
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
    
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), 4);
    geometry->setLineWidth(3);
    geometry->setDrawingMode(QSGGeometry::DrawLines);
    
    QSGGeometry::Point2D *vertices = geometry->vertexDataAsPoint2D();
    
    // X-axis at Y=0 (horizontal line through origin)
    float originY = data.offsetY - 0 * data.scaleY;  // Y=0 in world coordinates
    float axisLeftX = std::max(0.0f, static_cast<float>(data.offsetX + data.bounds.left() * data.scaleX));
    float axisRightX = std::min(static_cast<float>(width()), static_cast<float>(data.offsetX + data.bounds.right() * data.scaleX));
    
    vertices[0].set(axisLeftX, originY);
    vertices[1].set(axisRightX, originY);
    
    // Y-axis at X=0 (vertical line through origin)
    float originX = data.offsetX + 0 * data.scaleX;  // X=0 in world coordinates
    float axisTopY = std::max(0.0f, static_cast<float>(data.offsetY - data.bounds.top() * data.scaleY));
    float axisBottomY = std::min(static_cast<float>(height()), static_cast<float>(data.offsetY - data.bounds.bottom() * data.scaleY));
    
    vertices[2].set(originX, axisTopY);
    vertices[3].set(originX, axisBottomY);
    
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
    
    // X-axis tick labels
    for (int i = 0; i < data.xTickValues.size(); ++i) {
        QString text = QString::number(data.xTickValues[i], 'f', 1);
        QSGSimpleTextureNode *textNode = createTextNode(text, data.xTickPositions[i], m_tickLabelColor);
        if (textNode) {
            labelsNode->appendChildNode(textNode);
        }
    }
    
    // Y-axis tick labels
    for (int i = 0; i < data.yTickValues.size(); ++i) {
        QString text = QString::number(data.yTickValues[i], 'f', 1);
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
    
    return rootNode;
}
