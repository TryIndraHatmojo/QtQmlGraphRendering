#ifndef GRAPHRENDERER_H
#define GRAPHRENDERER_H

#include <QtQuick/QQuickItem>
#include <QtQuick/QSGGeometryNode>
#include <QtQuick/QSGFlatColorMaterial>
#include <QtQuick/QSGVertexColorMaterial>
#include <QVariantList>

class GraphRenderer : public QQuickItem
{
    Q_OBJECT
    Q_PROPERTY(QVariantList nodes READ nodes WRITE setNodes NOTIFY nodesChanged)
    Q_PROPERTY(QColor gridColor READ gridColor WRITE setGridColor NOTIFY gridColorChanged)
    Q_PROPERTY(QColor axisColor READ axisColor WRITE setAxisColor NOTIFY axisColorChanged)
    Q_PROPERTY(QColor lineColor READ lineColor WRITE setLineColor NOTIFY lineColorChanged)
    Q_PROPERTY(QColor nodeColor READ nodeColor WRITE setNodeColor NOTIFY nodeColorChanged)
    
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

protected:
    QSGNode *updatePaintNode(QSGNode *oldNode, UpdatePaintNodeData *) override;

signals:
    void nodesChanged();
    void gridColorChanged();
    void axisColorChanged();
    void lineColorChanged();
    void nodeColorChanged();

private:
    struct GraphData {
        QList<QPointF> points;
        QRectF bounds;
        float scaleX, scaleY;
        float offsetX, offsetY;
        int tickCountX, tickCountY;
        float tickSpacingX, tickSpacingY;
    };
    
    GraphData calculateGraphData() const;
    QSGGeometryNode* createGridNode(const GraphData &data) const;
    QSGGeometryNode* createAxisNode(const GraphData &data) const;
    QSGGeometryNode* createGraphLineNode(const GraphData &data) const;
    QSGGeometryNode* createNodesNode(const GraphData &data) const;
    
    QVariantList m_nodes;
    QColor m_gridColor;
    QColor m_axisColor;
    QColor m_lineColor;
    QColor m_nodeColor;
    
    bool m_geometryChanged;
};

#endif // GRAPHRENDERER_H
