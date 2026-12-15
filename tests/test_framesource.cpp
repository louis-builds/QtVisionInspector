#include <QSignalSpy>
#include <QThread>
#include <QtTest>

#include "FrameSource.h"

class TestFrameSource : public QObject {
    Q_OBJECT
private slots:
    void emitsFramesFromWorkerThread() {
        QThread thread;
        FrameSource src;
        src.moveToThread(&thread);
        QSignalSpy spy(&src, &FrameSource::frameReady);
        thread.start();

        QMetaObject::invokeMethod(&src, "start", Qt::QueuedConnection);
        QTest::qWait(500);
        QMetaObject::invokeMethod(&src, "stop", Qt::BlockingQueuedConnection);
        thread.quit();
        thread.wait();

        QVERIFY2(spy.count() >= 5, qPrintable(QString("only %1 frames").arg(spy.count())));
        QVERIFY(!spy.first().first().value<QImage>().isNull());
    }
};

QTEST_MAIN(TestFrameSource)
#include "test_framesource.moc"
