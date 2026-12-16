#pragma once
#include <QObject>
#include <QString>
#include <opencv2/core.hpp>
#include <opencv2/videoio.hpp>

class QTimer;

// Reads a video source in a worker thread. Call start()/stop() only through signals or
// invokeMethod, never directly from another thread.
// To support a live camera, change only how start() opens cap_.
class CameraWorker : public QObject {
    Q_OBJECT
public:
    explicit CameraWorker(const QString &path);

public slots:
    void start();
    void stop();

signals:
    void started();
    void stopped();
    void frameReady(const cv::Mat &bgr);
    void error(const QString &msg);

private:
    QString path_;
    cv::VideoCapture cap_;
    QTimer *timer_ = nullptr;
    void grab();
};
