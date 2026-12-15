#pragma once
#include <QImage>
#include <QObject>

// Simulated camera. Lives in a worker thread, the UI thread only receives frames.
// TODO(louis): in start(), create a QTimer (~30 fps) that builds a QImage
// (e.g. moving gradient + frame counter) and emits frameReady(). stop() stops it.
class FrameSource : public QObject {
    Q_OBJECT
public slots:
    void start();
    void stop();

signals:
    void frameReady(const QImage &frame);
};
