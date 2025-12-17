#include "graph.h"

Graph::Graph(int numVert) {
    numVertex = numVert;
    numEdge = 0;
    Indegree = new int[numVertex];
    Mark = new int[numVertex];
    for (int i = 0; i < numVertex; i++) {
        Mark[i] = UNVISITED;
        Indegree[i] = 0;
    }

}

void Graph::calculateNodePositions(int centerX, int centerY, int radius) {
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

Graph::~Graph() {
    delete [] Mark;
    delete [] Indegree;
}
