#ifndef GRAPHWIDGET_H
#define GRAPHWIDGET_H

#include <QWidget>
#include <vector>
#include <QPoint>
#include <QString>

// 前向声明
class Graph;
class MainWindow;

class GraphWidget : public QWidget
{
    Q_OBJECT

public:
    explicit GraphWidget(QWidget *parent = nullptr);
    void setGraph(Graph* graph);

    void setShowWeights(bool show) {
        showWeights = show;
        this->update();
    }

    void setNodeRadius(int radius) {
        nodeRadius = radius;
        this->update();
    }

protected:
    void paintEvent(QPaintEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    void drawEdges(QPainter &painter);
    void drawNodes(QPainter &painter);
    void drawEdgeWeight(QPainter &painter, int from, int to, int weight);
    void drawMSTEdges(QPainter &painter);  // 新增：绘制MST边

    // 辅助函数：适配不同图类型
    bool hasEdge(int from, int to) const;
    int getEdgeWeight(int from, int to) const;
    std::vector<QPoint> getNodePositions() const;
    std::vector<QString> getNodeLabels() const;
    int getNodeCount() const;

    Graph* currentGraph;
    bool showWeights = true;
    int nodeRadius = 25;

    // 获取主窗口引用
    MainWindow* getMainWindow() const;
};

#endif // GRAPHWIDGET_H
