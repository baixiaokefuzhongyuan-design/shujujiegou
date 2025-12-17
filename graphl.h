#ifndef GRAPHL_H
#define GRAPHL_H

#include "graph.h"
#include "dist.h"
#include <queue>
#include <vector>
#include <cmath>
#include <QPoint>
#include <QString>
#include <stack>
#include <limits>
#include <iostream>

struct listUnit {
    int vertex;
    int weight;
};

template<class Elem>
class Link {
public:
    Elem element;
    Link *next;
    Link(const Elem& elemval, Link *nextval = NULL) {
        element = elemval;
        next = nextval;
    }
    Link(Link *nextval = NULL) {
        next = nextval;
    }
};

template<class Elem>
class LList {
public:
    Link<Elem> *head;
    LList() {
        head = new Link<Elem>();
    }
};

class Graphl : public Graph {
private:
    LList<listUnit> *graList;
    std::vector<QPoint> nodePositions;
    std::vector<QString> nodeLabels;

    // 逐步遍历相关变量
    std::queue<int> bfsQueue;
    std::stack<int> dfsStack;

public:
    std::vector<int> traversalOrder;
    int currentTraversalIndex;
    bool traversalStarted;
    bool isDFS;
    Graphl(int numVert);
    ~Graphl();

    // 遍历相关方法
    void DFS(int v);
    void BFS(int v);

    // 逐步遍历方法
    void startDFS(int v);
    void startBFS(int v);
    int nextStep();
    void resetTraversal();
    bool isTraversalFinished();

    const std::vector<int>& getTraversalOrder() const { return traversalOrder; }
    void clearTraversalOrder() {
        traversalOrder.clear();
        currentTraversalIndex = -1;
    }
    void resetMark() {
        for (int i = 0; i < numVertex; i++) {
            Mark[i] = UNVISITED;
        }
    }

    // 图操作接口
    Edge FirstEdge(int oneVertex) override;
    Edge NextEdge(Edge preEdge) override;
    void setEdge(int from, int to, int weight) override;
    void delEdge(int from, int to) override;

    // 图形界面相关方法
    void calculateNodePositions(int centerX, int centerY, int radius) override {
        int nodeCount = numVertex;
        nodePositions.clear();
        nodePositions.resize(nodeCount);

        for (int i = 0; i < nodeCount; ++i) {
            double angle = 2 * M_PI * i / nodeCount;
            int x = centerX + radius * std::cos(angle);
            int y = centerY + radius * std::sin(angle);
            nodePositions[i] = QPoint(x, y);
        }
    }

    std::vector<QPoint> getNodePositions() const override {
        return nodePositions;
    }

    std::vector<QString> getNodeLabels() const override {
        return nodeLabels;
    }

    void setNodeLabels(const std::vector<QString>& labels) override {
        nodeLabels = labels;
    }

    // 辅助方法
    bool IsEdge(Edge e)  {
        return e.to >= 0 && e.to < numVertex;
    }

    int ToVertex(Edge e)  {
        return e.to;
    }

    // Prim算法实现
    void Prim(int s, Edge* &MST) {
        // 初始化最小生成树
        MST = new Edge[numVertex - 1];
        int MSTtag = 0;

        // 创建距离数组
        Dist *D;
        D = new Dist[numVertex];

        // 初始化所有顶点
        for(int i = 0; i < numVertex; i++) {
            Mark[i] = UNVISITED;
            D[i].index = i;
            D[i].length = INFINITE;
            D[i].pre = s;
        }

        // 设置起始顶点
        D[s].length = 0;
        Mark[s] = VISITED;
        int v = s;

        // 主循环，需要找到n-1条边
        for(int i = 0; i < numVertex - 1; i++) {
            // 如果当前顶点到其他未访问顶点的距离都是无穷大，说明图不连通
            if(D[v].length == INFINITE) {
                delete[] MST;
                MST = nullptr;
                delete[] D;
                return; // 图不连通，无法生成最小生成树
            }

            // 更新当前顶点v的所有邻接顶点的距离
            for(Edge e = FirstEdge(v); IsEdge(e); e = NextEdge(e)) {
                int w = ToVertex(e);
                if(Mark[w] != VISITED && D[w].length > e.weight) {
                    D[w].length = e.weight;
                    D[w].pre = v;
                }
            }

            // 找到距离最小的未访问顶点
            int minDist = INFINITE;
            int minVertex = -1;
            for(int j = 0; j < numVertex; j++) {
                if(Mark[j] != VISITED && D[j].length < minDist) {
                    minDist = D[j].length;
                    minVertex = j;
                }
            }

            // 如果没有找到合适的顶点，说明图不连通
            if(minVertex == -1) {
                delete[] MST;
                MST = nullptr;
                delete[] D;
                return;
            }

            // 将找到的最小边加入最小生成树
            MST[MSTtag].from = D[minVertex].pre;
            MST[MSTtag].to = minVertex;
            MST[MSTtag].weight = D[minVertex].length;
            MSTtag++;

            // 标记新加入的顶点为已访问
            Mark[minVertex] = VISITED;
            v = minVertex;
        }

        delete[] D;
    }

    // 获取最小生成树总权重的辅助方法
    int getMSTTotalWeight(Edge* MST, int edgeCount) {
        if (MST == nullptr) return -1;

        int totalWeight = 0;
        for (int i = 0; i < edgeCount; i++) {
            totalWeight += MST[i].weight;
        }
        return totalWeight;
    }

    // 打印最小生成树的辅助方法
    void printMST(Edge* MST, int edgeCount) {
        if (MST == nullptr) {
            std::cout << "图不连通，无法生成最小生成树" << std::endl;
            return;
        }

        std::cout << "最小生成树的边：" << std::endl;
        for (int i = 0; i < edgeCount; i++) {
            std::cout << "边 " << MST[i].from << " - " << MST[i].to
                      << "，权重: " << MST[i].weight << std::endl;
        }
        std::cout << "总权重: " << getMSTTotalWeight(MST, edgeCount) << std::endl;
    }

    // 获取MST总权重的辅助方法

};


#endif // GRAPHL_H
