#include <QApplication>
#include <QDebug>
#include <QThread>

#include "CameraWorker.h"
#include "ImageConvert.h"
#include "MainWindow.h"

// Data flow: CameraWorker (worker thread) -> frameReady -> toQImage() -> MainWindow (UI thread)
// TODO(louis): call inspect() before toQImage(); connect setCounts and thresholdChanged.
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    qRegisterMetaType<cv::Mat>("cv::Mat");

    // SAMPLES_DIR is set in CMakeLists.txt. Pass a path as the first argument to use another video.
    const QString path = app.arguments().value(1, SAMPLES_DIR "/test.mp4");

    MainWindow w;
    QThread thread;
    CameraWorker worker(path);
    worker.moveToThread(&thread);

    // Keep &w as context: it makes the lambdas run in the UI thread.
    QObject::connect(&thread, &QThread::started, &worker, &CameraWorker::start);
    QObject::connect(&worker, &CameraWorker::frameReady, &w,
                     [&w](const cv::Mat &bgr) { w.setFrame(toQImage(bgr)); });
    QObject::connect(&worker, &CameraWorker::frameReady, &w, &MainWindow::updateFps);
    QObject::connect(&worker, &CameraWorker::error, &w,
                     [](const QString &msg) { qWarning() << msg; });

    w.show();
    thread.start();
    const int code = app.exec();

    // Order matters: stop() needs the worker event loop, so it must finish before quit().
    QMetaObject::invokeMethod(&worker, &CameraWorker::stop, Qt::BlockingQueuedConnection);
    thread.quit();
    thread.wait();
    return code;
}
