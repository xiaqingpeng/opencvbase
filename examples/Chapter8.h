#ifndef CHAPTER8_H
#define CHAPTER8_H

#include "OpenCVExample.h"
#include <opencv2/objdetect.hpp>

namespace opencvdemo {

class Chapter8 : public OpenCVExample {
public:
    Chapter8();
    void run() override;
    std::string getName() const override { return "第8章 - 人脸检测"; }
    char getKey() const override { return '8'; }
    
private:
    cv::CascadeClassifier faceCascade;
    bool initDetector();
};

} // namespace opencvdemo

#endif