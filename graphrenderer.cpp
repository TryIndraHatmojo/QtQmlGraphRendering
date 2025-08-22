#include "graphrenderer.h"
#include <QtQuick/QSGGeometry>
#include <QtQuick/QQuickWindow>
#include <QtGui/QColor>
#include <QtGui/QPainter>
#include <QtGui/QPixmap>
#include <QtCore/QDebug>
#include <QtGui/QWheelEvent>
#include <QtGui/QMouseEvent>
#include <cmath>

GraphRenderer::GraphRenderer(QQuickItem *parent)
    : QQuickItem(parent)
    , m_gridColor("#f0f0f0")
    , m_axisColor("#333333")
    , m_lineColor("#2196f3")
    , m_nodeColor("#ff5722")
    , m_tickLabelColor("#666666")
    , m_tickLabelSize(10)
    , m_yAxisBase(0.0f)  //  DEFAULT: Y-axis base default to 0
    , m_zoomFactor(1.0f)  // 🔧 ZOOM: Default zoom factor
    , m_panOffset(0, 0)   // 🔧 ZOOM: Default pan offset
    , m_isPanning(false)  // 🔧 ZOOM: Panning state
    , m_geometryChanged(false)
{
    setFlag(ItemHasContents, true);
    setAcceptedMouseButtons(Qt::LeftButton | Qt::RightButton);
    setFlag(ItemAcceptsInputMethod, true);
    
    m_tickFont.setPixelSize(m_tickLabelSize);
    m_tickFont.setFamily("Arial");
    
    //  FORCE INITIAL RENDERING: Connect geometry change signals
    connect(this, &QQuickItem::widthChanged, this, [this]() {
        m_geometryChanged = true;
        update();
    });
    
    connect(this, &QQuickItem::heightChanged, this, [this]() {
        m_geometryChanged = true;
        update();
    });
    
    //  INITIAL RENDERING: Force update saat component completed
    QMetaObject::invokeMethod(this, [this]() {
        m_geometryChanged = true;
        update();
    }, Qt::QueuedConnection);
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

void GraphRenderer::setYAxisBase(float base)
{
    if (qAbs(m_yAxisBase - base) > 0.001f) {  // Float comparison with tolerance
        m_yAxisBase = base;
        emit yAxisBaseChanged();
        update();
    }
}

// 🔧 ZOOM: Zoom factor setter
void GraphRenderer::setZoomFactor(float factor)
{
    // Clamp zoom factor between 0.1x and 10x
    factor = qBound(0.1f, factor, 10.0f);
    
    if (qAbs(m_zoomFactor - factor) > 0.001f) {
        m_zoomFactor = factor;
        emit zoomFactorChanged();
        update();
    }
}

// 🔧 ZOOM: Pan offset setter
void GraphRenderer::setPanOffset(const QPointF &offset)
{
    if (m_panOffset != offset) {
        m_panOffset = offset;
        emit panOffsetChanged();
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
    
    // 🔧 ZOOM: Store original bounds for zoom/pan calculations
    // Note: Using const_cast untuk modify m_originalBounds dari const method
    if (m_originalBounds.isEmpty()) {
        const_cast<GraphRenderer*>(this)->m_originalBounds = data.bounds;
    }
    
    // 🔧 ZOOM: Apply zoom and pan transformations
    QRectF viewBounds = data.bounds;
    
    if (m_zoomFactor != 1.0f || !m_panOffset.isNull()) {
        // Calculate zoomed bounds
        float zoomedWidth = m_originalBounds.width() / m_zoomFactor;
        float zoomedHeight = m_originalBounds.height() / m_zoomFactor;
        
        // Apply pan offset (in data coordinates)
        float centerX = m_originalBounds.center().x() + m_panOffset.x();
        float centerY = m_originalBounds.center().y() + m_panOffset.y();
        
        viewBounds = QRectF(centerX - zoomedWidth/2, centerY - zoomedHeight/2,
                           zoomedWidth, zoomedHeight);
    }
    
    // Use view bounds for rendering calculations
    data.bounds = viewBounds;
    data.zoomFactor = m_zoomFactor;
    data.panOffset = m_panOffset;
    data.viewBounds = viewBounds;
    
    // Calculate scale and offset for rendering
    float margin = 50.0f;
    float availableWidth = width() - 2 * margin;
    float availableHeight = height() - 2 * margin;
    
    data.scaleX = availableWidth / data.bounds.width();
    data.scaleY = availableHeight / data.bounds.height();
    
    //  FIXED: Use uniform scale untuk maintain aspect ratio, tapi center properly
    float scale = std::min(data.scaleX, data.scaleY);
    data.scaleX = data.scaleY = scale;
    
    //  FIXED: Calculate actual used space setelah uniform scaling
    float usedWidth = data.bounds.width() * scale;
    float usedHeight = data.bounds.height() * scale;
    
    //  FIXED: Center the graph dalam available space
    float extraWidth = availableWidth - usedWidth;
    float extraHeight = availableHeight - usedHeight;
    
    data.offsetX = margin + extraWidth / 2.0f;
    
    //  FIXED: Calculate offsetY untuk center graph properly
    // Screen coordinate: Y=0 di top, mathematical: Y=0 di bottom
    // Center graph dalam available height
    data.offsetY = margin + extraHeight / 2.0f + usedHeight;
    
    //  IMPROVED TICK CALCULATION: Calculate dari actual data range bukan bounds dengan padding
    data.tickCountX = 10;
    data.tickCountY = 8;
    
    //  FIX CORE ISSUE: Use original data range tanpa padding untuk tick calculation
    float dataRangeX = maxX - minX;
    float dataRangeY = maxY - minY;
    
    // Handle zero range case
    if (dataRangeX == 0) dataRangeX = 1.0f;
    if (dataRangeY == 0) dataRangeY = 1.0f;
    
    data.tickSpacingX = dataRangeX / data.tickCountX;
    data.tickSpacingY = dataRangeY / data.tickCountY;
    
    //  CORRECTED TICK VALUES: Generate ticks dari actual data min, bukan bounds
    for (int i = 0; i <= data.tickCountX; ++i) {
        float value = minX + i * data.tickSpacingX;
        float screenX = data.offsetX + (value - data.bounds.left()) * data.scaleX;
        data.xTickValues.append(value);
        //  FIXED: X tick labels di bawah graph area (bottom edge + spacing)
        float xAxisY = data.offsetY - ((m_yAxisBase - data.bounds.bottom()) * data.scaleY);
        data.xTickPositions.append(QPointF(screenX, xAxisY + 15));
    }
    
    for (int i = 0; i <= data.tickCountY; ++i) {
        float value = minY + i * data.tickSpacingY;
        //  FIXED: Y coordinates conversion dari mathematical ke screen coordinates
        float screenY = data.offsetY - ((value - data.bounds.bottom()) * data.scaleY);
        data.yTickValues.append(value);
        //  COORDINATE SYSTEM: Y tick labels di kiri axis
        data.yTickPositions.append(QPointF(data.offsetX - 40, screenY));
    }
    
    return data;
}

QSGGeometryNode* GraphRenderer::createGridNode(const GraphData &data) const
{
    if (data.points.isEmpty()) return nullptr;
    
    //  ENHANCED: Grid lines untuk setiap tick position (1 grid per tick)
    int verticalLines = data.xTickValues.size();    // Grid di setiap X tick
    int horizontalLines = data.yTickValues.size();  // Grid di setiap Y tick  
    int totalLines = verticalLines + horizontalLines;
    
    if (totalLines == 0) return nullptr;
    
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), 
                                           totalLines * 2);
    geometry->setLineWidth(1);
    geometry->setDrawingMode(QSGGeometry::DrawLines);
    
    QSGGeometry::Point2D *vertices = geometry->vertexDataAsPoint2D();
    int vertexIndex = 0;
    
    //  ENHANCED: Vertical grid lines di setiap X tick position
    for (float value : data.xTickValues) {
        float screenX = data.offsetX + (value - data.bounds.left()) * data.scaleX;
        
        //  FIXED: Grid line dari graph top hingga bottom (full data range)
        float bottomY = data.offsetY - ((data.bounds.bottom() - data.bounds.bottom()) * data.scaleY);  // Graph bottom
        float topY = data.offsetY - ((data.bounds.top() - data.bounds.bottom()) * data.scaleY);        // Graph top
        vertices[vertexIndex++].set(screenX, bottomY);
        vertices[vertexIndex++].set(screenX, topY);
    }
    
    //  ENHANCED: Horizontal grid lines di setiap Y tick position
    for (float value : data.yTickValues) {
        //  FIXED: Y coordinates conversion dari mathematical ke screen coordinates
        float screenY = data.offsetY - ((value - data.bounds.bottom()) * data.scaleY);
        
        // Grid line dari left hingga right graph area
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
    
    //  ENHANCED: Axis lines dengan tick marks
    const float TICK_SIZE = 8.0f;
    int xTickCount = data.xTickValues.size();
    int yTickCount = data.yTickValues.size();
    
    // Calculate vertices: 2 axis lines + tick marks
    int totalVertices = 4 + (xTickCount * 2) + (yTickCount * 2);
    
    QSGGeometry *geometry = new QSGGeometry(QSGGeometry::defaultAttributes_Point2D(), totalVertices);
    geometry->setLineWidth(2);
    geometry->setDrawingMode(QSGGeometry::DrawLines);
    
    QSGGeometry::Point2D *vertices = geometry->vertexDataAsPoint2D();
    int vertexIndex = 0;
    
    //  FIXED: Main X-axis line di yAxisBase position (screen coordinate)
    float xAxisY = data.offsetY - ((m_yAxisBase - data.bounds.bottom()) * data.scaleY);
    vertices[vertexIndex++].set(data.offsetX, xAxisY);
    vertices[vertexIndex++].set(data.offsetX + data.bounds.width() * data.scaleX, xAxisY);
    
    //  FIXED: Main Y-axis line covering full data range
    float bottomY = data.offsetY - ((data.bounds.bottom() - data.bounds.bottom()) * data.scaleY);  // Graph bottom
    float topY = data.offsetY - ((data.bounds.top() - data.bounds.bottom()) * data.scaleY);        // Graph top
    vertices[vertexIndex++].set(data.offsetX, bottomY);
    vertices[vertexIndex++].set(data.offsetX, topY);
    
    //  COORDINATE SYSTEM: X-axis tick marks
    for (float value : data.xTickValues) {
        float screenX = data.offsetX + (value - data.bounds.left()) * data.scaleX;
        
        // Tick mark vertikal pada X-axis (yAxisBase position)
        float tickXAxisY = data.offsetY - ((m_yAxisBase - data.bounds.bottom()) * data.scaleY);
        vertices[vertexIndex++].set(screenX, tickXAxisY - TICK_SIZE/2);
        vertices[vertexIndex++].set(screenX, tickXAxisY + TICK_SIZE/2);
    }
    
    //  FIXED: Y-axis tick marks dengan proper coordinate conversion
    for (float value : data.yTickValues) {
        //  FIXED: Y coordinates conversion dari mathematical ke screen coordinates
        float screenY = data.offsetY - ((value - data.bounds.bottom()) * data.scaleY);
        
        // Tick mark horizontal pada Y-axis (di left)
        vertices[vertexIndex++].set(data.offsetX - TICK_SIZE/2, screenY);
        vertices[vertexIndex++].set(data.offsetX + TICK_SIZE/2, screenY);
    }
    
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
    geometry->setLineWidth(3);
    geometry->setDrawingMode(QSGGeometry::DrawLineStrip);
    
    QSGGeometry::Point2D *vertices = geometry->vertexDataAsPoint2D();
    
    for (int i = 0; i < data.points.size(); ++i) {
        const QPointF &point = data.points[i];
        float screenX = data.offsetX + (point.x() - data.bounds.left()) * data.scaleX;
        //  FIXED: Y coordinates conversion dari mathematical ke screen coordinates
        float screenY = data.offsetY - ((point.y() - data.bounds.bottom()) * data.scaleY);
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
    
    float nodeRadius = 6.0f;
    
    for (const QPointF &point : data.points) {
        float centerX = data.offsetX + (point.x() - data.bounds.left()) * data.scaleX;
        //  FIXED: Y coordinates conversion dari mathematical ke screen coordinates
        float centerY = data.offsetY - ((point.y() - data.bounds.bottom()) * data.scaleY);
        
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
    if (text.isEmpty()) return nullptr;
    
    QFontMetrics fm(m_tickFont);
    QRect textRect = fm.boundingRect(text);
    
    // Create a pixmap to render text
    QPixmap textPixmap(textRect.width() + 4, textRect.height() + 4);
    textPixmap.fill(Qt::transparent);
    
    QPainter painter(&textPixmap);
    painter.setFont(m_tickFont);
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
    
    //  ENHANCED: X-axis tick labels dengan formatting yang lebih baik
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
    
    //  ENHANCED: Y-axis tick labels dengan formatting yang lebih baik
    for (int i = 0; i < data.yTickValues.size(); ++i) {
        float value = data.yTickValues[i];
        QString text;
        
        // Smart formatting untuk Y-axis dengan enhanced precision control
        if (qAbs(value) < 0.001f) {
            text = "0"; // Display zero tanpa decimal
        } else if (qAbs(value) >= 1000.0f) {
            text = QString::number(value, 'f', 0); // No decimal untuk nilai besar (1000)
        } else if (qAbs(value) >= 100.0f) {
            text = QString::number(value, 'f', 0); // No decimal untuk nilai 100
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
    
    //  VALIDATION: Check size dan data availability
    if (m_nodes.isEmpty() || width() <= 0 || height() <= 0) {
        return rootNode;
    }
    
    GraphData data = calculateGraphData();
    
    //  VALIDATION: Ensure data calculation successful
    if (data.points.isEmpty()) {
        return rootNode;
    }
    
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

// 🔧 ZOOM: Mouse wheel event for zooming
void GraphRenderer::wheelEvent(QWheelEvent *event)
{
    const float zoomSpeed = 0.1f;
    const QPointF mousePos = event->position();
    
    // Calculate zoom factor change
    float zoomDelta = event->angleDelta().y() > 0 ? zoomSpeed : -zoomSpeed;
    float newZoomFactor = m_zoomFactor + zoomDelta;
    newZoomFactor = qBound(0.1f, newZoomFactor, 10.0f);
    
    if (newZoomFactor != m_zoomFactor) {
        // Calculate zoom center in data coordinates
        QPointF zoomCenter = screenToData(mousePos);
        
        // Update zoom factor
        float oldZoom = m_zoomFactor;
        setZoomFactor(newZoomFactor);
        
        // Adjust pan offset to keep zoom center fixed
        float zoomRatio = m_zoomFactor / oldZoom;
        QPointF newZoomCenter = screenToData(mousePos);
        QPointF panDelta = zoomCenter - newZoomCenter;
        setPanOffset(m_panOffset + panDelta);
    }
    
    event->accept();
}

// 🔧 ZOOM: Mouse press event for panning
void GraphRenderer::mousePressEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_isPanning = true;
        m_lastPanPoint = event->position();
        event->accept();
    } else {
        QQuickItem::mousePressEvent(event);
    }
}

// 🔧 ZOOM: Mouse move event for panning
void GraphRenderer::mouseMoveEvent(QMouseEvent *event)
{
    if (m_isPanning && (event->buttons() & Qt::LeftButton)) {
        QPointF currentPos = event->position();
        QPointF delta = currentPos - m_lastPanPoint;
        
        // Convert screen delta to data coordinates delta
        QPointF dataDelta = screenDeltaToDataDelta(delta);
        
        // Update pan offset (negative because we're moving the view, not the data)
        setPanOffset(m_panOffset - dataDelta);
        
        m_lastPanPoint = currentPos;
        event->accept();
    } else {
        QQuickItem::mouseMoveEvent(event);
    }
}

// 🔧 ZOOM: Mouse release event for panning
void GraphRenderer::mouseReleaseEvent(QMouseEvent *event)
{
    if (event->button() == Qt::LeftButton) {
        m_isPanning = false;
        event->accept();
    } else {
        QQuickItem::mouseReleaseEvent(event);
    }
}

// 🔧 ZOOM: Convert screen coordinates to data coordinates
QPointF GraphRenderer::screenToData(const QPointF &screenPos) const
{
    GraphData data = calculateGraphData();
    
    float dataX = data.bounds.left() + (screenPos.x() - data.offsetX) / data.scaleX;
    float dataY = data.bounds.bottom() + (data.offsetY - screenPos.y()) / data.scaleY;
    
    return QPointF(dataX, dataY);
}

// 🔧 ZOOM: Convert screen delta to data delta
QPointF GraphRenderer::screenDeltaToDataDelta(const QPointF &screenDelta) const
{
    GraphData data = calculateGraphData();
    
    float dataDeltaX = screenDelta.x() / data.scaleX;
    float dataDeltaY = -screenDelta.y() / data.scaleY;  // Negative because screen Y increases downward
    
    return QPointF(dataDeltaX, dataDeltaY);
}