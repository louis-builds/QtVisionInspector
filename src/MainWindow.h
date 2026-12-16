#pragma once
#include <QElapsedTimer>
#include <QImage>
#include <QMainWindow>

class QLabel;
class QSlider;

// UI only: no OpenCV and no processing here. Signals and slots are connected in main.cpp.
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
