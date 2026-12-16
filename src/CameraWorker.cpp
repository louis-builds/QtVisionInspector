#include "CameraWorker.h"

#include <QTimer>

CameraWorker::CameraWorker(const QString &path) : path_(path) {}

void CameraWorker::start() {
    cap_.open(path_.toStdString());
    if (!cap_.isOpened()) {
        emit error(QString("Cannot open video: %1").arg(path_));
        return;
    }

    // Not in the constructor: that runs in the UI thread, and a QTimer must be used in its own thread.
    if (!timer_) {
        timer_ = new QTimer(this);
        connect(timer_, &QTimer::timeout, this, &CameraWorker::grab);
    }
    const double fps = cap_.get(cv::CAP_PROP_FPS);
    timer_->start(fps > 0 ? qRound(1000.0 / fps) : 33);
}

void CameraWorker::stop() {
    if (timer_)
        timer_->stop();
    cap_.release();
}

void CameraWorker::grab() {
    // Keep this local: receivers share the pixels, so a reused member would overwrite their frame.
    cv::Mat frame;
    if (!cap_.read(frame)) {
        cap_.set(cv::CAP_PROP_POS_FRAMES, 0);
        if (!cap_.read(frame)) {
            stop();
            emit error(QString("Cannot read frame: %1").arg(path_));
            return;
        }
    }
    emit frameReady(frame);
}
