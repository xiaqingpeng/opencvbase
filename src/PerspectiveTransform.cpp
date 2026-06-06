#include "PerspectiveTransform.h"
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

void PerspectiveTransform::run() {
    cout << "\n=== " << getName() << " ===" << endl;
    
    Mat img = loadImage("../document.jpg");
    if (img.empty()) {
        img = loadImage("../test.jpg");
    }
    if (img.empty()) return;
    
    float w = 400, h = 500;
    Point2f src[4] = {Point2f(90, 20), Point2f(450, 20),
                      Point2f(60, 480), Point2f(430, 480)};
    Point2f dst[4] = {Point2f(0, 0), Point2f(w, 0),
                      Point2f(0, h), Point2f(w, h)};
    
    Mat matrix = getPerspectiveTransform(src, dst);
    Mat imgOutput;
    warpPerspective(img, imgOutput, matrix, Point(w, h));
    
    imshow("原图", img);
    imshow("透视变形", imgOutput);
    
    cout << "显示透视变形效果，按任意键退出..." << endl;
    waitKey(0);
    destroyAllWindows();
}

} // namespace opencvdemo