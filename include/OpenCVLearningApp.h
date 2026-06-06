#ifndef OPENCV_LEARNING_APP_H
#define OPENCV_LEARNING_APP_H

#include "ExampleManager.h"

namespace opencvdemo {

class OpenCVLearningApp {
public:
    OpenCVLearningApp();
    ~OpenCVLearningApp();
    void run();
    
private:
    ExampleManager* exampleManager_;
};

} // namespace opencvdemo

#endif