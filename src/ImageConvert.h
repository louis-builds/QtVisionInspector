#pragma once
#include <QImage>
#include <opencv2/core.hpp>

// Input : BGR frame (CV_8UC3).
// Output: QImage that OWNS its pixels (safe after `bgr` is freed/reused).
QImage toQImage(const cv::Mat &bgr);
