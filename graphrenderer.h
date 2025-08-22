#ifndef GRAPHRENDERER_H
#define GRAPHRENDERER_H

#include <QtQuick/QQuickItem>
#include <QtQuick/QSGGeometryNode>
#include <QtQuick/QSGFlatColorMaterial>
#include <QtQuick/QSGVertexColorMaterial>
#include <QtQuick/QSGSimpleTextureNode>
#include <QtGui/QFont>
#include <QtGui/QFontMetrics>
#include <QVariantList>

class GraphRenderer : public QQuickItem
{
    Q_OBJECT
    Q_PROPERTY(QVariantList nodes READ nodes WRITE setNodes NOTIFY nodesChanged)
    Q_PROPERTY(QColor gridColor READ gridColor WRITE setGridColor NOTIFY gridColorChanged)
    Q_PROPERTY(QColor axisColor READ axisColor WRITE setAxisColor NOTIFY axisColorChanged)
    Q_PROPERTY(QColor lineColor READ lineColor WRITE setLineColor NOTIFY lineColorChanged)
    Q_PROPERTY(QColor nodeColor READ nodeColor WRITE setNodeColor NOTIFY nodeColorChanged)
    Q_PROPERTY(QColor tickLabelColor READ tickLabelColor WRITE setTickLabelColor NOTIFY tickLabelColorChanged)
    Q_PROPERTY(int tickLabelSize READ tickLabelSize WRITE setTickLabelSize NOTIFY tickLabelSizeChanged)
    Q_PROPERTY(float yAxisBase READ yAxisBase WRITE setYAxisBase NOTIFY yAxisBaseChanged)
    Q_PROPERTY(float zoomFactor READ zoomFactor WRITE setZoomFactor NOTIFY zoomFactorChanged)
    Q_PROPERTY(QPointF panOffset READ panOffset WRITE setPanOffset NOTIFY panOffsetChanged)
    
public:
    explicit GraphRenderer(QQuickItem *parent = nullptr);
    
    QVariantList nodes() const { return m_nodes; }
    void setNodes(const QVariantList &nodes);
    
    QColor gridColor() const { return m_gridColor; }
    void setGridColor(const QColor &color);
    
    QColor axisColor() const { return m_axisColor; }
    void setAxisColor(const QColor &color);
    
    QColor lineColor() const { return m_lineColor; }
    void setLineColor(const QColor &color);
    
    QColor nodeColor() const { return m_nodeColor; }
    void setNodeColor(const QColor &color);
    
    QColor tickLabelColor() const { return m_tickLabelColor; }
    void setTickLabelColor(const QColor &color);
    
    int tickLabelSize() const { return m_tickLabelSize; }
    void setTickLabelSize(int size);
    
    float yAxisBase() const { return m_yAxisBase; }
    void setYAxisBase(float base);
    
    float zoomFactor() const { return m_zoomFactor; }
    void setZoomFactor(float factor);
    
    QPointF panOffset() const { return m_panOffset; }
    void setPanOffset(const QPointF &offset);

protected:
    QSGNode *updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *) override;
    void wheelEvent(QWheelEvent *event) override;
    void mousePressEvent(QMouseEvent *event) override;
    void mouseMoveEvent(QMouseEvent *event) override;
    void mouseReleaseEvent(QMouseEvent *event) override;

signals:
    void nodesChanged();
    void gridColorChanged();
    void axisColorChanged();
    void lineColorChanged();
    void nodeColorChanged();
    void tickLabelColorChanged();
    void tickLabelSizeChanged();
    void yAxisBaseChanged();
    void zoomFactorChanged();
    void panOffsetChanged();

private:
    struct GraphData {
        QList<QPointF> points;
        QRectF bounds;
        float scaleX, scaleY;
        float offsetX, offsetY;
        int tickCountX, tickCountY;
        float tickSpacingX, tickSpacingY;
        QList<float> xTickValues;
        QList<float> yTickValues;
        QList<QPointF> xTickPositions;
        QList<QPointF> yTickPositions;
        
        // 🔧 ZOOM: Zoom and pan transformations
        float zoomFactor;
        QPointF panOffset;
        QRectF viewBounds;  // Current visible area in data coordinates
    };
    
    GraphData calculateGraphData() const;
    QSGGeometryNode* createGridNode(const GraphData &data) const;
    QSGGeometryNode* createAxisNode(const GraphData &data) const;
    QSGGeometryNode* createGraphLineNode(const GraphData &data) const;
    QSGGeometryNode* createNodesNode(const GraphData &data) const;
    QSGNode* createTickLabelsNode(const GraphData &data) const;
    QSGSimpleTextureNode* createTextNode(const QString &text, const QPointF &position, const QColor &color) const;
    
    // 🔧 ZOOM: Helper methods for coordinate conversion
    QPointF screenToData(const QPointF &screenPos) const;
    QPointF screenDeltaToDataDelta(const QPointF &screenDelta) const;
    
    QVariantList m_nodes;
    QColor m_gridColor;
    QColor m_axisColor;
    QColor m_lineColor;
    QColor m_nodeColor;
    QColor m_tickLabelColor;
    int m_tickLabelSize;
    float m_yAxisBase;
    
    // 🔧 ZOOM: Zoom and pan state
    float m_zoomFactor;
    QPointF m_panOffset;
    bool m_isPanning;
    QPointF m_lastPanPoint;
    QRectF m_originalBounds;  // Original data bounds without zoom/pan
    
    bool m_geometryChanged;
    QFont m_tickFont;
};

#endif // GRAPHRENDERER_H
