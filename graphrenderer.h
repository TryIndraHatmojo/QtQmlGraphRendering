#ifndef GRAPHRENDERER_H
#define GRAPHRENDERER_H

#include <QtQuick/QQuickItem>
#include <QtQuick/QSGGeometryNode>
#include <QtQuick/QSGFlatColorMaterial>
#include <QtQuick/QSGVertexColorMaterial>
#include <QtQuick/QSGSimpleTextureNode>
#include <QtGui/QFont>
#include <QtGui/QFontMetrics>
#include <QtGui/QMouseEvent>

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
    Q_PROPERTY(qreal zoomLevel READ zoomLevel WRITE setZoomLevel NOTIFY zoomLevelChanged)
    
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
    
    qreal zoomLevel() const { return m_zoomLevel; }
    void setZoomLevel(qreal level);

protected:
    QSGNode *updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *) override;
    void mousePressEvent(QMouseEvent *event) override;

signals:
    void nodesChanged();
    void gridColorChanged();
    void axisColorChanged();
    void lineColorChanged();
    void nodeColorChanged();
    void tickLabelColorChanged();
    void tickLabelSizeChanged();
    void zoomLevelChanged();
    
    // Signals for click events
    void nodeClicked(qreal x, qreal y);
    void edgeClicked(qreal startX, qreal startY, qreal endX, qreal endY);

private:
    struct Edge {
        int startNodeIndex;
        int endNodeIndex;
        QPointF startPoint;
        QPointF endPoint;
    };

    struct GraphData {
        QList<QPointF> points;
        QList<Edge> edges;
        QRectF bounds;
        float scaleX, scaleY;
        float offsetX, offsetY;
        int tickCountX, tickCountY;
        float tickSpacingX, tickSpacingY;
        QList<float> xTickValues;
        QList<float> yTickValues;
        QList<QPointF> xTickPositions;
        QList<QPointF> yTickPositions;
    };
    
    GraphData calculateGraphData() const;
    QSGGeometryNode* createGridNode(const GraphData &data) const;
    QSGGeometryNode* createAxisNode(const GraphData &data) const;
    QSGGeometryNode* createGraphLineNode(const GraphData &data) const;
    QSGGeometryNode* createNodesNode(const GraphData &data) const;
    QSGGeometryNode* createHighestNodeMarker(const GraphData &data) const;  // Method baru untuk node tertinggi
    QSGNode* createTickLabelsNode(const GraphData &data) const;
    QSGSimpleTextureNode* createTextNode(const QString &text, const QPointF &position, const QColor &color) const;
    
    // Utility methods for click detection
    bool isPointInNode(const QPointF &clickPos, const QPointF &nodePos, const GraphData &data) const;
    bool isPointNearEdge(const QPointF &clickPos, const Edge &edge, const GraphData &data) const;
    double distancePointToLine(const QPointF &point, const QPointF &lineStart, const QPointF &lineEnd) const;
    QPointF worldToScreen(const QPointF &worldPoint, const GraphData &data) const;
    int findClickedNode(const QPointF &clickPos, const GraphData &data) const;
    int findClickedEdge(const QPointF &clickPos, const GraphData &data) const;
    
    // Line intersection methods
    struct IntersectionPoint {
        QPointF point;
        int edge1Index;
        int edge2Index;
        Edge edge1;
        Edge edge2;
    };
    
    bool findLineIntersection(const QPointF &p1, const QPointF &p2, const QPointF &p3, const QPointF &p4, QPointF &intersection) const;
    QList<IntersectionPoint> findAllIntersections(const GraphData &data) const;
    QSGGeometryNode* createIntersectionPointsNode(const QList<IntersectionPoint> &intersections, const GraphData &data) const;
    
    QVariantList m_nodes;
    QColor m_gridColor;
    QColor m_axisColor;
    QColor m_lineColor;
    QColor m_nodeColor;
    QColor m_tickLabelColor;
    int m_tickLabelSize;
    qreal m_zoomLevel;
    
    bool m_geometryChanged;
    QFont m_tickFont;
};

#endif // GRAPHRENDERER_H
