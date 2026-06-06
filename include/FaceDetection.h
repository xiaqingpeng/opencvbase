#ifndef FACE_DETECTION_H
#define FACE_DETECTION_H

#include "OpenCVExample.h"
#include <opencv2/objdetect.hpp>

namespace opencvdemo {

class FaceDetection : public OpenCVExample {
public:
    FaceDetection();
    void run() override;
    std::string getName() const override { return "人脸检测"; }
    char getKey() const override { return '8'; }
    
private:
    cv::CascadeClassifier faceCascade;
    bool initDetector();
};

} // namespace opencvdemo

#endif