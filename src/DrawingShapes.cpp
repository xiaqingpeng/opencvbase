#include "DrawingShapes.h"
#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

namespace opencvdemo {

void DrawingShapes::run() {
    cout << "\n=== " << getName() << " ===" << endl;
    
    Mat img = Mat::zeros(512, 512, CV_8UC3);
    
    line(img, Point(0, 0), Point(512, 512), Scalar(0, 255, 0), 5);
    rectangle(img, Point(100, 100), Point(400, 400), Scalar(0, 0, 255), 3);
    circle(img, Point(256, 256), 100, Scalar(255, 0, 0), -1);
    putText(img, "OpenCV", Point(100, 480),
            FONT_HERSHEY_COMPLEX, 2, Scalar(255, 255, 255), 3);
    
    imshow("绘制形状和文字", img);
    cout << "显示绘制效果，按任意键退出..." << endl;
    waitKey(0);
    destroyAllWindows();
}

} // namespace opencvdemo