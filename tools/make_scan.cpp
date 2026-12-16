// Generates SIMULATED two-wavelength transmission scans of fruit on a conveyor.
// This is synthetic test data, not a physical model of any real scanner.
//
// Channel layout of every frame (CV_8UC3, BGR order):
//   0 (B): unused, always 0
//   1 (G): 730 nm, strongly reduced by internal browning
//   2 (R): 800 nm, reference, only slightly reduced by browning
//
// The codec must be lossless: lossy chroma compression would change the 730/800 ratio.
#include <cmath>
#include <iostream>
#include <string>
#include <vector>

#include <opencv2/core.hpp>
#include <opencv2/imgproc.hpp>
#include <opencv2/videoio.hpp>

namespace {

constexpr int kWidth = 640, kHeight = 360, kFps = 25;
constexpr int kSpeed = 6;             // px per frame
constexpr int kPitch = 130;           // px between fruit centres in a lane
constexpr int kFruitPerLane = 12;
constexpr int kBelt = kPitch * kFruitPerLane;
constexpr int kFrames = kBelt / kSpeed;  // one full belt turn, so the video loops seamlessly
constexpr float kBackground = 10.f;

void drawFruit(cv::Mat &nm730, cv::Mat &nm800, cv::Point c, bool defective, cv::RNG &rng) {
    const int r = rng.uniform(34, 51);
    // Different overall brightness per fruit: one wavelength alone cannot separate good from bad.
    const float gain = rng.uniform(0.45f, 1.0f);

    cv::Mat browning = cv::Mat::zeros(nm730.size(), CV_32F);
    if (defective) {
        const double angle = rng.uniform(0.0, 2 * CV_PI);
        const double dist = rng.uniform(0.0, 0.35) * r;
        const cv::Point d(c.x + cvRound(dist * std::cos(angle)), c.y + cvRound(dist * std::sin(angle)));
        const cv::Size axes(cvRound(r * rng.uniform(0.28, 0.45)), cvRound(r * rng.uniform(0.22, 0.38)));
        cv::ellipse(browning, d, axes, rng.uniform(0, 180), 0, 360, cv::Scalar(1), cv::FILLED);
        // Light scatters inside the flesh, so defects have soft edges.
        cv::GaussianBlur(browning, browning, {}, 3);
    }

    for (int y = c.y - r; y <= c.y + r; ++y) {
        for (int x = c.x - r; x <= c.x + r; ++x) {
            const float d2 = float((x - c.x) * (x - c.x) + (y - c.y) * (y - c.y)) / float(r * r);
            if (d2 > 1.f)
                continue;
            // A longer path through the centre of the fruit lets less light through.
            const float light = 235.f * gain * std::exp(-0.6f * std::sqrt(1.f - d2));
            const float b = browning.at<float>(y, x);
            nm730.at<float>(y, x) = light * 0.90f * (1.f - 0.45f * b);
            nm800.at<float>(y, x) = light * (1.f - 0.10f * b);
        }
    }
}

}  // namespace

int main(int argc, char *argv[]) {
    if (argc != 2) {
        std::cerr << "Usage: make_scan <output.avi>\n";
        return 1;
    }

    cv::RNG rng(730800);  // fixed seed: the same video on every machine
    cv::Mat nm730(kHeight, kBelt, CV_32F, cv::Scalar(kBackground));
    cv::Mat nm800 = nm730.clone();

    int defects = 0;
    for (int lane = 0; lane < 2; ++lane) {
        for (int i = 0; i < kFruitPerLane; ++i) {
            const bool defective = rng.uniform(0, 3) == 0;
            defects += defective;
            drawFruit(nm730, nm800, {i * kPitch + kPitch / 2, kHeight / 4 + lane * kHeight / 2}, defective, rng);
        }
    }
    cv::GaussianBlur(nm730, nm730, {}, 1.5);
    cv::GaussianBlur(nm800, nm800, {}, 1.5);

    cv::VideoWriter out(argv[1], cv::CAP_FFMPEG, cv::VideoWriter::fourcc('F', 'F', 'V', '1'), kFps,
                        {kWidth, kHeight});
    if (!out.isOpened()) {
        std::cerr << "Cannot write " << argv[1] << "\n";
        return 1;
    }

    // Doubled belt: any window [x, x + kWidth) wraps around without a seam.
    cv::hconcat(nm730, nm730, nm730);
    cv::hconcat(nm800, nm800, nm800);
    const cv::Mat unused = cv::Mat::zeros(kHeight, kWidth, CV_8U);
    cv::Mat noise(kHeight, kWidth, CV_32F);
    for (int f = 0; f < kFrames; ++f) {
        const cv::Rect window((kBelt - f * kSpeed) % kBelt, 0, kWidth, kHeight);
        std::vector<cv::Mat> channels{unused, {}, {}};
        rng.fill(noise, cv::RNG::NORMAL, 0, 1.0);
        cv::Mat(nm730(window) + noise).convertTo(channels[1], CV_8U);
        rng.fill(noise, cv::RNG::NORMAL, 0, 1.0);
        cv::Mat(nm800(window) + noise).convertTo(channels[2], CV_8U);
        cv::Mat frame;
        cv::merge(channels, frame);
        out.write(frame);
    }
    std::cout << "Wrote " << argv[1] << ": " << kFrames << " frames, " << 2 * kFruitPerLane << " fruit, "
              << defects << " defective (simulated)\n";
}
