#include "DocumentScanner.h"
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

void DocumentScanner::run() {
    cout << "\n=== " << getName() << " ===" << endl;
    
    Mat img = loadImage("../document.jpg");
    if (img.empty()) {
        img = loadImage("../test.jpg");
    }
    if (img.empty()) return;
    
    Mat imgGray, imgCanny;
    
    cvtColor(img, imgGray, COLOR_BGR2GRAY);
    GaussianBlur(imgGray, imgGray, Size(5, 5), 0);
    Canny(imgGray, imgCanny, 50, 150);
    
    vector<vector<Point>> contours;
    findContours(imgCanny, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    
    vector<Point> biggest;
    double maxArea = 0;
    
    for (const auto& cnt : contours) {
        double area = contourArea(cnt);
        if (area > 1000) {
            vector<Point> approx;
            approxPolyDP(cnt, approx, 0.02 * arcLength(cnt, true), true);
            if (approx.size() == 4 && area > maxArea) {
                biggest = approx;
                maxArea = area;
            }
        }
    }
    
    if (!biggest.empty()) {
        float w = 400, h = 500;
        Point2f src[4], dst[4] = {Point2f(0, 0), Point2f(w, 0),
                                  Point2f(w, h), Point2f(0, h)};
        
        for (int i = 0; i < 4; i++) {
            src[i] = biggest[i];
        }
        
        Mat matrix = getPerspectiveTransform(src, dst);
        Mat imgOutput;
        warpPerspective(img, imgOutput, matrix, Point(w, h));
        
        imshow("原图", img);
        imshow("扫描结果", imgOutput);
        
        imwrite("scanned_document.jpg", imgOutput);
        cout << "扫描结果已保存为 scanned_document.jpg" << endl;
    } else {
        cout << "未检测到文档边界" << endl;
        imshow("原图", img);
    }
    
    waitKey(0);
    destroyAllWindows();
}

} // namespace opencvdemo