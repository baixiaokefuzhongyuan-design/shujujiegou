#include "mainwindow.h"
#include <QMessageBox>
#include <QRegularExpression>
#include <QRegularExpressionMatch>
#include <QFileDialog>
#include <QSaveFile>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMenu>
#include <QAction>
#include <QMenuBar>
#include <QFileDialog>
#include <QSaveFile>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMenu>
#include <QAction>
#include <QFileDialog>
#include <QSaveFile>
#include <QFile>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>
#include <QMenu>
#include <QAction>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , currentGraph(nullptr)
    , currentGraphType(ADJACENCY_MATRIX)
    , currentStep(0)
    , primStarted(false)
    , primMST(nullptr)
    , primStep(0)
{
    setupUI();
    setWindowTitle("图可视化 - 邻接矩阵/邻接表");
    resize(1200, 800);
}

MainWindow::~MainWindow()
{
    clearGraph();
    if (primMST) {
        delete[] primMST;
    }
}

void MainWindow::setupUI()
{
    centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);

    mainLayout = new QVBoxLayout(centralWidget);

    modeGroup = new QGroupBox("选择模式", this);
    QHBoxLayout *modeLayout = new QHBoxLayout(modeGroup);
    graphModeBtn = new QPushButton("图");
    sortModeBtn = new QPushButton("排序");
    connect(graphModeBtn, &QPushButton::clicked, this, &MainWindow::onSelectGraphMode);
    connect(sortModeBtn, &QPushButton::clicked, this, &MainWindow::onSelectSortMode);
    modeLayout->addWidget(graphModeBtn);
    modeLayout->addWidget(sortModeBtn);
    modeLayout->addStretch();
    mainLayout->addWidget(modeGroup);

    typeGroup = new QGroupBox("选择图存储结构", this);
    QHBoxLayout *typeLayout = new QHBoxLayout(typeGroup);

    matrixRadio = new QRadioButton("邻接矩阵 (Graphm)");
    listRadio = new QRadioButton("邻接表 (Graphl)");
    matrixRadio->setChecked(true);

    typeLayout->addWidget(matrixRadio);
    typeLayout->addWidget(listRadio);
    typeLayout->addStretch();

    connect(matrixRadio, &QRadioButton::toggled, this, &MainWindow::onGraphTypeChanged);
    connect(listRadio, &QRadioButton::toggled, this, &MainWindow::onGraphTypeChanged);

    mainLayout->addWidget(typeGroup);

    inputGroup = new QGroupBox("图信息输入", this);
    QVBoxLayout *inputLayout = new QVBoxLayout(inputGroup);

    QHBoxLayout *nodeLayout = new QHBoxLayout();
    nodeLayout->addWidget(new QLabel("节点数量:"));
    nodeCountSpin = new QSpinBox();
    nodeCountSpin->setRange(1, 20);
    nodeCountSpin->setValue(5);
    nodeLayout->addWidget(nodeCountSpin);
    nodeLayout->addStretch();
    inputLayout->addLayout(nodeLayout);

    inputLayout->addWidget(new QLabel("边信息 (格式: 起点-终点-权重，每行一条边):"));
    edgesTextEdit = new QTextEdit();
    edgesTextEdit->setPlaceholderText("例如:\n0-1-3\n0-2-5\n1-2-2\n1-3-1\n2-4-4");
    edgesTextEdit->setMaximumHeight(100);
    inputLayout->addWidget(edgesTextEdit);

    createGraphBtn = new QPushButton("创建图");
    connect(createGraphBtn, &QPushButton::clicked, this, &MainWindow::onCreateGraph);
    inputLayout->addWidget(createGraphBtn);

    mainLayout->addWidget(inputGroup);

    controlGroup = new QGroupBox("显示控制", this);
    QHBoxLayout *controlLayout = new QHBoxLayout(controlGroup);

    nextStepBtn = new QPushButton("下一步");
    nextStepBtn->setEnabled(false);
    connect(nextStepBtn, &QPushButton::clicked, this, &MainWindow::onNextStep);

    resetBtn = new QPushButton("重置");
    resetBtn->setEnabled(false);
    connect(resetBtn, &QPushButton::clicked, this, &MainWindow::onReset);

    openGraphBtn = new QPushButton("打开图");
    connect(openGraphBtn, &QPushButton::clicked, this, &MainWindow::onOpenGraph);
    saveGraphBtn = new QPushButton("保存图");
    connect(saveGraphBtn, &QPushButton::clicked, this, &MainWindow::onSaveGraph);

    stepLabel = new QLabel("步骤: 0/0");

    controlLayout->addWidget(nextStepBtn);
    controlLayout->addWidget(resetBtn);
    controlLayout->addWidget(openGraphBtn);
    controlLayout->addWidget(saveGraphBtn);
    controlLayout->addWidget(stepLabel);
    controlLayout->addStretch();

    mainLayout->addWidget(controlGroup);

    algorithmGroup = new QGroupBox("图算法", this);
    QVBoxLayout *algoLayout = new QVBoxLayout(algorithmGroup);

    QHBoxLayout *startLayout = new QHBoxLayout();
    startLayout->addWidget(new QLabel("起始节点:"));
    startVertexSpin = new QSpinBox();
    startVertexSpin->setRange(0, 19);
    startVertexSpin->setValue(0);
    startLayout->addWidget(startVertexSpin);
    startLayout->addStretch();
    algoLayout->addLayout(startLayout);

    QHBoxLayout *algoBtnLayout = new QHBoxLayout();
    dfsBtn = new QPushButton("深度优先搜索 (DFS)");
    bfsBtn = new QPushButton("广度优先搜索 (BFS)");
    primBtn = new QPushButton("Prim最小生成树");

    connect(dfsBtn, &QPushButton::clicked, this, &MainWindow::onRunDFS);
    connect(bfsBtn, &QPushButton::clicked, this, &MainWindow::onRunBFS);
    connect(primBtn, &QPushButton::clicked, this, &MainWindow::onRunPrim);

    algoBtnLayout->addWidget(dfsBtn);
    algoBtnLayout->addWidget(bfsBtn);
    algoBtnLayout->addWidget(primBtn);
    algoBtnLayout->addStretch();
    algoLayout->addLayout(algoBtnLayout);

    resultTextEdit = new QTextEdit();
    resultTextEdit->setMaximumHeight(100);
    resultTextEdit->setReadOnly(true);
    algoLayout->addWidget(new QLabel("算法结果:"));
    algoLayout->addWidget(resultTextEdit);

    mainLayout->addWidget(algorithmGroup);
    algorithmGroup->setVisible(false);

    graphWidget = new GraphWidget();
    mainLayout->addWidget(graphWidget);

    sortInputGroup = new QGroupBox("排序输入", this);
    QVBoxLayout *sInputLayout = new QVBoxLayout(sortInputGroup);
    QHBoxLayout *lenLayout = new QHBoxLayout();
    lenLayout->addWidget(new QLabel("数组长度:"));
    arrayLenSpin = new QSpinBox();
    arrayLenSpin->setRange(1, 100);
    arrayLenSpin->setValue(5);
    lenLayout->addWidget(arrayLenSpin);
    generateInputsBtn = new QPushButton("生成输入框");
    connect(generateInputsBtn, &QPushButton::clicked, this, &MainWindow::onGenerateArrayInputs);
    lenLayout->addWidget(generateInputsBtn);
    sInputLayout->addLayout(lenLayout);
    arrayInputsContainer = new QWidget(this);
    arrayInputsLayout = new QHBoxLayout(arrayInputsContainer);
    sInputLayout->addWidget(arrayInputsContainer);
    confirmArrayBtn = new QPushButton("确认数组");
    connect(confirmArrayBtn, &QPushButton::clicked, this, &MainWindow::onConfirmArray);
    sInputLayout->addWidget(confirmArrayBtn);
    mainLayout->addWidget(sortInputGroup);

    sortAlgoGroup = new QGroupBox("排序算法", this);
    QHBoxLayout *sAlgoLayout = new QHBoxLayout(sortAlgoGroup);
    insertionBtn = new QPushButton("插入排序");
    selectionBtn = new QPushButton("直接选择排序");
    quicksortBtn = new QPushButton("快速排序");
    insertionBtn->setEnabled(false);
    selectionBtn->setEnabled(false);
    quicksortBtn->setEnabled(false);
    connect(insertionBtn, &QPushButton::clicked, this, &MainWindow::onStartInsertion);
    connect(selectionBtn, &QPushButton::clicked, this, &MainWindow::onStartSelection);
    connect(quicksortBtn, &QPushButton::clicked, this, &MainWindow::onStartQuickSort);
    sAlgoLayout->addWidget(insertionBtn);
    sAlgoLayout->addWidget(selectionBtn);
    sAlgoLayout->addWidget(quicksortBtn);
    sAlgoLayout->addStretch();
    mainLayout->addWidget(sortAlgoGroup);

    sortControlGroup = new QGroupBox("排序控制", this);
    QHBoxLayout *sCtrlLayout = new QHBoxLayout(sortControlGroup);
    sortNextStepBtn = new QPushButton("下一步");
    sortNextStepBtn->setEnabled(false);
    connect(sortNextStepBtn, &QPushButton::clicked, this, &MainWindow::onSortNextStep);
    sortResetBtn = new QPushButton("重置");
    sortResetBtn->setEnabled(false);
    connect(sortResetBtn, &QPushButton::clicked, this, &MainWindow::onSortReset);
    sortStepLabel = new QLabel("步骤: 0/0");
    sCtrlLayout->addWidget(sortNextStepBtn);
    sCtrlLayout->addWidget(sortResetBtn);
    sCtrlLayout->addWidget(sortStepLabel);
    sCtrlLayout->addStretch();
    mainLayout->addWidget(sortControlGroup);

    sortArrayLabel = new QLabel();
    sortArrayLabel->setMinimumHeight(40);
    sortArrayLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(sortArrayLabel);
    sortResultText = new QTextEdit();
    sortResultText->setMaximumHeight(100);
    sortResultText->setReadOnly(true);
    mainLayout->addWidget(sortResultText);

    sortInputGroup->setVisible(false);
    sortAlgoGroup->setVisible(false);
    sortControlGroup->setVisible(false);
    sortArrayLabel->setVisible(false);
    sortResultText->setVisible(false);

    currentSortAlgo = SORT_NONE;
    sortRunning = false;
    sortN = 0;

    QMenu* fileMenu = menuBar()->addMenu("文件");
    QAction* openAction = new QAction("打开图...", this);
    QAction* saveAction = new QAction("保存图...", this);
    fileMenu->addAction(openAction);
    fileMenu->addAction(saveAction);
    connect(openAction, &QAction::triggered, this, &MainWindow::onOpenGraph);
    connect(saveAction, &QAction::triggered, this, &MainWindow::onSaveGraph);

    onGraphTypeChanged();
}

void MainWindow::onGraphTypeChanged()
{
    if (matrixRadio->isChecked()) {
        currentGraphType = ADJACENCY_MATRIX;
        algorithmGroup->setVisible(false);
    } else {
        currentGraphType = ADJACENCY_LIST;
        algorithmGroup->setVisible(true);
    }

    clearGraph();
    resetBtn->setEnabled(false);
    nextStepBtn->setEnabled(false);
    stepLabel->setText("步骤: 0/0");
    resultTextEdit->clear();

    primStarted = false;
    primStep = 0;
    mstVertices.clear();
    mstEdges.clear();
    if (primMST) {
        delete[] primMST;
        primMST = nullptr;
    }
}

void MainWindow::onCreateGraph()
{
    int nodeCount = nodeCountSpin->value();
    QString edgesText = edgesTextEdit->toPlainText();

    allEdges.clear();
    displayedEdges.clear();
    currentStep = 0;

    QStringList lines = edgesText.split('\n', Qt::SkipEmptyParts);
    QRegularExpression re("(\\d+)-(\\d+)-(\\d+)");

    for (const QString &line : lines) {
        QRegularExpressionMatch match = re.match(line.trimmed());
        if (match.hasMatch()) {
            int from = match.captured(1).toInt();
            int to = match.captured(2).toInt();
            int weight = match.captured(3).toInt();

            if (from >= 0 && from < nodeCount && to >= 0 && to < nodeCount) {
                allEdges.push_back(std::make_tuple(from, to, weight));
            } else {
                QMessageBox::warning(this, "输入错误",
                    QString("节点编号超出范围: %1-%2 (有效范围: 0-%3)").arg(from).arg(to).arg(nodeCount-1));
                return;
            }
        } else {
            QMessageBox::warning(this, "输入错误",
                QString("格式错误: %1\n正确格式: 起点-终点-权重").arg(line));
            return;
        }
    }

    clearGraph();

    if (currentGraphType == ADJACENCY_MATRIX) {
        currentGraph = new Graphm(nodeCount);
    } else {
        currentGraph = new Graphl(nodeCount);
        for (const auto& edge : allEdges) {
            int from = std::get<0>(edge);
            int to = std::get<1>(edge);
            int weight = std::get<2>(edge);
            currentGraph->setEdge(from, to, weight);
        }
        displayedEdges = allEdges;
    }

    std::vector<QString> labels;
    for (int i = 0; i < nodeCount; ++i) {
        labels.push_back(QString::number(i));
    }
    currentGraph->setNodeLabels(labels);

    updateGraphDisplay();

    resetBtn->setEnabled(true);
    if (currentGraphType == ADJACENCY_MATRIX) {
        nextStepBtn->setEnabled(true);
        stepLabel->setText(QString("步骤: 0/%1").arg(allEdges.size()));
    } else {
        nextStepBtn->setEnabled(false);
        stepLabel->setText("邻接表模式 - 所有边已显示");
    }

    startVertexSpin->setRange(0, nodeCount - 1);

    QMessageBox::information(this, "成功",
        QString("图创建成功！\n节点数: %1\n边数: %2\n存储结构: %3")
            .arg(nodeCount)
            .arg(allEdges.size())
            .arg(currentGraphType == ADJACENCY_MATRIX ? "邻接矩阵" : "邻接表"));
}

void MainWindow::onNextStep()
{
    if (currentGraphType == ADJACENCY_MATRIX) {
        if (currentStep < allEdges.size()) {
            auto edge = allEdges[currentStep];
            int from = std::get<0>(edge);
            int to = std::get<1>(edge);
            int weight = std::get<2>(edge);

            currentGraph->setEdge(from, to, weight);
            displayedEdges.push_back(edge);
            currentStep++;

            updateGraphDisplay();
            stepLabel->setText(QString("步骤: %1/%2").arg(currentStep).arg(allEdges.size()));

            if (currentStep >= allEdges.size()) {
                nextStepBtn->setEnabled(false);
            }
        }
    } else {
        if (!currentGraph || currentGraphType != ADJACENCY_LIST) {
            return;
        }

        Graphl* graphl = dynamic_cast<Graphl*>(currentGraph);
        if (!graphl) return;

        if (primStarted) {
            if (primStep < graphl->numVertex - 1) {
                if (primMST && primStep >= 0) {
                    Edge currentEdge = primMST[primStep];
                    mstEdges.push_back(currentEdge);
                    if (mstVertices.empty()) {
                        mstVertices.push_back(currentEdge.from);
                    }
                    mstVertices.push_back(currentEdge.to);

                    showMSTResult(QString("Prim算法 - 步骤%1").arg(primStep + 1),
                                 QVector<Edge>::fromStdVector(mstEdges),
                                 graphl->getMSTTotalWeight(primMST, primStep + 1));

                    primStep++;
                    updateGraphDisplay();

                    if (primStep >= graphl->numVertex - 1) {
                        nextStepBtn->setEnabled(false);
                        stepLabel->setText("Prim算法完成");
                    } else {
                        stepLabel->setText(QString("Prim算法步骤: %1/%2").arg(primStep).arg(graphl->numVertex - 1));
                    }
                }
            }
        } else {
            int result = graphl->nextStep();

            if (result >= 0) {
                QVector<int> currentOrder;
                for (int i = 0; i <= result; i++) {
                    currentOrder.push_back(graphl->traversalOrder[i]);
                }

                QString algoName = graphl->isDFS ? "深度优先搜索 (DFS)" : "广度优先搜索 (BFS)";
                showTraversalResult(algoName + QString(" - 步骤%1").arg(currentOrder.size()), currentOrder);
                updateGraphDisplay();
            } else {
                QVector<int> finalOrder;
                for (int node : graphl->traversalOrder) {
                    finalOrder.push_back(node);
                }

                QString algoName = graphl->isDFS ? "深度优先搜索 (DFS)" : "广度优先搜索 (BFS)";
                showTraversalResult(algoName + " - 遍历完成", finalOrder);
                nextStepBtn->setEnabled(false);
            }
        }
    }
}

void MainWindow::onReset()
{
    if (currentGraph) {
        int nodeCount = currentGraph->numVertex;
        clearGraph();

        if (currentGraphType == ADJACENCY_MATRIX) {
            currentGraph = new Graphm(nodeCount);
        } else {
            currentGraph = new Graphl(nodeCount);
            for (const auto& edge : allEdges) {
                int from = std::get<0>(edge);
                int to = std::get<1>(edge);
                int weight = std::get<2>(edge);
                currentGraph->setEdge(from, to, weight);
            }
            displayedEdges = allEdges;
        }

        std::vector<QString> labels;
        for (int i = 0; i < nodeCount; ++i) {
            labels.push_back(QString::number(i));
        }
        currentGraph->setNodeLabels(labels);

        if (currentGraphType == ADJACENCY_MATRIX) {
            displayedEdges.clear();
            currentStep = 0;
            stepLabel->setText(QString("步骤: 0/%1").arg(allEdges.size()));
            nextStepBtn->setEnabled(true);
        } else {
            stepLabel->setText("邻接表模式 - 所有边已显示");
            nextStepBtn->setEnabled(false);
        }

        primStarted = false;
        primStep = 0;
        mstVertices.clear();
        mstEdges.clear();
        if (primMST) {
            delete[] primMST;
            primMST = nullptr;
        }

        resultTextEdit->clear();
        updateGraphDisplay();
    }
}

void MainWindow::onRunDFS()
{
    if (!currentGraph || currentGraphType != ADJACENCY_LIST) {
        return;
    }

    Graphl* graphl = dynamic_cast<Graphl*>(currentGraph);
    if (!graphl) return;

    int startVertex = startVertexSpin->value();

    primStarted = false;
    primStep = 0;
    mstVertices.clear();
    mstEdges.clear();

    graphl->startDFS(startVertex);

    QVector<int> currentOrder;
    if (graphl->currentTraversalIndex >= 0 && graphl->traversalOrder.size() > 0) {
        currentOrder.push_back(graphl->traversalOrder[graphl->currentTraversalIndex]);
    }

    showTraversalResult("深度优先搜索 (DFS) - 步骤1", currentOrder);

    nextStepBtn->setEnabled(true);

    updateGraphDisplay();
}

void MainWindow::onRunBFS()
{
    if (!currentGraph || currentGraphType != ADJACENCY_LIST) {
        return;
    }

    Graphl* graphl = dynamic_cast<Graphl*>(currentGraph);
    if (!graphl) return;

    int startVertex = startVertexSpin->value();

    primStarted = false;
    primStep = 0;
    mstVertices.clear();
    mstEdges.clear();

    graphl->startBFS(startVertex);

    QVector<int> currentOrder;
    if (graphl->currentTraversalIndex >= 0 && graphl->traversalOrder.size() > 0) {
        currentOrder.push_back(graphl->traversalOrder[graphl->currentTraversalIndex]);
    }

    showTraversalResult("广度优先搜索 (BFS) - 步骤1", currentOrder);

    nextStepBtn->setEnabled(true);

    updateGraphDisplay();
}

void MainWindow::onRunPrim()
{
    if (!currentGraph || currentGraphType != ADJACENCY_LIST) {
        return;
    }

    Graphl* graphl = dynamic_cast<Graphl*>(currentGraph);
    if (!graphl) return;

    int startVertex = startVertexSpin->value();

    if (graphl->numEdge < graphl->numVertex - 1) {
        QMessageBox::warning(this, "错误", "图不连通，无法生成最小生成树");
        return;
    }

    graphl->resetTraversal();

    Edge* mst = nullptr;
    graphl->Prim(startVertex, mst);

    if (mst == nullptr) {
        QMessageBox::warning(this, "错误", "图不连通，无法生成最小生成树");
        return;
    }

    primStarted = true;
    primMST = mst;
    primStep = 0;
    mstVertices.clear();
    mstEdges.clear();

    mstVertices.push_back(startVertex);

    showMSTResult("Prim算法 - 开始", QVector<Edge>::fromStdVector(mstEdges), 0);

    nextStepBtn->setEnabled(true);
    stepLabel->setText(QString("Prim算法步骤: 0/%1").arg(graphl->numVertex - 1));

    updateGraphDisplay();
}

void MainWindow::showTraversalResult(const QString& title, const QVector<int>& order)
{
    QString result = title + " 遍历顺序:\n";

    if (order.isEmpty()) {
        result += "暂无遍历数据";
    } else {
        for (int i = 0; i < order.size(); ++i) {
            result += QString::number(order[i]);
            if (i < order.size() - 1) {
                result += " → ";
            }
        }
    }

    resultTextEdit->setText(result);
}

void MainWindow::showMSTResult(const QString& title, const QVector<Edge>& edges, int totalWeight)
{
    QString result = title + "\n";

    if (edges.isEmpty()) {
        result += "尚未添加任何边到最小生成树";
    } else {
        result += "当前最小生成树边:\n";
        for (int i = 0; i < edges.size(); ++i) {
            const Edge& edge = edges[i];
            result += QString("边 %1 - %2 (权重: %3)").arg(edge.from).arg(edge.to).arg(edge.weight);
            if (i < edges.size() - 1) {
                result += "\n";
            }
        }
        result += QString("\n当前总权重: %1").arg(totalWeight);
    }

    resultTextEdit->setText(result);
}

void MainWindow::updateGraphDisplay()
{
    if (currentGraph) {
        graphWidget->setGraph(currentGraph);
    }
}

void MainWindow::onSaveGraph()
{
    if (!currentGraph) return;
    QString path = QFileDialog::getSaveFileName(this, "保存图", "", "Graph (*.json)");
    if (path.isEmpty()) return;
    QJsonObject obj;
    obj["version"] = 1;
    obj["graphType"] = (currentGraphType == ADJACENCY_MATRIX ? "adjacency_matrix" : "adjacency_list");
    QJsonArray nodes;
    auto labels = currentGraph->getNodeLabels();
    auto positions = currentGraph->getNodePositions();
    int n = currentGraph->numVertex;
    for (int i = 0; i < n; ++i) {
        QJsonObject o;
        o["id"] = i;
        o["label"] = (i < labels.size() ? labels[i] : QString::number(i));
        if (i < positions.size()) { o["x"] = positions[i].x(); o["y"] = positions[i].y(); }
        nodes.append(o);
    }
    obj["nodes"] = nodes;
    QJsonArray edges;
    const auto& src = (currentGraphType == ADJACENCY_MATRIX ? displayedEdges : allEdges);
    for (const auto& e : src) {
        QJsonObject eo;
        eo["from"] = std::get<0>(e);
        eo["to"] = std::get<1>(e);
        eo["weight"] = std::get<2>(e);
        edges.append(eo);
    }
    obj["edges"] = edges;
    QSaveFile file(path);
    if (!file.open(QIODevice::WriteOnly)) return;
    QJsonDocument doc(obj);
    file.write(doc.toJson(QJsonDocument::Indented));
    file.commit();
}

void MainWindow::onOpenGraph()
{
    QString path = QFileDialog::getOpenFileName(this, "打开图", "", "Graph (*.json)");
    if (path.isEmpty()) return;
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) return;
    QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isObject()) return;
    QJsonObject obj = doc.object();
    QString type = obj.value("graphType").toString();
    QJsonArray nodes = obj.value("nodes").toArray();
    QJsonArray edges = obj.value("edges").toArray();
    int n = nodes.size();
    if (n <= 0) return;
    if (type == "adjacency_matrix") {
        currentGraphType = ADJACENCY_MATRIX;
    } else if (type == "adjacency_list") {
        currentGraphType = ADJACENCY_LIST;
    }
    clearGraph();
    if (currentGraphType == ADJACENCY_MATRIX) {
        currentGraph = new Graphm(n);
    } else {
        currentGraph = new Graphl(n);
    }
    std::vector<QString> labels; labels.resize(n);
    std::vector<QPoint> positions; positions.resize(n);
    for (int i = 0; i < nodes.size(); ++i) {
        QJsonObject o = nodes.at(i).toObject();
        int id = o.value("id").toInt(i);
        if (id >= 0 && id < n) {
            labels[id] = o.value("label").toString(QString::number(id));
            if (o.contains("x") && o.contains("y")) {
                positions[id] = QPoint(o.value("x").toInt(), o.value("y").toInt());
            }
        }
    }
    currentGraph->setNodeLabels(labels);
    allEdges.clear();
    displayedEdges.clear();
    currentStep = 0;
    for (int i = 0; i < edges.size(); ++i) {
        QJsonObject eo = edges.at(i).toObject();
        int from = eo.value("from").toInt();
        int to = eo.value("to").toInt();
        int w = eo.value("weight").toInt();
        allEdges.push_back(std::make_tuple(from, to, w));
        if (currentGraphType == ADJACENCY_LIST) {
            currentGraph->setEdge(from, to, w);
        }
    }
    if (currentGraphType == ADJACENCY_MATRIX) {
        stepLabel->setText(QString("步骤: 0/%1").arg(allEdges.size()));
        nextStepBtn->setEnabled(true);
    } else {
        stepLabel->setText("邻接表模式 - 所有边已显示");
        nextStepBtn->setEnabled(false);
        displayedEdges = allEdges;
    }
    startVertexSpin->setRange(0, n - 1);
    graphWidget->setGraph(currentGraph);
    if (!positions.empty()) {
        currentGraph->nodePositions = positions;
        graphWidget->update();
    }
    primStarted = false;
    primStep = 0;
    mstVertices.clear();
    mstEdges.clear();
    if (primMST) { delete[] primMST; primMST = nullptr; }
    resultTextEdit->clear();
    matrixRadio->blockSignals(true);
    listRadio->blockSignals(true);
    if (currentGraphType == ADJACENCY_MATRIX) {
        matrixRadio->setChecked(true);
        listRadio->setChecked(false);
    } else {
        matrixRadio->setChecked(false);
        listRadio->setChecked(true);
    }
    matrixRadio->blockSignals(false);
    listRadio->blockSignals(false);
    onSelectGraphMode();
    resetBtn->setEnabled(true);
}

void MainWindow::clearGraph()
{
    if (currentGraph) {
        delete currentGraph;
        currentGraph = nullptr;
    }
}

void MainWindow::onSelectGraphMode()
{
    typeGroup->setVisible(true);
    inputGroup->setVisible(true);
    controlGroup->setVisible(true);
    algorithmGroup->setVisible(currentGraphType == ADJACENCY_LIST);
    graphWidget->setVisible(true);

    sortInputGroup->setVisible(false);
    sortAlgoGroup->setVisible(false);
    sortControlGroup->setVisible(false);
    sortArrayLabel->setVisible(false);
    sortResultText->setVisible(false);

    setWindowTitle("图可视化 - 邻接矩阵/邻接表");
}

void MainWindow::onSelectSortMode()
{
    typeGroup->setVisible(false);
    inputGroup->setVisible(false);
    controlGroup->setVisible(false);
    algorithmGroup->setVisible(false);
    graphWidget->setVisible(false);

    sortInputGroup->setVisible(true);
    sortAlgoGroup->setVisible(true);
    sortControlGroup->setVisible(true);
    sortArrayLabel->setVisible(true);
    sortResultText->setVisible(true);

    setWindowTitle("排序演示");
}

void MainWindow::onGenerateArrayInputs()
{
    for (QLineEdit* e : arrayEditFields) {
        e->deleteLater();
    }
    arrayEditFields.clear();
    while (QLayoutItem* item = arrayInputsLayout->takeAt(0)) {
        if (item->widget()) item->widget()->deleteLater();
        delete item;
    }

    int n = arrayLenSpin->value();
    for (int i = 0; i < n; ++i) {
        QLineEdit* edit = new QLineEdit();
        edit->setPlaceholderText(QString::number(i));
        edit->setMaximumWidth(60);
        arrayEditFields.push_back(edit);
        arrayInputsLayout->addWidget(edit);
    }
}

void MainWindow::onConfirmArray()
{
    int n = arrayEditFields.size();
    QVector<int> arr;
    for (int i = 0; i < n; ++i) {
        bool ok = false;
        int v = arrayEditFields[i]->text().toInt(&ok);
        if (!ok) {
            QMessageBox::warning(this, "输入错误", "请在所有输入框中填写整数");
            return;
        }
        arr.push_back(v);
    }
    sortArray = arr;
    sortN = n;
    sortRunning = false;
    currentSortAlgo = SORT_NONE;
    sortNextStepBtn->setEnabled(false);
    sortResetBtn->setEnabled(true);
    insertionBtn->setEnabled(true);
    selectionBtn->setEnabled(true);
    quicksortBtn->setEnabled(true);
    updateSortDisplay("数组已确认");
}

void MainWindow::onStartInsertion()
{
    if (sortN <= 0) return;
    currentSortAlgo = INSERTION;
    ins_i = 1;
    ins_j = 0;
    ins_temp = sortArray[ins_i];
    ins_moving = true;
    ins_highlightIndex = -1;
    sortRunning = true;
    sortNextStepBtn->setEnabled(true);
    sortStepLabel->setText("插入排序进行中");
    updateSortDisplay("开始插入排序");
}

void MainWindow::onStartSelection()
{
    if (sortN <= 0) return;
    currentSortAlgo = SELECTION;
    sel_i = 0;
    sel_j = sel_i + 1;
    sel_minIndex = sel_i;
    sel_swapping = false;
    sortRunning = true;
    sortNextStepBtn->setEnabled(true);
    sortStepLabel->setText("选择排序进行中");
    updateSortDisplay("开始选择排序");
}

void MainWindow::onStartQuickSort()
{
    if (sortN <= 0) return;
    currentSortAlgo = QUICK;
    quickStack.clear();
    QuickFrame f; f.left = 0; f.right = sortN - 1; f.i = f.left; f.j = f.left; f.pivotIndex = f.right; f.pivotValue = sortArray[f.pivotIndex]; f.placingPivot = false;
    quickStack.push_back(f);
    sortRunning = true;
    sortNextStepBtn->setEnabled(true);
    sortStepLabel->setText("快速排序进行中");
    updateSortDisplay("开始快速排序");
}

void MainWindow::onSortNextStep()
{
    if (!sortRunning) return;
    if (currentSortAlgo == INSERTION) {
        if (ins_i >= sortN) { sortRunning = false; sortNextStepBtn->setEnabled(false); sortStepLabel->setText("插入排序完成"); updateSortDisplay("完成"); return; }
        if (ins_moving) {
            ins_j = ins_i - 1;
            ins_temp = sortArray[ins_i];
            ins_moving = false;
        }
        if (ins_j >= 0 && ins_temp < sortArray[ins_j]) {
            ins_highlightIndex = ins_j + 1;
            sortArray[ins_j + 1] = sortArray[ins_j];
            --ins_j;
            updateSortDisplay("移动元素");
            return;
        } else {
            sortArray[ins_j + 1] = ins_temp;
            ins_highlightIndex = -1;
            ++ins_i;
            if (ins_i < sortN) { ins_moving = true; }
            updateSortDisplay("插入完成");
            return;
        }
    } else if (currentSortAlgo == SELECTION) {
        if (sel_i >= sortN - 1) { sortRunning = false; sortNextStepBtn->setEnabled(false); sortStepLabel->setText("选择排序完成"); updateSortDisplay("完成"); return; }
        if (!sel_swapping) {
            if (sel_j < sortN) {
                if (sortArray[sel_j] < sortArray[sel_minIndex]) sel_minIndex = sel_j;
                ++sel_j;
                updateSortDisplay("比较更新最小值");
                return;
            } else {
                sel_swapping = true;
            }
        }
        if (sel_swapping) {
            if (sel_minIndex != sel_i) {
                int tmp = sortArray[sel_i]; sortArray[sel_i] = sortArray[sel_minIndex]; sortArray[sel_minIndex] = tmp;
            }
            ++sel_i; sel_j = sel_i + 1; sel_minIndex = sel_i; sel_swapping = false;
            updateSortDisplay("交换完成");
            return;
        }
    } else if (currentSortAlgo == QUICK) {
        if (quickStack.isEmpty()) { sortRunning = false; sortNextStepBtn->setEnabled(false); sortStepLabel->setText("快速排序完成"); updateSortDisplay("完成"); return; }
        QuickFrame &f = quickStack.last();
        if (f.left >= f.right) { quickStack.removeLast(); updateSortDisplay("子区间完成"); return; }
        if (!f.placingPivot) {
            if (f.j < f.right) {
                if (sortArray[f.j] < f.pivotValue) { int t = sortArray[f.i]; sortArray[f.i] = sortArray[f.j]; sortArray[f.j] = t; ++f.i; ++f.j; updateSortDisplay("交换以分区"); return; }
                ++f.j; updateSortDisplay("移动指针"); return;
            } else {
                f.placingPivot = true;
                updateSortDisplay("准备放置枢轴");
                return;
            }
        } else {
            int t = sortArray[f.i]; sortArray[f.i] = sortArray[f.right]; sortArray[f.right] = t;
            int pivotPos = f.i;
            int leftBound = f.left;
            int rightBound = f.right;
            quickStack.removeLast();
            if (leftBound < pivotPos - 1) { QuickFrame leftF; leftF.left = leftBound; leftF.right = pivotPos - 1; leftF.i = leftF.left; leftF.j = leftF.left; leftF.pivotIndex = leftF.right; leftF.pivotValue = sortArray[leftF.pivotIndex]; leftF.placingPivot = false; quickStack.push_back(leftF); }
            if (pivotPos + 1 < rightBound) { QuickFrame rightF; rightF.left = pivotPos + 1; rightF.right = rightBound; rightF.i = rightF.left; rightF.j = rightF.left; rightF.pivotIndex = rightF.right; rightF.pivotValue = sortArray[rightF.pivotIndex]; rightF.placingPivot = false; quickStack.push_back(rightF); }
            updateSortDisplay("枢轴已放置");
            return;
        }
    }
}

void MainWindow::onSortReset()
{
    sortArray.clear();
    sortN = 0;
    sortRunning = false;
    currentSortAlgo = SORT_NONE;
    ins_i = 1; ins_j = 0; ins_temp = 0; ins_moving = true; ins_highlightIndex = -1;
    sel_i = 0; sel_j = 1; sel_minIndex = 0; sel_swapping = false;
    quickStack.clear();
    sortNextStepBtn->setEnabled(false);
    sortStepLabel->setText("步骤: 0/0");
    sortArrayLabel->setText("");
    sortResultText->clear();
}

void MainWindow::updateSortDisplay(const QString& status)
{
    QString html;
    for (int idx = 0; idx < sortArray.size(); ++idx) {
        QString color;
        if (currentSortAlgo == INSERTION) {
            if (ins_highlightIndex >= 0 && idx == ins_highlightIndex) color = "red";
        } else if (currentSortAlgo == SELECTION) {
            if (idx == sel_i || idx == sel_j || idx == sel_minIndex) color = "red";
        } else if (currentSortAlgo == QUICK && !quickStack.isEmpty()) {
            const QuickFrame &f = quickStack.last();
            if (f.placingPivot) {
                if (idx == f.right) color = "red";
            } else {
                if (idx == f.i) color = "blue";
                else if (idx == f.j) color = "green";
            }
        }
        if (!color.isEmpty()) html += QString("<span style='color:%1;font-weight:bold'>%2</span>").arg(color).arg(sortArray[idx]);
        else html += QString::number(sortArray[idx]);
        if (idx < sortArray.size() - 1) html += "  ";
    }
    sortArrayLabel->setText(html);
    sortResultText->setText(status);
}
