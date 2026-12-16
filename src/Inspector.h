#pragma once
#include <opencv2/core.hpp>

// Pass/fail inspection of objects (coins, bottle caps) in one BGR frame.
struct InspectParams {
    int threshold = 128;      // binary threshold, 0-255 (driven by the UI slider)
    double minArea = 500;     // px^2, smaller contours are noise
    double maxArea = 50000;   // px^2, larger contours are too big -> fail
};

struct InspectResult {
    cv::Mat annotated;  // BGR copy of the input with boxes drawn (green = pass, red = fail)
    int pass = 0;
    int fail = 0;
};

// Input : BGR frame (CV_8UC3), params.
// Output: annotated frame + pass/fail counts. Must not modify `bgr`.
// TODO(louis): gray -> blur -> threshold -> findContours -> judge by area (and color) -> draw boxes.
InspectResult inspect(const cv::Mat &bgr, const InspectParams &params);
