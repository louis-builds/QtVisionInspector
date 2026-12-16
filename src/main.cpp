#include <QApplication>

#include "MainWindow.h"

// TODO(louis): own the data flow here:
//   qRegisterMetaType<cv::Mat>("cv::Mat");
//   CameraWorker -> (QThread) -> frameReady -> inspect() -> toQImage() -> MainWindow::setFrame/setFps/setCounts
//   MainWindow::thresholdChanged -> InspectParams.threshold
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    MainWindow w;
    w.show();
    return app.exec();
}
