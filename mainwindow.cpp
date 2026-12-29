#include "mainwindow.h"

#include <QComboBox>
#include <QCheckBox>
#include <QLabel>
#include <QPushButton>
#include <QTableWidget>
#include <QHeaderView>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGridLayout>
#include <QGroupBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QJsonDocument>
#include <QJsonObject>
#include <QFile>
#include <QStatusBar>
#include <QStyle>
#include <QFrame>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    setWindowTitle("DIGI-LOGIC | Digital Logic Simulator");
    resize(1050, 720);
    setMinimumSize(850, 600);

    auto *central = new QWidget(this);
    auto *root = new QVBoxLayout(central);
    root->setContentsMargins(28, 24, 28, 22);
    root->setSpacing(18);

    auto *header = new QHBoxLayout;
    auto *brand = new QVBoxLayout;
    auto *title = new QLabel("DIGI-LOGIC");
    title->setObjectName("title");
    auto *subtitle = new QLabel("DIGITAL CIRCUIT PLAYGROUND  /  LOGIC GATE SIMULATOR");
    subtitle->setObjectName("subtitle");
    brand->addWidget(title);
    brand->addWidget(subtitle);
    header->addLayout(brand);
    header->addStretch();
    auto *saveButton = new QPushButton("Save setup");
    auto *loadButton = new QPushButton("Load setup");
    saveButton->setObjectName("secondaryButton");
    loadButton->setObjectName("secondaryButton");
    header->addWidget(loadButton);
    header->addWidget(saveButton);
    root->addLayout(header);

    auto *mainRow = new QHBoxLayout;
    mainRow->setSpacing(18);

    auto *controls = new QGroupBox("CIRCUIT CONTROLS");
    controls->setMinimumWidth(310);
    auto *controlLayout = new QVBoxLayout(controls);
    controlLayout->setSpacing(15);

    auto *gateLabel = new QLabel("SELECT LOGIC GATE");
    gateLabel->setObjectName("fieldLabel");
    gateBox = new QComboBox;
    gateBox->addItems({"AND", "OR", "NOT", "NAND", "NOR", "XOR", "XNOR"});
    controlLayout->addWidget(gateLabel);
    controlLayout->addWidget(gateBox);

    auto *inputGroup = new QGroupBox("INPUT SIGNALS");
    auto *inputLayout = new QVBoxLayout(inputGroup);
    inputA = new QCheckBox("INPUT A     (0 / 1)");
    inputB = new QCheckBox("INPUT B     (0 / 1)");
    inputA->setObjectName("inputSwitch");
    inputB->setObjectName("inputSwitch");
    inputLayout->addWidget(inputA);
    inputLayout->addWidget(inputB);
    controlLayout->addWidget(inputGroup);

    equationLabel = new QLabel("A · B");
    equationLabel->setObjectName("equation");
    equationLabel->setAlignment(Qt::AlignCenter);
    controlLayout->addWidget(equationLabel);

    auto *simulateButton = new QPushButton("RUN SIMULATION  →");
    simulateButton->setObjectName("primaryButton");
    controlLayout->addWidget(simulateButton);
    auto *truthButton = new QPushButton("Generate truth table");
    truthButton->setObjectName("secondaryButton");
    controlLayout->addWidget(truthButton);
    controlLayout->addStretch();
    auto *hint = new QLabel("TIP\nToggle the input switches and run the simulation to see the output change.");
    hint->setObjectName("hint");
    hint->setWordWrap(true);
    controlLayout->addWidget(hint);

    auto *resultPanel = new QGroupBox("LIVE OUTPUT");
    auto *resultLayout = new QVBoxLayout(resultPanel);
    resultLayout->setAlignment(Qt::AlignCenter);
    auto *outCaption = new QLabel("OUTPUT Y");
    outCaption->setObjectName("fieldLabel");
    outCaption->setAlignment(Qt::AlignCenter);
    outputValue = new QLabel("0");
    outputValue->setObjectName("outputValue");
    outputValue->setAlignment(Qt::AlignCenter);
    auto *ledCaption = new QLabel("●  LOW STATE");
    ledCaption->setObjectName("ledLow");
    ledCaption->setAlignment(Qt::AlignCenter);
    resultLayout->addStretch();
    resultLayout->addWidget(outCaption);
    resultLayout->addWidget(outputValue);
    resultLayout->addWidget(ledCaption);
    resultLayout->addStretch();
    statusLabel = ledCaption;

    auto *right = new QVBoxLayout;
    right->setSpacing(18);
    right->addWidget(resultPanel, 2);
    auto *tableGroup = new QGroupBox("TRUTH TABLE");
    auto *tableLayout = new QVBoxLayout(tableGroup);
    truthTable = new QTableWidget(0, 3);
    truthTable->setHorizontalHeaderLabels({"INPUT A", "INPUT B", "OUTPUT Y"});
    truthTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    truthTable->verticalHeader()->setVisible(false);
    truthTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    truthTable->setSelectionMode(QAbstractItemView::NoSelection);
    truthTable->setAlternatingRowColors(true);
    tableLayout->addWidget(truthTable);
    right->addWidget(tableGroup, 3);

    mainRow->addWidget(controls, 1);
    mainRow->addLayout(right, 2);
    root->addLayout(mainRow, 1);

    auto *footer = new QLabel("C++17  •  QT 6  •  DIGITAL ELECTRONICS LEARNING TOOL");
    footer->setObjectName("footer");
    root->addWidget(footer);
    setCentralWidget(central);

    setStyleSheet(R"(
        QMainWindow, QWidget { background: #101827; color: #e8eef8; font-family: 'Segoe UI'; font-size: 13px; }
        QLabel#title { color: #f5f8ff; font-size: 30px; font-weight: 800; letter-spacing: 2px; }
        QLabel#subtitle, QLabel#footer { color: #8292aa; font-size: 10px; letter-spacing: 1.4px; }
        QGroupBox { border: 1px solid #2b3a50; border-radius: 14px; margin-top: 12px; padding: 18px 14px 14px 14px; font-weight: 700; color: #a9b9d0; letter-spacing: 1px; }
        QGroupBox::title { subcontrol-origin: margin; left: 14px; padding: 0 7px; }
        QComboBox { background: #1b2940; border: 1px solid #354963; border-radius: 8px; padding: 11px; color: white; }
        QComboBox QAbstractItemView { background: #1b2940; selection-background-color: #2563eb; }
        QCheckBox { background: #1b2940; border: 1px solid #354963; border-radius: 8px; padding: 14px; spacing: 12px; font-weight: 600; }
        QCheckBox::indicator { width: 19px; height: 19px; }
        QPushButton { border-radius: 8px; padding: 11px 15px; font-weight: 700; }
        QPushButton#primaryButton { background: #2563eb; color: white; border: none; padding: 15px; }
        QPushButton#primaryButton:hover { background: #3978f5; }
        QPushButton#secondaryButton { background: #1b2940; color: #c9d7eb; border: 1px solid #354963; }
        QPushButton#secondaryButton:hover { background: #263954; }
        QLabel#fieldLabel { color: #8292aa; font-size: 10px; font-weight: 700; letter-spacing: 1.4px; }
        QLabel#equation { color: #67b7ff; background: #172941; border: 1px dashed #355c83; border-radius: 10px; padding: 15px; font-size: 22px; font-weight: 700; }
        QLabel#outputValue { color: #6ee7b7; font-size: 76px; font-weight: 800; }
        QLabel#ledLow { color: #94a3b8; font-weight: 700; }
        QLabel#ledHigh { color: #6ee7b7; font-weight: 700; }
        QLabel#hint { color: #8292aa; background: #172235; border-radius: 8px; padding: 13px; }
        QTableWidget { background: #131f31; alternate-background-color: #19283d; border: 1px solid #2b3a50; border-radius: 8px; gridline-color: #2b3a50; }
        QHeaderView::section { background: #1b2940; color: #91a7c5; border: none; padding: 9px; font-size: 10px; font-weight: 700; }
    )");

    connect(simulateButton, &QPushButton::clicked, this, &MainWindow::updateOutput);
    connect(truthButton, &QPushButton::clicked, this, &MainWindow::showTruthTable);
    connect(gateBox, &QComboBox::currentTextChanged, this, [this] { updateOutput(); showTruthTable(); });
    connect(inputA, &QCheckBox::toggled, this, &MainWindow::updateOutput);
    connect(inputB, &QCheckBox::toggled, this, &MainWindow::updateOutput);
    connect(saveButton, &QPushButton::clicked, this, &MainWindow::saveSetup);
    connect(loadButton, &QPushButton::clicked, this, &MainWindow::loadSetup);
    updateOutput();
    showTruthTable();
}

LogicGate::Type MainWindow::selectedGate() const {
    const QString gate = gateBox->currentText();
    if (gate == "OR") return LogicGate::Type::OR;
    if (gate == "NOT") return LogicGate::Type::NOT;
    if (gate == "NAND") return LogicGate::Type::NAND;
    if (gate == "NOR") return LogicGate::Type::NOR;
    if (gate == "XOR") return LogicGate::Type::XOR;
    if (gate == "XNOR") return LogicGate::Type::XNOR;
    return LogicGate::Type::AND;
}

void MainWindow::updateOutput() {
    const auto gate = selectedGate();
    const bool a = inputA->isChecked();
    const bool b = inputB->isChecked();
    const bool result = LogicGate::evaluate(gate, a, b);
    outputValue->setText(result ? "1" : "0");
    equationLabel->setText(LogicGate::symbol(gate));
    statusLabel->setText(result ? "●  HIGH STATE" : "●  LOW STATE");
    statusLabel->setObjectName(result ? "ledHigh" : "ledLow");
    statusLabel->style()->unpolish(statusLabel);
    statusLabel->style()->polish(statusLabel);
}

void MainWindow::showTruthTable() {
    const auto gate = selectedGate();
    const int rows = gate == LogicGate::Type::NOT ? 2 : 4;
    truthTable->setRowCount(rows);
    for (int i = 0; i < rows; ++i) {
        const bool a = gate == LogicGate::Type::NOT ? (i != 0) : ((i & 2) != 0);
        const bool b = (i & 1) != 0;
        truthTable->setItem(i, 0, new QTableWidgetItem(gate == LogicGate::Type::NOT ? QString::number(i) : (a ? "1" : "0")));
        truthTable->setItem(i, 1, new QTableWidgetItem(gate == LogicGate::Type::NOT ? "—" : (b ? "1" : "0")));
        truthTable->setItem(i, 2, new QTableWidgetItem(LogicGate::evaluate(gate, a, b) ? "1" : "0"));
    }
}

void MainWindow::saveSetup() {
    const QString path = QFileDialog::getSaveFileName(this, "Save circuit setup", "digi-logic-setup.json", "JSON Files (*.json)");
    if (path.isEmpty()) return;
    QJsonObject object;
    object["gate"] = gateBox->currentText();
    object["inputA"] = inputA->isChecked();
    object["inputB"] = inputB->isChecked();
    QFile file(path);
    if (!file.open(QIODevice::WriteOnly) || file.write(QJsonDocument(object).toJson(QJsonDocument::Indented)) < 0) {
        QMessageBox::warning(this, "Save failed", "Could not save the setup file.");
        return;
    }
    statusBar()->showMessage("Setup saved successfully", 3000);
}

void MainWindow::loadSetup() {
    const QString path = QFileDialog::getOpenFileName(this, "Load circuit setup", QString(), "JSON Files (*.json)");
    if (path.isEmpty()) return;
    QFile file(path);
    if (!file.open(QIODevice::ReadOnly)) {
        QMessageBox::warning(this, "Load failed", "Could not open the setup file.");
        return;
    }
    const QJsonDocument doc = QJsonDocument::fromJson(file.readAll());
    if (!doc.isObject()) {
        QMessageBox::warning(this, "Invalid file", "The selected file is not a valid DIGI-LOGIC setup.");
        return;
    }
    const QJsonObject object = doc.object();
    const int index = gateBox->findText(object.value("gate").toString());
    if (index >= 0) gateBox->setCurrentIndex(index);
    inputA->setChecked(object.value("inputA").toBool());
    inputB->setChecked(object.value("inputB").toBool());
    updateOutput();
    statusBar()->showMessage("Setup loaded successfully", 3000);
}
