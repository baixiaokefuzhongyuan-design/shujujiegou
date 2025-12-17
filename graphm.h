#ifndef GRAPHM_H
#define GRAPHM_H

#include "graph.h"
#include <vector>
#include <QPoint>
#include <QString>

#define _USE_MATH_DEFINES
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

class Graphm : public Graph {
public:
    int **matrix;
    std::vector<QPoint> nodePositions;
    std::vector<QString> nodeLabels;

    Graphm(int numVert);
    ~Graphm();

    // 图操作接口
    Edge FirstEdge(int oneVertex) override;
    Edge NextEdge(Edge preEdge) override;
    void setEdge(int from, int to, int weight) override;
    void delEdge(int from, int to) override;

    // 绘图相关接口
    void calculateNodePositions(int centerX, int centerY, int radius) override;
    std::vector<QPoint> getNodePositions() const override { return nodePositions; }
    std::vector<QString> getNodeLabels() const override { return nodeLabels; }
    void setNodeLabels(const std::vector<QString>& labels) override { nodeLabels = labels; }

    // 辅助方法
    void printMatrix() const;  // 打印邻接矩阵（调试用）
};

#endif // GRAPHM_H
