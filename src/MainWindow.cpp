#include "MainWindow.h"

#include <QFrame>
#include <QHBoxLayout>
#include <QLabel>
#include <QPixmap>
#include <QPushButton>
#include <QSlider>
#include <QStyle>
#include <QVBoxLayout>

#include "InspectionController.h"

namespace {

const char *kStyle = R"(
QMainWindow { background: #11151b; }
QLabel { color: #e6eaf0; font-size: 15px; }
QLabel#title { font-size: 20px; font-weight: bold; }
QLabel#muted { color: #98a3b3; }
QLabel#video { background: #000000; border-radius: 12px; color: #98a3b3; }
QLabel#error { background: #4a1d1f; color: #ffc9c7; border-radius: 8px; padding: 10px; }
QLabel#status { background: #2a323d; border-radius: 14px; padding: 5px 16px; font-weight: bold; }
QLabel#status[state="running"] { background: #1b7f3b; }
QLabel#status[state="error"] { background: #b3261e; }

QFrame#card { background: #1b212a; border-radius: 12px; }
QFrame#passCard { background: #153324; border: 1px solid #2f9e58; border-radius: 12px; }
QFrame#failCard { background: #3a1b1d; border: 1px solid #d9544d; border-radius: 12px; }
QLabel#passText { color: #6fdc96; font-size: 22px; font-weight: bold; }
QLabel#failText { color: #ff9a94; font-size: 22px; font-weight: bold; }
QLabel#count { color: white; font-size: 52px; font-weight: bold; }

QPushButton { background: #2a323d; color: #e6eaf0; border: none; border-radius: 8px; padding: 10px 12px; font-size: 14px; }
QPushButton:hover { background: #36404d; }
QPushButton:disabled { color: #697483; background: #20262f; }
QPushButton#startStop { background: #2f6fed; color: white; font-size: 20px; font-weight: bold; min-height: 40px; }
QPushButton#startStop:hover { background: #4680f2; }
QPushButton#startStop[running="true"] { background: #3a4452; }
QPushButton#startStop:disabled { background: #20262f; color: #697483; }

QSlider { min-height: 32px; }
QSlider::groove:horizontal { height: 6px; background: #36404d; border-radius: 3px; }
QSlider::sub-page:horizontal { background: #2f6fed; border-radius: 3px; }
QSlider::handle:horizontal { width: 24px; height: 24px; margin: -9px 0; border-radius: 12px; background: white; }
)";

QLabel *makeLabel(const char *name, const QString &text = {}) {
    auto *label = new QLabel(text);
    label->setObjectName(name);
    return label;
}

// Symbol and word as well as colour, so the result does not depend on telling red from green.
QFrame *makeCountCard(const char *name, const char *textName, const QString &text, QLabel *count) {
    auto *card = new QFrame;
    card->setObjectName(name);
    auto *layout = new QHBoxLayout(card);
    layout->setContentsMargins(20, 10, 20, 10);
    layout->addWidget(makeLabel(textName, text));
    layout->addStretch();
    layout->addWidget(count);
    return card;
}

// Style sheet rules that depend on a property are only re-evaluated on request.
void setStyleProperty(QWidget *widget, const char *name, const QVariant &value) {
    widget->setProperty(name, value);
    widget->style()->unpolish(widget);
    widget->style()->polish(widget);
}

}  // namespace

MainWindow::MainWindow(InspectionController &controller, QWidget *parent)
    : QMainWindow(parent), controller_(controller) {
    setWindowTitle("QtVisionInspector");
    setStyleSheet(kStyle);
    setMinimumSize(1000, 560);
    resize(1000, 600);

    status_ = makeLabel("status");
    fps_ = makeLabel("muted");
    auto *header = new QHBoxLayout;
    header->setSpacing(14);
    header->addWidget(makeLabel("title", "QtVisionInspector"));
    header->addWidget(status_);
    header->addWidget(fps_);
    header->addStretch();

    error_ = makeLabel("error");
    error_->setWordWrap(true);

    video_ = makeLabel("video", "No video");
    video_->setAlignment(Qt::AlignCenter);
    video_->setMinimumSize(640, 360);

    pass_ = makeLabel("count");
    fail_ = makeLabel("count");

    startStop_ = new QPushButton;
    startStop_->setObjectName("startStop");

    sensitivityValue_ = makeLabel("title");
    sensitivity_ = new QSlider(Qt::Horizontal);
    sensitivity_->setRange(0, 100);
    sensitivity_->setToolTip("Higher finds fainter browning, but may reject good fruit");
    saveDefault_ = new QPushButton("Set as default");
    reset_ = new QPushButton;

    auto *card = new QFrame;
    card->setObjectName("card");
    auto *cardLayout = new QVBoxLayout(card);
    cardLayout->setContentsMargins(16, 14, 16, 14);
    auto *sensitivityRow = new QHBoxLayout;
    sensitivityRow->addWidget(makeLabel("muted", "Sensitivity"));
    sensitivityRow->addStretch();
    sensitivityRow->addWidget(sensitivityValue_);
    auto *buttonRow = new QHBoxLayout;
    buttonRow->addWidget(saveDefault_);
    buttonRow->addWidget(reset_);
    cardLayout->addLayout(sensitivityRow);
    cardLayout->addWidget(sensitivity_);
    cardLayout->addLayout(buttonRow);

    auto *panel = new QWidget;
    panel->setFixedWidth(300);
    auto *side = new QVBoxLayout(panel);
    side->setContentsMargins(0, 0, 0, 0);
    side->setSpacing(12);
    side->addWidget(makeCountCard("passCard", "passText", "✓ PASS", pass_));
    side->addWidget(makeCountCard("failCard", "failText", "✗ FAIL", fail_));
    side->addWidget(startStop_);
    side->addStretch();
    side->addWidget(card);

    auto *body = new QHBoxLayout;
    body->setSpacing(16);
    body->addWidget(video_, 1);
    body->addWidget(panel);

    auto *root = new QWidget;
    auto *layout = new QVBoxLayout(root);
    layout->setContentsMargins(16, 16, 16, 16);
    layout->setSpacing(14);
    layout->addLayout(header);
    layout->addWidget(error_);
    layout->addLayout(body, 1);
    setCentralWidget(root);

    connect(startStop_, &QPushButton::clicked, &controller_, &InspectionController::toggleRunning);
    connect(sensitivity_, &QSlider::valueChanged, &controller_, &InspectionController::setSensitivity);
    connect(saveDefault_, &QPushButton::clicked, &controller_, &InspectionController::saveSensitivityAsDefault);
    connect(reset_, &QPushButton::clicked, &controller_, &InspectionController::resetSensitivity);

    connect(&controller_, &InspectionController::frameChanged, this, &MainWindow::showFrame);
    connect(&controller_, &InspectionController::stateChanged, this, &MainWindow::showState);
    connect(&controller_, &InspectionController::countsChanged, this, &MainWindow::showCounts);
    connect(&controller_, &InspectionController::sensitivityChanged, this, &MainWindow::showSensitivity);
    connect(&controller_, &InspectionController::fpsChanged, this, [this] {
        fps_->setText(controller_.fps() > 0 ? QString("%1 FPS").arg(controller_.fps(), 0, 'f', 1) : QString());
    });

    showState();
    showCounts();
    showSensitivity();
}

void MainWindow::showFrame(const QImage &image) {
    video_->setPixmap(QPixmap::fromImage(image).scaled(video_->size(), Qt::KeepAspectRatio, Qt::FastTransformation));
}

void MainWindow::showState() {
    const bool running = controller_.running();
    const bool failed = !controller_.error().isEmpty();
    status_->setText(failed ? "Error" : running ? "Running" : "Stopped");
    setStyleProperty(status_, "state", failed ? "error" : running ? "running" : "stopped");
    error_->setText(controller_.error());
    error_->setVisible(failed);
    startStop_->setText(running ? "Stop" : "Start");
    startStop_->setEnabled(!controller_.busy());
    setStyleProperty(startStop_, "running", running);
}

void MainWindow::showCounts() {
    pass_->setText(QString::number(controller_.pass()));
    fail_->setText(QString::number(controller_.fail()));
}

void MainWindow::showSensitivity() {
    const int value = controller_.sensitivity();
    const int saved = controller_.defaultSensitivity();
    sensitivity_->setValue(value);
    sensitivityValue_->setText(QString("%1%").arg(value));
    saveDefault_->setEnabled(value != saved);
    reset_->setEnabled(value != saved);
    reset_->setText(QString("Reset to %1%").arg(saved));
}
