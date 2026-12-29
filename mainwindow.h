#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include "logicgate.h"

class QComboBox;
class QCheckBox;
class QLabel;
class QTableWidget;

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

private slots:
    void updateOutput();
    void showTruthTable();
    void saveSetup();
    void loadSetup();

private:
    LogicGate::Type selectedGate() const;
    QComboBox *gateBox;
    QCheckBox *inputA;
    QCheckBox *inputB;
    QLabel *outputValue;
    QLabel *equationLabel;
    QLabel *statusLabel;
    QTableWidget *truthTable;
};

#endif
