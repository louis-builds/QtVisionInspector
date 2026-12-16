#include "Inspector.h"

#include <string>
#include <vector>

#include <opencv2/imgproc.hpp>

int thresholdFromSensitivity(int percent) { return 150 + percent * 80 / 100; }

InspectResult inspect(const cv::Mat &bgr, const InspectParams &params) {
    InspectResult r;

    // 1. Split the two wavelengths (channel layout: see tools/make_scan.cpp).
    cv::Mat nm730, nm800;
    cv::extractChannel(bgr, nm730, 1);
    cv::extractChannel(bgr, nm800, 2);

    // 2. Remove noise. Both need the same kernel, or the ratio is wrong at the fruit edges.
    cv::GaussianBlur(nm730, nm730, {5, 5}, 0);
    cv::GaussianBlur(nm800, nm800, {5, 5}, 0);

    // 3. Find the fruit. 800 nm barely reacts to browning, so defects leave no holes in the mask.
    cv::Mat fruitMask;
    cv::threshold(nm800, fruitMask, params.fruitLevel, 255, cv::THRESH_BINARY);

    // 4. Ratio 730/800, scaled so that 255 means equal. Cancels the brightness of each fruit.
    cv::Mat ratio;
    cv::divide(nm730, nm800, ratio, 255);

    // 5. Low ratio = browning. The background ratio is only noise, so keep fruit pixels only.
    cv::Mat defectMask;
    cv::threshold(ratio, defectMask, params.threshold, 255, cv::THRESH_BINARY_INV);
    cv::bitwise_and(defectMask, fruitMask, defectMask);

    // 6. One outer contour per fruit. Touching fruit would merge into one contour.
    std::vector<std::vector<cv::Point>> contours;
    cv::findContours(fruitMask, contours, cv::RETR_EXTERNAL, cv::CHAIN_APPROX_SIMPLE);

    // 7. Judge each fruit and draw the result on a copy of the input.
    r.annotated = bgr.clone();
    for (const auto &contour : contours) {
        const double fruitArea = cv::contourArea(contour);
        if (fruitArea < params.minArea)
            continue;

        // Skip fruit cut off by the frame edge: the hidden part could contain the defect.
        const cv::Rect box = cv::boundingRect(contour);
        if (box.x <= 0 || box.y <= 0 || box.br().x >= bgr.cols || box.br().y >= bgr.rows)
            continue;

        const double defect = cv::countNonZero(defectMask(box)) / fruitArea;
        const bool ok = defect <= params.maxDefect;
        ++(ok ? r.pass : r.fail);

        const cv::Scalar color = ok ? cv::Scalar(0, 255, 0) : cv::Scalar(0, 0, 255);
        cv::rectangle(r.annotated, box, color, 2);
        cv::putText(r.annotated, std::to_string(cvRound(defect * 100)) + "%", {box.x, box.y - 6},
                    cv::FONT_HERSHEY_SIMPLEX, 0.5, color, 1, cv::LINE_AA);
    }
    return r;
}
