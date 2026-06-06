#ifndef LICENSE_PLATE_DETECTOR_H
#define LICENSE_PLATE_DETECTOR_H

#include "OpenCVExample.h"
#include <opencv2/objdetect.hpp>

namespace opencvdemo {

class LicensePlateDetector : public OpenCVExample {
public:
    LicensePlateDetector();
    void run() override;
    std::string getName() const override { return "车牌检测器"; }
    char getKey() const override { return 'b'; }
    
private:
    cv::CascadeClassifier plateCascade;
    bool initDetector();
};

} // namespace opencvdemo

#endif