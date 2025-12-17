#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QPushButton>
#include <QLineEdit>
#include <QTextEdit>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QSpinBox>
#include <QComboBox>
#include <QRadioButton>
#include <QButtonGroup>
#include "graphm.h"
#include "graphl.h"
#include "graphwidget.h"

enum GraphType {
    ADJACENCY_MATRIX,
    ADJACENCY_LIST
};

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    void onGraphTypeChanged();
    void onCreateGraph();
    void onNextStep();
    void onReset();
    void onRunDFS();
    void onRunBFS();
    void onRunPrim();
    void onSelectGraphMode();
    void onSelectSortMode();
    void onGenerateArrayInputs();
    void onConfirmArray();
    void onStartInsertion();
    void onStartSelection();
    void onStartQuickSort();
    void onSortNextStep();
    void onSortReset();
    void updateSortDisplay(const QString& status);
    void onOpenGraph();
    void onSaveGraph();

private:
    void setupUI();
    void updateGraphDisplay();
    void clearGraph();
    void showTraversalResult(const QString& title, const QVector<int>& order);
    void showMSTResult(const QString& title, const QVector<Edge>& mstEdges, int totalWeight);

    Graph* currentGraph;
    GraphWidget* graphWidget;

    QWidget *centralWidget;
    QVBoxLayout *mainLayout;

    QGroupBox *typeGroup;
    QRadioButton *matrixRadio;
    QRadioButton *listRadio;

    QGroupBox *inputGroup;
    QSpinBox *nodeCountSpin;
    QTextEdit *edgesTextEdit;
    QPushButton *createGraphBtn;

    QGroupBox *controlGroup;
    QPushButton *nextStepBtn;
    QPushButton *resetBtn;
    QPushButton *openGraphBtn;
    QPushButton *saveGraphBtn;
    QLabel *stepLabel;

    QGroupBox *algorithmGroup;
    QSpinBox *startVertexSpin;
    QPushButton *dfsBtn;
    QPushButton *bfsBtn;
    QPushButton *primBtn;
    QTextEdit *resultTextEdit;

    QGroupBox *modeGroup;
    QPushButton *graphModeBtn;
    QPushButton *sortModeBtn;

    QGroupBox *sortInputGroup;
    QSpinBox *arrayLenSpin;
    QPushButton *generateInputsBtn;
    QWidget *arrayInputsContainer;
    QHBoxLayout *arrayInputsLayout;
    QPushButton *confirmArrayBtn;
    QVector<QLineEdit*> arrayEditFields;

    QGroupBox *sortAlgoGroup;
    QPushButton *insertionBtn;
    QPushButton *selectionBtn;
    QPushButton *quicksortBtn;

    QGroupBox *sortControlGroup;
    QPushButton *sortNextStepBtn;
    QPushButton *sortResetBtn;
    QLabel *sortStepLabel;

    QLabel *sortArrayLabel;
    QTextEdit *sortResultText;

    GraphType currentGraphType;
    int currentStep;
    std::vector<std::tuple<int, int, int>> allEdges;
    std::vector<std::tuple<int, int, int>> displayedEdges;

    bool primStarted;
    Edge* primMST;
    int primStep;
    std::vector<int> mstVertices;
    std::vector<Edge> mstEdges;

    enum SortAlgo { SORT_NONE, INSERTION, SELECTION, QUICK };
    SortAlgo currentSortAlgo;
    QVector<int> sortArray;
    int sortN;
    bool sortRunning;

    int ins_i;
    int ins_j;
    int ins_temp;
    bool ins_moving;
    int ins_highlightIndex;

    int sel_i;
    int sel_j;
    int sel_minIndex;
    bool sel_swapping;

    struct QuickFrame { int left; int right; int i; int j; int pivotIndex; int pivotValue; bool placingPivot; };
    QVector<QuickFrame> quickStack;

public:
    const std::vector<int>& getMSTVertices() const { return mstVertices; }
    const std::vector<Edge>& getMSTEdges() const { return mstEdges; }
    bool isPrimStarted() const { return primStarted; }
};

#endif // MAINWINDOW_H
