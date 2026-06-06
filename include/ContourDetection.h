#ifndef CONTOUR_DETECTION_H
#define CONTOUR_DETECTION_H

#include "OpenCVExample.h"

namespace opencvdemo {

class ContourDetection : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "形状/轮廓检测"; }
    char getKey() const override { return '7'; }
};

} // namespace opencvdemo

#endif