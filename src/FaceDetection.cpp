#include "FaceDetection.h"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <string>
#include <vector>

using namespace cv;
using namespace std;

namespace opencvdemo {

FaceDetection::FaceDetection() {
    initDetector();
}

bool FaceDetection::initDetector() {
    vector<string> cascadePaths = {
        "/opt/homebrew/opt/opencv/share/opencv4/haarcascades/haarcascade_frontalface_default.xml",
        "/usr/local/share/opencv4/haarcascades/haarcascade_frontalface_default.xml",
        "haarcascade_frontalface_default.xml"
    };
    
    for (const string& path : cascadePaths) {
        if (faceCascade.load(path)) {
            cout << "人脸检测器加载成功: " << path << endl;
            return true;
        }
    }
    cout << "警告: 无法加载人脸检测器" << endl;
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

void FaceDetection::run() {
    cout << "\n=== " << getName() << " ===" << endl;
    
    if (faceCascade.empty()) {
        cout << "人脸检测器未初始化" << endl;
        return;
    }
    
    Mat img = loadImage("../test.jpg");
    if (img.empty()) return;
    
    Mat imgGray;
    cvtColor(img, imgGray, COLOR_BGR2GRAY);
    
    vector<Rect> faces;
    faceCascade.detectMultiScale(imgGray, faces, 1.1, 4);
    
    cout << "检测到 " << faces.size() << " 个人脸" << endl;
    
    for (const auto& face : faces) {
        rectangle(img, face, Scalar(255, 0, 0), 2);
        putText(img, "Face", Point(face.x, face.y - 5),
                FONT_HERSHEY_SIMPLEX, 0.5, Scalar(255, 0, 0), 1);
    }
    
    imshow("人脸检测", img);
    
    cout << "显示人脸检测效果，按任意键退出..." << endl;
    waitKey(0);
    destroyAllWindows();
}

} // namespace opencvdemo