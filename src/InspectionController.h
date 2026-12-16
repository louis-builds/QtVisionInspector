#pragma once
#include <QElapsedTimer>
#include <QImage>
#include <QObject>
#include <QSettings>
#include <QThread>
#include <QTimer>

#include "CameraWorker.h"
#include "Inspector.h"

// Application state and logic: runs the worker thread, inspects frames, stores settings.
// MainWindow only displays this state and forwards operator input.
class InspectionController : public QObject {
    Q_OBJECT
public:
    explicit InspectionController(const QString &videoPath, QObject *parent = nullptr);
    ~InspectionController() override;

    bool running() const { return running_; }
    bool busy() const { return busy_; }  // waiting for the worker to start or stop
    QString error() const { return error_; }  // empty when there is none
    int pass() const { return pass_; }  // fruit in the last frame; kept after stop
    int fail() const { return fail_; }
    double fps() const { return fps_; }  // 0 when not measured yet
    int sensitivity() const { return sensitivity_; }  // 0-100
    int defaultSensitivity() const { return defaultSensitivity_; }

    void setSensitivity(int percent);
    void toggleRunning();
    void saveSensitivityAsDefault();
    void resetSensitivity();

signals:
    void frameChanged(const QImage &image);
    void stateChanged();
    void countsChanged();
    void fpsChanged();
    void sensitivityChanged();

private:
    void onFrame(const cv::Mat &bgr);
    void setState(bool running, const QString &error = {});
    void updateFps();

    QThread thread_;
    CameraWorker worker_;
    InspectParams params_;
    QSettings settings_{"QtVisionInspector", "viewer"};
    QTimer sensitivityLog_;

    bool running_ = false;
    bool busy_ = true;  // the first start is requested in the constructor
    QString error_;
    int pass_ = 0;
    int fail_ = 0;
    int sensitivity_;
    int defaultSensitivity_;
    double fps_ = 0;
    QElapsedTimer fpsClock_;
    int frames_ = 0;
};
