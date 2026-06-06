#include <iostream>
#include <opencv2/opencv.hpp>
#include "OpenCVLearningApp.h"

using namespace std;
using namespace opencvdemo;

int main() {
    // 禁用 OpenCV 的日志输出
    cv::utils::logging::setLogLevel(cv::utils::logging::LOG_LEVEL_SILENT);
    
    try {
        OpenCVLearningApp app;
        app.run();
    } catch (const exception& e) {
        cout << "程序异常: " << e.what() << endl;
        return 1;
    }
    
    return 0;
}