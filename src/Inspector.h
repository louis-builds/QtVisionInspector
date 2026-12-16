#pragma once
#include <opencv2/core.hpp>

// Finds internal browning in one two-wavelength scan frame (simulated data, see tools/make_scan.cpp).
struct InspectParams {
    int threshold = 190;      // 730/800 ratio * 255; lower means browning (driven by the UI slider)
    int fruitLevel = 35;      // 800 nm brightness above this is fruit, below is background
    double minArea = 500;     // px^2, smaller contours are noise
    double maxDefect = 0.03;  // fail if browning covers more than this fraction of the fruit
};

// Maps the operator's sensitivity (0-100 %) to InspectParams::threshold. 50 % is the default threshold.
// The range covers the useful ratios: browning is near 140, healthy fruit near 230.
int thresholdFromSensitivity(int percent);

struct InspectResult {
    cv::Mat annotated;  // BGR copy of the input with boxes drawn (green = pass, red = fail)
    int pass = 0;       // fruit in this frame, not a running total
    int fail = 0;
};

// Input : CV_8UC3 frame, channel 1 = 730 nm, channel 2 = 800 nm.
// Output: annotated frame + pass/fail counts. Must not modify `bgr`.
InspectResult inspect(const cv::Mat &bgr, const InspectParams &params);
