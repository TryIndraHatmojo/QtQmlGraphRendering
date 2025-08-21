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
    
    // Calculate bounds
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
    
    // Add padding
    float padX = (maxX - minX) * 0.1f;
    float padY = (maxY - minY) * 0.1f;
    if (padX == 0) padX = 1.0f;
    if (padY == 0) padY = 1.0f;
    
    data.bounds = QRectF(minX - padX, minY - padY, 
                        (maxX - minX) + 2 * padX, 
                        (maxY - minY) + 2 * padY);
    
    // Calculate scale and offset for rendering
    float margin = 50.0f;
    float availableWidth = width() - 2 * margin;
    float availableHeight = height() - 2 * margin;
    
    data.scaleX = availableWidth / data.bounds.width();
    data.scaleY = availableHeight / data.bounds.height();
    
    // Use uniform scale to maintain aspect ratio and apply zoom
    float scale = std::min(data.scaleX, data.scaleY) * m_zoomLevel;
    data.scaleX = data.scaleY = scale;
    
    // Center the graph
    data.offsetX = margin + (availableWidth - data.bounds.width() * scale) / 2.0f;
    data.offsetY = margin + (availableHeight - data.bounds.height() * scale) / 2.0f;
    
    // Calculate tick spacing (adjust for zoom)
    data.tickCountX = std::max(5, std::min(15, static_cast<int>(10 / m_zoomLevel)));
    data.tickCountY = std::max(4, std::min(12, static_cast<int>(8 / m_zoomLevel)));
    data.tickSpacingX = data.bounds.width() / data.tickCountX;
    data.tickSpacingY = data.bounds.height() / data.tickCountY;
    
    // Calculate tick values and positions
    for (int i = 0; i <= data.tickCountX; ++i) {
        float value = data.bounds.left() + i * data.tickSpacingX;
        float screenX = data.offsetX + (value - data.bounds.left()) * data.scaleX;
        data.xTickValues.append(value);
        data.xTickPositions.append(QPointF(screenX, data.offsetY + data.bounds.height() * data.scaleY + 15));
    }
    
    for (int i = 0; i <= data.tickCountY; ++i) {
        float value = data.bounds.bottom() + i * data.tickSpacingY;
        float screenY = data.offsetY + data.bounds.height() * data.scaleY - 
                       (value - data.bounds.bottom()) * data.scaleY;
        data.yTickValues.append(value);
        data.yTickPositions.append(QPointF(data.offsetX - 30, screenY));
    }
    
    return data;
}

QSGGeometryNode* GraphRenderer::createGridNode(const GraphData &data) const
{
    if (data.points.isEmpty()) return nullptr;
    
    // Calculate number of grid lines
    int verticalLines = data.tickCountX + 1;
    int horizontalLines = data.tickCountY + 1;
    int totalLines = verticalLines + horizontalLines;
    
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), 
                                           totalLines * 2);
    geometry->setLineWidth(1);
    geometry->setDrawingMode(QSGGeometry::DrawLines);
    
    QSGGeometry::Point2D *vertices = geometry->vertexDataAsPoint2D();
    int vertexIndex = 0;
    
    // Vertical grid lines
    for (int i = 0; i <= data.tickCountX; ++i) {
        float x = data.bounds.left() + i * data.tickSpacingX;
        float screenX = data.offsetX + (x - data.bounds.left()) * data.scaleX;
        
        vertices[vertexIndex++].set(screenX, data.offsetY);
        vertices[vertexIndex++].set(screenX, data.offsetY + data.bounds.height() * data.scaleY);
    }
    
    // Horizontal grid lines
    for (int i = 0; i <= data.tickCountY; ++i) {
        float y = data.bounds.bottom() - i * data.tickSpacingY;
        float screenY = data.offsetY + data.bounds.height() * data.scaleY - 
                       (y - data.bounds.bottom()) * data.scaleY;
        
        vertices[vertexIndex++].set(data.offsetX, screenY);
        vertices[vertexIndex++].set(data.offsetX + data.bounds.width() * data.scaleX, screenY);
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
    
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), 4);
    geometry->setLineWidth(2);
    geometry->setDrawingMode(QSGGeometry::DrawLines);
    
    QSGGeometry::Point2D *vertices = geometry->vertexDataAsPoint2D();
    
    // X-axis
    vertices[0].set(data.offsetX, data.offsetY + data.bounds.height() * data.scaleY);
    vertices[1].set(data.offsetX + data.bounds.width() * data.scaleX, 
                   data.offsetY + data.bounds.height() * data.scaleY);
    
    // Y-axis
    vertices[2].set(data.offsetX, data.offsetY);
    vertices[3].set(data.offsetX, data.offsetY + data.bounds.height() * data.scaleY);
    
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
        float screenX = data.offsetX + (point.x() - data.bounds.left()) * data.scaleX;
        float screenY = data.offsetY + data.bounds.height() * data.scaleY - 
                       (point.y() - data.bounds.bottom()) * data.scaleY;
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
        float centerX = data.offsetX + (point.x() - data.bounds.left()) * data.scaleX;
        float centerY = data.offsetY + data.bounds.height() * data.scaleY - 
                       (point.y() - data.bounds.bottom()) * data.scaleY;
        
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
