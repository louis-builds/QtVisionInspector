#include "Inspector.h"

InspectResult inspect(const cv::Mat &bgr, const InspectParams &) {
    InspectResult r;
    r.annotated = bgr.clone();  // TODO(louis): replace with the real pipeline
    return r;
}
