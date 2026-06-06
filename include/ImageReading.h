#ifndef IMAGE_READING_H
#define IMAGE_READING_H

#include "OpenCVExample.h"

namespace opencvdemo {

class ImageReading : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "读取图像、视频和摄像头"; }
    char getKey() const override { return '1'; }
};

} // namespace opencvdemo

#endif