#ifndef PROJECT3_H
#define PROJECT3_H

#include "OpenCVExample.h"
#include <opencv2/objdetect.hpp>

namespace opencvdemo {

class Project3 : public OpenCVExample {
public:
    Project3();
    void run() override;
    std::string getName() const override { return "项目3 - 车牌检测器"; }
    char getKey() const override { return 'b'; }
    
private:
    cv::CascadeClassifier plateCascade;
    bool initDetector();
};

} // namespace opencvdemo

#endif