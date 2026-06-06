#include "ColorDetection.h"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>

using namespace cv;
using namespace std;

namespace opencvdemo {

static Mat loadImage(const string& filename) {
    Mat img = imread(filename);
    if (img.empty()) {
        cout << "警告: 无法读取图像文件 " << filename << endl;
        img = Mat::zeros(480, 640, CV_8UC3);
        putText(img, "Test Image", Point(200, 240),
                FONT_HERSHEY_SIMPLEX, 1, Scalar(255, 255, 255), 2);
    }
    return img;
}

void ColorDetection::run() {
    cout << "\n=== " << getName() << " ===" << endl;
    
    Mat img = loadImage("../shapes.jpg");
    if (img.empty()) {
        img = loadImage("../test.jpg");
    }
    if (img.empty()) return;
    
    Mat imgHSV;
    cvtColor(img, imgHSV, COLOR_BGR2HSV);
    
    Scalar lowerBlue = Scalar(90, 50, 50);
    Scalar upperBlue = Scalar(130, 255, 255);
    
    Mat mask;
    inRange(imgHSV, lowerBlue, upperBlue, mask);
    
    Mat imgResult;
    bitwise_and(img, img, imgResult, mask);
    
    imshow("原图", img);
    imshow("颜色掩码", mask);
    imshow("检测结果", imgResult);
    
    cout << "显示颜色检测效果，按任意键退出..." << endl;
    waitKey(0);
    destroyAllWindows();
}

} // namespace opencvdemo