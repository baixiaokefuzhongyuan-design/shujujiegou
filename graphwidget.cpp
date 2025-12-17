#include "graphwidget.h"
#include "graph.h"
#include "graphm.h"
#include "graphl.h"
#include "mainwindow.h"
#include <QPainter>
#include <QPen>
#include <QBrush>
#include <QFont>
#include <QResizeEvent>
#include <algorithm>

#ifndef M_PI
#define M_PI 3.14159265358979323846
#endif

GraphWidget::GraphWidget(QWidget *parent)
    : QWidget(parent)
    , currentGraph(nullptr)
{
    setMinimumSize(400, 400);
}

void GraphWidget::setGraph(Graph* graph) {
    currentGraph = graph;
    if (currentGraph) {
        currentGraph->calculateNodePositions(width() / 2, height() / 2,
                                           std::min(width(), height()) / 3);
    }
    this->update();
}

void GraphWidget::paintEvent(QPaintEvent *event) {
    Q_UNUSED(event);

    if (!currentGraph) {
        QPainter painter(this);
        painter.setRenderHint(QPainter::Antialiasing);
        painter.drawText(rect(), Qt::AlignCenter, "请先创建图");
        return;
    }

    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);

    // 先绘制普通边，再绘制MST边，最后绘制节点
    drawEdges(painter);
    drawMSTEdges(painter);  // 绘制MST边（在普通边之上）
    drawNodes(painter);
}

void GraphWidget::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);

    if (currentGraph) {
        currentGraph->calculateNodePositions(width() / 2, height() / 2,
                                           std::min(width(), height()) / 3);
        this->update();
    }
}

MainWindow* GraphWidget::getMainWindow() const {
    // 通过父窗口链找到MainWindow
    QWidget* parent = this->parentWidget();
    while (parent) {
        MainWindow* mainWindow = qobject_cast<MainWindow*>(parent);
        if (mainWindow) {
            return mainWindow;
        }
        parent = parent->parentWidget();
    }
    return nullptr;
}

// ==================== 辅助函数：适配不同图类型 ====================

bool GraphWidget::hasEdge(int from, int to) const {
    if (!currentGraph) return false;

    Graphm* graphm = dynamic_cast<Graphm*>(currentGraph);
    if (graphm) {
        if (from >= 0 && from < graphm->numVertex && to >= 0 && to < graphm->numVertex) {
            return graphm->matrix[from][to] != 0;
        }
        return false;
    }

    Graphl* graphl = dynamic_cast<Graphl*>(currentGraph);
    if (graphl) {
        if (from >= 0 && from < graphl->numVertex) {
            Edge e = graphl->FirstEdge(from);
            while (graphl->IsEdge(e)) {
                if (e.to == to) return true;
                e = graphl->NextEdge(e);
            }
        }
        return false;
    }

    return false;
}

int GraphWidget::getEdgeWeight(int from, int to) const {
    if (!currentGraph) return 0;

    Graphm* graphm = dynamic_cast<Graphm*>(currentGraph);
    if (graphm) {
        if (from >= 0 && from < graphm->numVertex && to >= 0 && to < graphm->numVertex) {
            return graphm->matrix[from][to];
        }
        return 0;
    }

    Graphl* graphl = dynamic_cast<Graphl*>(currentGraph);
    if (graphl) {
        if (from >= 0 && from < graphl->numVertex) {
            Edge e = graphl->FirstEdge(from);
            while (graphl->IsEdge(e)) {
                if (e.to == to) return e.weight;
                e = graphl->NextEdge(e);
            }
        }
        return 0;
    }

    return 0;
}

std::vector<QPoint> GraphWidget::getNodePositions() const {
    if (!currentGraph) return {};

    try {
        return currentGraph->getNodePositions();
    } catch (...) {
        std::vector<QPoint> positions;
        int nodeCount = getNodeCount();
        if (nodeCount == 0) return positions;

        int centerX = width() / 2;
        int centerY = height() / 2;
        int radius = std::min(width(), height()) / 3;

        for (int i = 0; i < nodeCount; ++i) {
            double angle = 2 * M_PI * i / nodeCount;
            int x = centerX + static_cast<int>(radius * std::cos(angle));
            int y = centerY + static_cast<int>(radius * std::sin(angle));
            positions.push_back(QPoint(x, y));
        }
        return positions;
    }
}

std::vector<QString> GraphWidget::getNodeLabels() const {
    if (!currentGraph) return {};

    try {
        return currentGraph->getNodeLabels();
    } catch (...) {
        std::vector<QString> labels;
        int nodeCount = getNodeCount();
        for (int i = 0; i < nodeCount; ++i) {
            labels.push_back(QString::number(i));
        }
        return labels;
    }
}

int GraphWidget::getNodeCount() const {
    return currentGraph ? currentGraph->numVertex : 0;
}

// ==================== 绘图函数 ====================

void GraphWidget::drawEdges(QPainter &painter) {
    int nodeCount = getNodeCount();
    if (nodeCount == 0) return;

    const auto nodePositions = getNodePositions();

    QPen pen(Qt::blue);
    pen.setWidth(2);  // 普通边细一些
    painter.setPen(pen);

    for (int from = 0; from < nodeCount; ++from) {
        for (int to = from + 1; to < nodeCount; ++to) {
            if (hasEdge(from, to)) {
                int weight = getEdgeWeight(from, to);
                QPoint start = nodePositions[from];
                QPoint end = nodePositions[to];

                painter.drawLine(start, end);

                if (showWeights && weight != 0 && weight != 1) {
                    drawEdgeWeight(painter, from, to, weight);
                }
            }
        }
    }
}

void GraphWidget::drawMSTEdges(QPainter &painter) {
    MainWindow* mainWindow = getMainWindow();
    if (!mainWindow || !mainWindow->isPrimStarted()) return;

    const auto& mstEdges = mainWindow->getMSTEdges();
    if (mstEdges.empty()) return;

    const auto nodePositions = getNodePositions();

    // 设置MST边的样式
    QPen pen(Qt::red);
    pen.setWidth(4);  // MST边粗一些，突出显示
    pen.setStyle(Qt::SolidLine);
    painter.setPen(pen);

    for (const Edge& edge : mstEdges) {
        if (edge.from < nodePositions.size() && edge.to < nodePositions.size()) {
            QPoint start = nodePositions[edge.from];
            QPoint end = nodePositions[edge.to];
            painter.drawLine(start, end);

            // 绘制MST边的权重
            if (showWeights) {
                QFont font = painter.font();
                font.setPointSize(10);
                font.setBold(true);
                painter.setFont(font);

                QPen textPen(Qt::darkRed);
                painter.setPen(textPen);

                QString weightStr = QString::number(edge.weight);
                QPoint midPoint((start.x() + end.x()) / 2, (start.y() + end.y()) / 2);

                QFontMetrics metrics(font);
                QRect textRect = metrics.boundingRect(weightStr);
                textRect.moveCenter(midPoint);
                textRect.adjust(-4, -4, 4, 4);  // 更大的背景

                painter.setBrush(QBrush(QColor(255, 255, 200)));  // 浅黄色背景
                painter.setPen(Qt::NoPen);
                painter.drawRect(textRect);

                painter.setPen(textPen);
                painter.drawText(textRect, Qt::AlignCenter, weightStr);
            }
        }
    }
}

void GraphWidget::drawEdgeWeight(QPainter &painter, int from, int to, int weight) {
    const auto nodePositions = getNodePositions();
    if (from >= nodePositions.size() || to >= nodePositions.size()) return;

    QPoint start = nodePositions[from];
    QPoint end = nodePositions[to];

    QPoint midPoint((start.x() + end.x()) / 2, (start.y() + end.y()) / 2);

    QFont font = painter.font();
    font.setPointSize(8);  // 普通边权重字体小一些
    font.setBold(false);
    painter.setFont(font);

    QPen textPen(Qt::darkBlue);
    painter.setPen(textPen);

    QString weightStr = QString::number(weight);
    QFontMetrics metrics(font);
    QRect textRect = metrics.boundingRect(weightStr);
    textRect.moveCenter(midPoint);
    textRect.adjust(-2, -2, 2, 2);

    painter.setBrush(QBrush(Qt::white));
    painter.setPen(Qt::NoPen);
    painter.drawRect(textRect);

    painter.setPen(textPen);
    painter.drawText(textRect, Qt::AlignCenter, weightStr);
}

void GraphWidget::drawNodes(QPainter &painter) {
    int nodeCount = getNodeCount();
    if (nodeCount == 0) return;

    const auto nodePositions = getNodePositions();
    const auto nodeLabels = getNodeLabels();

    // 获取算法状态
    Graphl* graphl = dynamic_cast<Graphl*>(currentGraph);
    MainWindow* mainWindow = getMainWindow();

    int currentTraversalIndex = -1;
    std::vector<int> traversalOrder;
    std::vector<int> mstVertices;

    if (graphl) {
        currentTraversalIndex = graphl->currentTraversalIndex;
        traversalOrder = graphl->traversalOrder;
    }

    if (mainWindow && mainWindow->isPrimStarted()) {
        mstVertices = mainWindow->getMSTVertices();
    }

    QPen pen(Qt::black);
    pen.setWidth(2);

    QFont font = painter.font();
    font.setPointSize(12);
    font.setBold(true);
    painter.setFont(font);

    for (int i = 0; i < nodeCount; ++i) {
        if (i >= nodePositions.size()) break;

        QPoint center = nodePositions[i];

        // 设置节点颜色优先级：MST顶点 > 当前遍历节点 > 已访问节点 > 未访问节点
        if (!mstVertices.empty() &&
            std::find(mstVertices.begin(), mstVertices.end(), i) != mstVertices.end()) {
            // MST顶点 - 橙色高亮
            painter.setBrush(QBrush(QColor(255, 165, 0)));
            pen.setColor(Qt::darkRed);
        } else if (graphl && currentTraversalIndex >= 0 &&
                  i == graphl->traversalOrder[currentTraversalIndex]) {
            // 当前遍历节点 - 红色高亮
            painter.setBrush(QBrush(QColor(255, 100, 100)));
            pen.setColor(Qt::darkRed);
        } else if (graphl && currentTraversalIndex >= 0 &&
                   i < traversalOrder.size() &&
                   std::find(traversalOrder.begin(),
                            traversalOrder.begin() + currentTraversalIndex + 1,
                            i) != traversalOrder.begin() + currentTraversalIndex + 1) {
            // 已访问节点 - 浅绿色
            painter.setBrush(QBrush(QColor(144, 238, 144)));
            pen.setColor(Qt::darkGreen);
        } else {
            // 未访问节点 - 默认颜色
            painter.setBrush(QBrush(QColor(173, 216, 230)));
            pen.setColor(Qt::black);
        }

        painter.setPen(pen);
        painter.drawEllipse(center, nodeRadius, nodeRadius);

        // 绘制标签
        QString label = (i < nodeLabels.size()) ? nodeLabels[i] : QString::number(i);
        QRect textRect(center.x() - nodeRadius, center.y() - nodeRadius,
                       nodeRadius * 2, nodeRadius * 2);
        painter.drawText(textRect, Qt::AlignCenter, label);
    }
}
