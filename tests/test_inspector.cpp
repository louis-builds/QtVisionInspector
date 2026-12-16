#include <QtTest>

#include <opencv2/imgproc.hpp>

#include "Inspector.h"

namespace {

// Channel 1 = 730 nm, channel 2 = 800 nm, as in the scan video.
const cv::Scalar kBelt(0, 10, 10);
const cv::Scalar kHealthy(0, 135, 150);   // ratio 0.90
const cv::Scalar kBrowning(0, 70, 135);   // ratio 0.52

cv::Mat emptyBelt() { return cv::Mat(200, 200, CV_8UC3, kBelt); }

cv::Mat healthyFruit() {
    cv::Mat frame = emptyBelt();
    cv::circle(frame, {100, 100}, 40, kHealthy, cv::FILLED);
    return frame;
}

}  // namespace

class TestInspector : public QObject {
    Q_OBJECT
private slots:
    void healthyFruitPasses() {
        const InspectResult r = inspect(healthyFruit(), {});
        QCOMPARE(r.pass, 1);
        QCOMPARE(r.fail, 0);
    }

    void fruitWithBrowningFails() {
        cv::Mat frame = healthyFruit();
        cv::circle(frame, {100, 100}, 14, kBrowning, cv::FILLED);  // about 12% of the fruit
        const InspectResult r = inspect(frame, {});
        QCOMPARE(r.pass, 0);
        QCOMPARE(r.fail, 1);
    }

    void sensitivityMapsToThreshold() {
        QCOMPARE(thresholdFromSensitivity(50), InspectParams{}.threshold);
        QVERIFY(thresholdFromSensitivity(0) < thresholdFromSensitivity(100));
    }

    void emptyBeltCountsNothing() {
        const InspectResult r = inspect(emptyBelt(), {});
        QCOMPARE(r.pass, 0);
        QCOMPARE(r.fail, 0);
    }
};

QTEST_APPLESS_MAIN(TestInspector)
#include "test_inspector.moc"
