#include <QApplication>
#include <QDebug>

#include "InspectionController.h"
#include "Log.h"
#include "MainWindow.h"

// Data flow: CameraWorker (worker thread) -> InspectionController (UI thread) -> MainWindow
int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    app.setApplicationName("QtVisionInspector");

    const QString logPath = initLog();
    qInfo().noquote() << "Application started, log file:" << logPath;

    int code = 0;
    {
        // SAMPLES_DIR is set in CMakeLists.txt. Pass a path as the first argument to use another video.
        InspectionController controller(app.arguments().value(1, SAMPLES_DIR "/scan.avi"));
        MainWindow window(controller);
        window.show();
        code = app.exec();
    }
    qInfo() << "Application closed";
    return code;
}
