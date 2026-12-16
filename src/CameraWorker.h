#pragma once
#include <QObject>
#include <opencv2/core.hpp>

// Grabs frames from a camera. Lives in a worker QThread (moveToThread), the UI thread only receives frames.
// TODO(louis): in start() open cv::VideoCapture(0) and grab frames in a loop/QTimer; emit frameReady().
// Hint: cv::Mat crosses threads in a queued signal, so it needs qRegisterMetaType<cv::Mat>("cv::Mat")
// (call it once in main) and the Mat must not be reused by the grabber while the UI still holds it.
class CameraWorker : public QObject {
    Q_OBJECT
public slots:
    void start();
    void stop();

signals:
    void frameReady(const cv::Mat &bgr);
    void error(const QString &msg);  // e.g. camera could not be opened
};
