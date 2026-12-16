#include "ImageConvert.h"

QImage toQImage(const cv::Mat &bgr) 
{
    if(bgr.empty())
        return {};
    CV_Assert(bgr.type() == CV_8UC3);
    const QImage view = QImage(bgr.data, bgr.cols, bgr.rows, static_cast<qsizetype>(bgr.step),QImage::Format_RGB888 );
    return view.rgbSwapped(); 
}
