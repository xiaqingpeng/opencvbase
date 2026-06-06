#include "VirtualPainter.h"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>

using namespace cv;
using namespace std;

namespace opencvdemo {

void VirtualPainter::run() {
    cout << "\n=== " << getName() << " ===" << endl;
    
    VideoCapture cap(0);
    if (!cap.isOpened()) {
        cout << "无法打开摄像头" << endl;
        return;
    }
    
    cout << "虚拟画师启动，按 ESC 退出..." << endl;
    
    Mat imgCanvas;
    vector<vector<int>> myColors = {
        {59, 100, 100, 107, 255, 255},
        {107, 100, 100, 125, 255, 255},
        {125, 100, 100, 145, 255, 255},
        {25, 100, 100, 35, 255, 255}
    };
    vector<Scalar> myColorValues = {
        {255, 0, 0},
        {255, 0, 255},
        {150, 100, 255},
        {0, 150, 255}
    };
    
    while (true) {
        Mat img;
        cap.read(img);
        if (img.empty()) break;
        
        if (imgCanvas.empty()) {
            imgCanvas = Mat::zeros(img.size(), CV_8UC3);
        }
        
        Mat imgHSV;
        cvtColor(img, imgHSV, COLOR_BGR2HSV);
        
        for (size_t i = 0; i < myColors.size(); i++) {
            Scalar lower(myColors[i][0], myColors[i][1], myColors[i][2]);
            Scalar upper(myColors[i][3], myColors[i][4], myColors[i][5]);
            
            Mat mask;
            inRange(imgHSV, lower, upper, mask);
            
            vector<vector<Point>> contours;
            findContours(mask, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
            
            for (const auto& cnt : contours) {
                double area = contourArea(cnt);
                if (area > 500) {
                    Moments m = moments(cnt);
                    int cx = m.m10 / m.m00;
                    int cy = m.m01 / m.m00;
                    circle(imgCanvas, Point(cx, cy), 10, myColorValues[i], -1);
                }
            }
        }
        
        Mat imgResult;
        addWeighted(img, 0.5, imgCanvas, 0.5, 0, imgResult);
        
        imshow("虚拟画师", imgResult);
        
        if (waitKey(1) == 27) break;
    }
    
    cap.release();
    destroyAllWindows();
    cout << "虚拟画师结束" << endl;
}

} // namespace opencvdemo