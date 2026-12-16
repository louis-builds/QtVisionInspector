#include <QApplication>
#include <QDebug>
#include <QThread>

#include "CameraWorker.h"
#include "ImageConvert.h"
#include "Inspector.h"
#include "MainWindow.h"

// Data flow: CameraWorker (worker thread) -> frameReady -> inspect() -> toQImage() -> MainWindow (UI thread)
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    qRegisterMetaType<cv::Mat>("cv::Mat");

    // SAMPLES_DIR is set in CMakeLists.txt. Pass a path as the first argument to use another video.
    const QString path = app.arguments().value(1, SAMPLES_DIR "/scan.avi");

    MainWindow w;
    QThread thread;
    CameraWorker worker(path);
    worker.moveToThread(&thread);

    InspectParams params;

    // Keep &w as context: it makes the lambdas run in the UI thread.
    QObject::connect(&thread, &QThread::started, &worker, &CameraWorker::start);
    QObject::connect(&worker, &CameraWorker::frameReady, &w,
                     [&w, &params](const cv::Mat &bgr) {
        const InspectResult result = inspect(bgr, params);
        w.setFrame(toQImage(result.annotated));
        w.setCounts(result.pass, result.fail);
    });
    QObject::connect(&w, &MainWindow::thresholdChanged, &w, [&params](int v) { params.threshold = v; });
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
