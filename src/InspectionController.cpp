#include "InspectionController.h"

#include <QDebug>

#include "ImageConvert.h"

namespace {
constexpr int kFactoryDefault = 50;
}

InspectionController::InspectionController(const QString &videoPath, QObject *parent)
    : QObject(parent), worker_(videoPath) {
    defaultSensitivity_ = qBound(0, settings_.value("defaultSensitivity", kFactoryDefault).toInt(), 100);
    sensitivity_ = qBound(0, settings_.value("sensitivity", defaultSensitivity_).toInt(), 100);
    params_.threshold = thresholdFromSensitivity(sensitivity_);
    qInfo() << "Sensitivity:" << sensitivity_ << "default:" << defaultSensitivity_;

    // Log only the final value, not every step while the slider is being dragged.
    sensitivityLog_.setSingleShot(true);
    sensitivityLog_.setInterval(500);
    connect(&sensitivityLog_, &QTimer::timeout, this, [this] { qInfo() << "Sensitivity changed to" << sensitivity_; });

    qRegisterMetaType<cv::Mat>("cv::Mat");
    worker_.moveToThread(&thread_);
    connect(&thread_, &QThread::started, &worker_, &CameraWorker::start);
    // Keep `this` as context: it makes the slots run in the UI thread.
    connect(&worker_, &CameraWorker::frameReady, this, &InspectionController::onFrame);
    connect(&worker_, &CameraWorker::started, this, [this] { setState(true); });
    connect(&worker_, &CameraWorker::stopped, this, [this] { setState(false); });
    connect(&worker_, &CameraWorker::error, this, [this](const QString &msg) { setState(false, msg); });
    thread_.start();
}

InspectionController::~InspectionController() {
    // Order matters: stop() needs the worker event loop, so it must finish before quit().
    QMetaObject::invokeMethod(&worker_, &CameraWorker::stop, Qt::BlockingQueuedConnection);
    thread_.quit();
    thread_.wait();
}

void InspectionController::toggleRunning() {
    if (busy_)
        return;
    // Busy until the worker reports its new state, so impatient clicks do not queue up.
    busy_ = true;
    emit stateChanged();
    QMetaObject::invokeMethod(&worker_, running_ ? &CameraWorker::stop : &CameraWorker::start, Qt::QueuedConnection);
}

void InspectionController::setSensitivity(int percent) {
    percent = qBound(0, percent, 100);
    if (percent == sensitivity_)
        return;
    sensitivity_ = percent;
    params_.threshold = thresholdFromSensitivity(percent);
    settings_.setValue("sensitivity", percent);
    sensitivityLog_.start();
    emit sensitivityChanged();
}

void InspectionController::saveSensitivityAsDefault() {
    defaultSensitivity_ = sensitivity_;
    settings_.setValue("defaultSensitivity", defaultSensitivity_);
    qInfo() << "Default sensitivity set to" << defaultSensitivity_;
    emit sensitivityChanged();
}

void InspectionController::resetSensitivity() { setSensitivity(defaultSensitivity_); }

void InspectionController::onFrame(const cv::Mat &bgr) {
    const InspectResult result = inspect(bgr, params_);
    emit frameChanged(toQImage(result.annotated));
    if (result.pass != pass_ || result.fail != fail_) {
        pass_ = result.pass;
        fail_ = result.fail;
        emit countsChanged();
    }
    updateFps();
}

void InspectionController::setState(bool running, const QString &error) {
    running_ = running;
    busy_ = false;
    error_ = error;
    fpsClock_.invalidate();
    frames_ = 0;
    fps_ = 0;
    emit stateChanged();
    emit fpsChanged();
}

void InspectionController::updateFps() {
    if (!fpsClock_.isValid()) {
        fpsClock_.start();
        return;
    }
    ++frames_;
    if (fpsClock_.elapsed() >= 1000) {
        fps_ = frames_ * 1000.0 / fpsClock_.restart();
        frames_ = 0;
        emit fpsChanged();
    }
}
