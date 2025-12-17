#include "Graphl.h"
#include <queue>
#include <iostream>
#include <stack>

Graphl::Graphl(int numVert) : Graph(numVert) {
    graList = new LList<listUnit>[numVertex];
    nodeLabels.resize(numVertex);
    for (int i = 0; i < numVertex; i++) {
        nodeLabels[i] = QString::number(i);
    }
    traversalStarted = false;
    currentTraversalIndex = -1;
    isDFS = false;
}

Graphl::~Graphl() {
    // 释放链表内存
    for (int i = 0; i < numVertex; i++) {
        Link<listUnit>* current = graList[i].head;
        while (current != nullptr) {
            Link<listUnit>* temp = current;
            current = current->next;
            delete temp;
        }
    }
    delete[] graList;
}

Edge Graphl::FirstEdge(int oneVertex) {
    Edge myEdge;
    myEdge.from = oneVertex;
    myEdge.to = -1;
    myEdge.weight = 0;

    if (oneVertex < 0 || oneVertex >= numVertex) {
        return myEdge;
    }

    Link<listUnit> *temp = graList[oneVertex].head;
    if (temp->next != NULL) {
        myEdge.to = temp->next->element.vertex;
        myEdge.weight = temp->next->element.weight;
    }
    return myEdge;
}

Edge Graphl::NextEdge(Edge preEdge) {
    Edge myEdge;
    myEdge.from = preEdge.from;
    myEdge.to = -1;
    myEdge.weight = 0;

    if (preEdge.from < 0 || preEdge.from >= numVertex) {
        return myEdge;
    }

    Link<listUnit> *temp = graList[preEdge.from].head;

    // 找到当前边的位置
    while (temp->next != NULL && temp->next->element.vertex <= preEdge.to) {
        temp = temp->next;
    }

    if (temp->next != NULL) {
        myEdge.to = temp->next->element.vertex;
        myEdge.weight = temp->next->element.weight;
    }
    return myEdge;
}

void Graphl::setEdge(int from, int to, int weight) {
    if (from < 0 || from >= numVertex || to < 0 || to >= numVertex) {
        return;
    }

    Link<listUnit>* current = graList[from].head;

    // 找到插入位置
    while (current->next != nullptr && current->next->element.vertex < to) {
        current = current->next;
    }

    // 更新权重或插入新边
    if (current->next != nullptr && current->next->element.vertex == to) {
        current->next->element.weight = weight;
    } else {
        // 创建新的边节点
        listUnit newUnit;
        newUnit.vertex = to;
        newUnit.weight = weight;

        Link<listUnit>* newNode = new Link<listUnit>(newUnit, current->next);
        current->next = newNode;

        numEdge++;
        Indegree[to]++;
    }
}

void Graphl::delEdge(int from, int to) {
    if (from < 0 || from >= numVertex || to < 0 || to >= numVertex) {
        return;
    }

    Link<listUnit>* current = graList[from].head;

    while (current->next != nullptr && current->next->element.vertex < to) {
        current = current->next;
    }

    if (current->next != nullptr && current->next->element.vertex == to) {
        Link<listUnit>* temp = current->next;
        current->next = temp->next;
        delete temp;

        numEdge--;
        Indegree[to]--;
    }
}

void Graphl::DFS(int v) {
    if (v < 0 || v >= numVertex) return;

    Mark[v] = VISITED;
    traversalOrder.push_back(v);

    for (Edge e = FirstEdge(v); IsEdge(e); e = NextEdge(e)) {
        if (Mark[e.to] == UNVISITED) {
            DFS(e.to);
        }
    }
}

void Graphl::BFS(int v) {
    if (v < 0 || v >= numVertex) return;

    using std::queue;
    queue<int> Q;

    // 重置访问标记
    resetMark();
    traversalOrder.clear();

    Mark[v] = VISITED;
    traversalOrder.push_back(v);
    Q.push(v);

    while (!Q.empty()) {
        int u = Q.front();
        Q.pop();

        for (Edge e = FirstEdge(u); IsEdge(e); e = NextEdge(e)) {
            if (Mark[e.to] == UNVISITED) {
                Mark[e.to] = VISITED;
                traversalOrder.push_back(e.to);
                Q.push(e.to);
            }
        }
    }
}

// 逐步遍历实现
void Graphl::startDFS(int v) {
    resetTraversal();
    resetMark();
    traversalOrder.clear();

    isDFS = true;
    traversalStarted = true;

    Mark[v] = VISITED;
    traversalOrder.push_back(v);
    currentTraversalIndex = 0;

    // 初始化DFS栈
    while (!dfsStack.empty()) dfsStack.pop();
    dfsStack.push(v);
}

void Graphl::startBFS(int v) {
    resetTraversal();
    resetMark();
    traversalOrder.clear();

    isDFS = false;
    traversalStarted = true;

    Mark[v] = VISITED;
    traversalOrder.push_back(v);
    currentTraversalIndex = 0;

    // 初始化BFS队列
    while (!bfsQueue.empty()) bfsQueue.pop();
    bfsQueue.push(v);
}

int Graphl::nextStep() {
    if (!traversalStarted || currentTraversalIndex < 0) {
        return -1;
    }

    if (isDFS) {
        // DFS下一步
        if (dfsStack.empty()) {
            traversalStarted = false;
            return -1;
        }

        int current = dfsStack.top();
        bool foundUnvisited = false;

        // 查找当前节点的未访问邻居
        for (Edge e = FirstEdge(current); IsEdge(e); e = NextEdge(e)) {
            if (Mark[e.to] == UNVISITED) {
                Mark[e.to] = VISITED;
                traversalOrder.push_back(e.to);
                dfsStack.push(e.to);
                currentTraversalIndex = traversalOrder.size() - 1;
                foundUnvisited = true;
                break;
            }
        }

        if (!foundUnvisited) {
            dfsStack.pop();

            if (!dfsStack.empty()) {
                return nextStep(); // 递归调用处理下一个节点
            } else {
                traversalStarted = false;
                return -1;
            }
        }
    } else {
        // BFS下一步
        if (bfsQueue.empty()) {
            traversalStarted = false;
            return -1;
        }

        int current = bfsQueue.front();
        bfsQueue.pop();

        // 处理当前节点的所有未访问邻居
        for (Edge e = FirstEdge(current); IsEdge(e); e = NextEdge(e)) {
            if (Mark[e.to] == UNVISITED) {
                Mark[e.to] = VISITED;
                traversalOrder.push_back(e.to);
                bfsQueue.push(e.to);
            }
        }

        currentTraversalIndex++;
        if (currentTraversalIndex >= traversalOrder.size()) {
            currentTraversalIndex = traversalOrder.size() - 1;
        }
    }

    return currentTraversalIndex;
}

void Graphl::resetTraversal() {
    traversalStarted = false;
    currentTraversalIndex = -1;
    while (!bfsQueue.empty()) bfsQueue.pop();
    while (!dfsStack.empty()) dfsStack.pop();
    resetMark();
}

bool Graphl::isTraversalFinished() {
    return !traversalStarted;
}
