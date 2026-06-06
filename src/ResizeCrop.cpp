#include "ResizeCrop.h"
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

void ResizeCrop::run() {
    cout << "\n=== " << getName() << " ===" << endl;
    
    Mat img = loadImage("../test.jpg");
    if (img.empty()) return;
    
    cout << "原始尺寸: " << img.cols << "x" << img.rows << endl;
    
    Mat imgResized;
    resize(img, imgResized, Size(320, 240));
    cout << "调整后尺寸: " << imgResized.cols << "x" << imgResized.rows << endl;
    imshow("调整大小", imgResized);
    
    Mat imgCropped = img(Rect(100, 100, 300, 300));
    imshow("裁剪图像", imgCropped);
    
    cout << "显示调整大小和裁剪效果，按任意键退出..." << endl;
    waitKey(0);
    destroyAllWindows();
}

} // namespace opencvdemo