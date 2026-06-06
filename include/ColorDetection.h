#ifndef COLOR_DETECTION_H
#define COLOR_DETECTION_H

#include "OpenCVExample.h"

namespace opencvdemo {

class ColorDetection : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "颜色检测"; }
    char getKey() const override { return '6'; }
};

} // namespace opencvdemo

#endif