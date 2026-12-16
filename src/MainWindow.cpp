#include "MainWindow.h"

#include <QLabel>
#include <QPixmap>
#include <QSlider>
#include <QVBoxLayout>

MainWindow::MainWindow(QWidget *parent) : QMainWindow(parent) {
    video_ = new QLabel("No camera");
    video_->setAlignment(Qt::AlignCenter);
    video_->setMinimumSize(640, 480);
    video_->setStyleSheet("background:#222;color:#aaa");
    fps_ = new QLabel("FPS: -");
    counts_ = new QLabel("Pass: 0   Fail: 0");
    thresholdLabel_ = new QLabel("Threshold: 128");
    threshold_ = new QSlider(Qt::Horizontal);
    threshold_->setRange(0, 255);
    threshold_->setValue(128);

    connect(threshold_, &QSlider::valueChanged, this, [this](int v) {
        thresholdLabel_->setText(QString("Threshold: %1").arg(v));
        emit thresholdChanged(v);
    });

    auto *root = new QWidget;
    auto *lay = new QVBoxLayout(root);
    lay->addWidget(video_, 1);
    lay->addWidget(fps_);
    lay->addWidget(counts_);
    lay->addWidget(thresholdLabel_);
    lay->addWidget(threshold_);
    setCentralWidget(root);
    setWindowTitle("QtVisionInspector");
}

void MainWindow::setFrame(const QImage &img) {
    video_->setPixmap(QPixmap::fromImage(img).scaled(video_->size(), Qt::KeepAspectRatio, Qt::FastTransformation));
}
void MainWindow::setFps(double fps) { fps_->setText(QString("FPS: %1").arg(fps, 0, 'f', 1)); }

void MainWindow::updateFps() {
    if (!fpsClock_.isValid()) {
        fpsClock_.start();
        return;
    }
    ++frames_;
    if (fpsClock_.elapsed() >= 1000) {
        setFps(frames_ * 1000.0 / fpsClock_.restart());
        frames_ = 0;
    }
}

void MainWindow::setCounts(int pass, int fail) {
    counts_->setText(QString("Pass: %1   Fail: %2").arg(pass).arg(fail));
}
