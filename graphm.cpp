#include "graphm.h"
#include <iostream>

Graphm::Graphm(int numVert) : Graph(numVert) {
    int i, j;

    matrix = new int*[numVertex];
    for (i = 0; i < numVertex; i++) {
        matrix[i] = new int[numVertex];

        for (j = 0; j < numVertex; j++) {
            matrix[i][j] = 0;
        }
    }


    nodeLabels.resize(numVertex);
    for (i = 0; i < numVertex; i++) {
        nodeLabels[i] = QString::number(i);
    }
}

Graphm::~Graphm() {

    for (int i = 0; i < numVertex; i++) {
        delete[] matrix[i];
    }
    delete[] matrix;
}

Edge Graphm::FirstEdge(int oneVertex) {
    Edge myEdge;
    myEdge.from = oneVertex;
    myEdge.to = -1;
    myEdge.weight = 0;


    for (int i = 0; i < numVertex; i++) {
        if (matrix[oneVertex][i] != 0) {
            myEdge.to = i;
            myEdge.weight = matrix[oneVertex][i];
            break;
        }
    }
    return myEdge;
}

Edge Graphm::NextEdge(Edge preEdge) {
    Edge myEdge;
    myEdge.from = preEdge.from;
    myEdge.to = -1;
    myEdge.weight = 0;

    if (preEdge.to < numVertex) {

        for (int i = preEdge.to + 1; i < numVertex; i++) {
            if (matrix[preEdge.from][i] != 0) {
                myEdge.to = i;
                myEdge.weight = matrix[preEdge.from][i];
                break;
            }
        }
    }
    return myEdge;
}

void Graphm::setEdge(int from, int to, int weight) {

    if (matrix[from][to] <= 0) {
        numEdge++;
        Indegree[to]++;
    }
    matrix[from][to] = weight;
}

void Graphm::delEdge(int from, int to) {

    if (matrix[from][to] > 0) {
        numEdge--;
        Indegree[to]--;
    }
    matrix[from][to] = 0;
}

void Graphm::calculateNodePositions(int centerX, int centerY, int radius) {
    int nodeCount = numVertex;
    nodePositions.clear();
    nodePositions.resize(nodeCount);

    // 圆形布局算法
    for (int i = 0; i < nodeCount; ++i) {
        double angle = 2 * M_PI * i / nodeCount;  // 等分圆周
        int x = centerX + radius * std::cos(angle);
        int y = centerY + radius * std::sin(angle);
        nodePositions[i] = QPoint(x, y);
    }
}

void Graphm::printMatrix() const {
    std::cout << "邻接矩阵 (" << numVertex << "x" << numVertex << "):" << std::endl;
    std::cout << "   ";
    for (int i = 0; i < numVertex; i++) {
        std::cout << i << " ";
    }
    std::cout << std::endl;

    for (int i = 0; i < numVertex; i++) {
        std::cout << i << ": ";
        for (int j = 0; j < numVertex; j++) {
            std::cout << matrix[i][j] << " ";
        }
        std::cout << std::endl;
    }
}
