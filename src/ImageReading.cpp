#include "ImageReading.h"
#include <opencv2/opencv.hpp>
#include <iostream>
#include <vector>
#include <string>
#include <unistd.h>

using namespace cv;
using namespace std;

namespace opencvdemo {

void ImageReading::run() {
    cout << "\n=== " << getName() << " ===" << endl;
    
    char cwd[1024];
    if (getcwd(cwd, sizeof(cwd)) != NULL) {
        cout << "当前工作目录: \"" << cwd << "\"" << endl;
    }
    
    // 1. 读取图像
    cout << "\n尝试加载图像..." << endl;
    vector<string> imagePaths = {
        "../test.jpg",
        "./test.jpg",
        "test.jpg",
        "/Applications/qingpengxia/native_cpp_qt/opencv/opencvbase/test.jpg"
    };
    
    Mat img;
    for (const string& path : imagePaths) {
        img = imread(path);
        if (!img.empty()) {
            cout << "图像加载成功，尺寸: " << img.cols << "x" << img.rows << endl;
            break;
        }
    }
    
    if (img.empty()) {
        img = Mat::zeros(480, 640, CV_8UC3);
        putText(img, "Test Image", Point(200, 240),
                FONT_HERSHEY_SIMPLEX, 1, Scalar(255, 255, 255), 2);
        cout << "已创建测试图像" << endl;
    }
    
    cout << "显示图像中，按任意键继续..." << endl;
    imshow("图像", img);
    waitKey(0);
    destroyWindow("图像");
    cout << "图像显示完成" << endl;
    
    // 2. 读取视频
    cout << "\n尝试读取视频文件..." << endl;
    vector<string> videoPaths = {
        "../test.mp4",
        "./test.mp4",
        "test.mp4",
        "/Applications/qingpengxia/native_cpp_qt/opencv/opencvbase/test.mp4"
    };
    
    VideoCapture cap;
    bool videoFound = false;
    
    for (const string& path : videoPaths) {
        cap.open(path);
        if (cap.isOpened()) {
            cout << "视频文件找到: " << path << endl;
            videoFound = true;
            break;
        }
    }
    
    if (videoFound) {
        Mat frame;
        cout << "播放视频中，按 ESC 退出..." << endl;
        while (cap.read(frame)) {
            imshow("视频", frame);
            if (waitKey(20) == 27) break;
        }
        cap.release();
        destroyWindow("视频");
        cout << "视频播放完成" << endl;
    } else {
        cout << "未找到视频文件 test.mp4，跳过视频播放" << endl;
    }
    
    // 3. 摄像头
    cout << "\n尝试打开摄像头..." << endl;
    VideoCapture cap2(0);
    
    if (cap2.isOpened()) {
        Mat frame;
        cout << "摄像头预览中，按 ESC 退出..." << endl;
        while (true) {
            if (!cap2.read(frame)) break;
            imshow("摄像头", frame);
            if (waitKey(1) == 27) {
                cout << "用户按 ESC 退出" << endl;
                break;
            }
        }
        cap2.release();
        destroyWindow("摄像头");
        cout << "摄像头预览完成" << endl;
    } else {
        cout << "无法打开摄像头（可能需要在系统设置中授权相机权限）" << endl;
    }
}

} // namespace opencvdemo