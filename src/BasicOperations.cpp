#include "BasicOperations.h"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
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

void BasicOperations::run() {
    cout << "\n=== " << getName() << " ===" << endl;
    
    Mat img = loadImage("../test.jpg");
    if (img.empty()) return;
    
    imshow("原始图像", img);
    
    Mat imgGray;
    cvtColor(img, imgGray, COLOR_BGR2GRAY);
    imshow("灰度图像", imgGray);
    
    Mat imgBlur;
    GaussianBlur(imgGray, imgBlur, Size(7, 7), 0);
    imshow("模糊图像", imgBlur);
    
    Mat imgCanny;
    Canny(imgBlur, imgCanny, 50, 150);
    imshow("Canny边缘", imgCanny);
    
    Mat kernel = getStructuringElement(MORPH_RECT, Size(5, 5));
    Mat imgDilation, imgErosion;
    dilate(imgCanny, imgDilation, kernel);
    erode(imgCanny, imgErosion, kernel);
    imshow("膨胀", imgDilation);
    imshow("腐蚀", imgErosion);
    
    cout << "显示基本功能效果，按任意键退出..." << endl;
    waitKey(0);
    destroyAllWindows();
}

} // namespace opencvdemo