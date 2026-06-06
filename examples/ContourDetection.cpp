#include "ContourDetection.h"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <vector>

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

void ContourDetection::run() {
    cout << "\n=== " << getName() << " ===" << endl;
    
    Mat img = loadImage("../shapes.jpg");
    if (img.empty()) {
        img = loadImage("../test.jpg");
    }
    if (img.empty()) return;
    
    Mat imgGray, imgBlur, imgCanny;
    
    cvtColor(img, imgGray, COLOR_BGR2GRAY);
    GaussianBlur(imgGray, imgBlur, Size(3, 3), 5);
    Canny(imgBlur, imgCanny, 50, 150);
    
    vector<vector<Point>> contours;
    vector<Vec4i> hierarchy;
    findContours(imgCanny, contours, hierarchy, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    
    Mat imgContour = img.clone();
    
    for (const auto& cnt : contours) {
        double area = contourArea(cnt);
        if (area > 1000) {
            drawContours(imgContour, contours, -1, Scalar(255, 0, 0), 2);
            
            Rect rect = boundingRect(cnt);
            rectangle(imgContour, rect, Scalar(0, 255, 0), 2);
            
            vector<Point> approx;
            approxPolyDP(cnt, approx, 0.02 * arcLength(cnt, true), true);
            
            string shape;
            if (approx.size() == 3) shape = "三角形";
            else if (approx.size() == 4) shape = "矩形";
            else shape = "圆形";
            
            putText(imgContour, shape, Point(rect.x, rect.y - 5),
                    FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 0, 255), 1);
        }
    }
    
    imshow("轮廓检测", imgContour);
    
    cout << "显示轮廓检测效果，按任意键退出..." << endl;
    waitKey(0);
    destroyAllWindows();
}

} // namespace opencvdemo