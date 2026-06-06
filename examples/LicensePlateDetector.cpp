#include "LicensePlateDetector.h"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <vector>

using namespace cv;
using namespace std;

namespace opencvdemo {

LicensePlateDetector::LicensePlateDetector() {
    initDetector();
}

bool LicensePlateDetector::initDetector() {
    vector<string> cascadePaths = {
        "/opt/homebrew/opt/opencv/share/opencv4/haarcascades/haarcascade_russian_plate_number.xml",
        "/usr/local/share/opencv4/haarcascades/haarcascade_russian_plate_number.xml",
        "haarcascade_russian_plate_number.xml"
    };
    
    for (const string& path : cascadePaths) {
        if (plateCascade.load(path)) {
            cout << "车牌检测器加载成功: " << path << endl;
            return true;
        }
    }
    cout << "警告: 无法加载车牌检测器" << endl;
    return false;
}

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

void LicensePlateDetector::run() {
    cout << "\n=== " << getName() << " ===" << endl;
    
    if (plateCascade.empty()) {
        cout << "车牌检测器未初始化，跳过此功能" << endl;
        return;
    }
    
    Mat img = loadImage("../car.jpg");
    if (img.empty()) {
        img = loadImage("../test.jpg");
    }
    if (img.empty()) return;
    
    Mat imgGray, imgResult = img.clone();
    cvtColor(img, imgGray, COLOR_BGR2GRAY);
    
    vector<Rect> plates;
    plateCascade.detectMultiScale(imgGray, plates, 1.1, 5,
                                  CASCADE_SCALE_IMAGE, Size(50, 20));
    
    cout << "检测到 " << plates.size() << " 个车牌区域" << endl;
    
    for (size_t i = 0; i < plates.size(); i++) {
        rectangle(imgResult, plates[i], Scalar(0, 255, 0), 2);
        putText(imgResult, "License Plate",
                Point(plates[i].x, plates[i].y - 5),
                FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 255, 0), 1);
        
        Mat plateImg = img(plates[i]);
        Mat plateGray;
        cvtColor(plateImg, plateGray, COLOR_BGR2GRAY);
        threshold(plateGray, plateGray, 150, 255, THRESH_BINARY);
        
        string plateWindow = "车牌 " + to_string(i + 1);
        imshow(plateWindow, plateGray);
    }
    
    imshow("车牌检测", imgResult);
    waitKey(0);
    destroyAllWindows();
}

} // namespace opencvdemo