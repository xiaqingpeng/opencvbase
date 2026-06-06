#ifndef RESIZE_CROP_H
#define RESIZE_CROP_H

#include "OpenCVExample.h"

namespace opencvdemo {

class ResizeCrop : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "调整大小和裁剪"; }
    char getKey() const override { return '3'; }
};

} // namespace opencvdemo

#endif