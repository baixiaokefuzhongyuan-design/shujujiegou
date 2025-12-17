#ifndef GRAPH_H
#define GRAPH_H

#include <vector>
#include <QPoint>
#include <QString>

#define _USE_MATH_DEFINES
#include <cmath>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

// 使用static const避免重复定义问题
static const int UNVISITED = 1000;
static const int VISITED = 1;
static const int INFINITE = 1001;
//static const int INFINITY = 9999;

class Edge {
public:
    int from, to, weight;
    Edge() {
        from = -1; to = -1; weight = 0;
    }
    Edge(int f, int t, int w) {
        from = f; to = t; weight = w;
    }
};

class Graph {
public:
    int numVertex;
    int numEdge;
    int *Mark;
    int *Indegree;

     std::vector<QPoint> nodePositions;
     std::vector<QString> nodeLabels;

    Graph(int numVert);
    virtual ~Graph();

    int VerticesNum() {
        return numVertex;
    }

    bool IsEdge(Edge oneEdge) {
        if (oneEdge.weight > 0 && oneEdge.weight < INFINITY && oneEdge.to >= 0)
            return true;
        else return false;
    }

    // 纯虚函数 - 需要在派生类中实现
    virtual Edge FirstEdge(int oneVertex) = 0;
    virtual Edge NextEdge(Edge preEdge) = 0;
    virtual void setEdge(int from, int to, int weight) = 0;
    virtual void delEdge(int from, int to) = 0;

    // 绘图相关纯虚函数
    virtual void calculateNodePositions(int centerX, int centerY, int radius) ;
    virtual std::vector<QPoint> getNodePositions() const = 0;
    virtual std::vector<QString> getNodeLabels() const = 0;
    virtual void setNodeLabels(const std::vector<QString>& labels) = 0;
};

#endif // GRAPH_H
