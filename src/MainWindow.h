#pragma once
#include <QElapsedTimer>
#include <QImage>
#include <QMainWindow>
#include <opencv2/core.hpp>

class QLabel;
class QSlider;

// Layout only. The data flow (camera -> inspector -> these slots) is wired by Louis in main.cpp.
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget *parent = nullptr);

public slots:
    void setFrame(const QImage &img);
    void setFps(double fps);
    void updateFps();  // call once per displayed frame
    void setCounts(int pass, int fail);  // fruit in the current frame

signals:
    void thresholdChanged(int value);  // 0-255

private:
    QLabel *video_, *fps_, *counts_, *thresholdLabel_;
    QSlider *threshold_;
    QElapsedTimer fpsClock_;
    int frames_ = 0;
};
