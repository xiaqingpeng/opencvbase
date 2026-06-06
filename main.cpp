#include <iostream>
#include <opencv2/opencv.hpp>
#include <opencv2/objdetect.hpp>
#include <vector>
#include <string>
#include <filesystem>

using namespace cv;
using namespace std;
namespace fs = filesystem;

// 全局常量定义
const string WINDOW_NAME = "OpenCV 图像识别";
const Size DEFAULT_RESIZE_SIZE = Size(640, 480);
const double ESCAPE_KEY = 27;

// 前向声明
class OpenCVLearning {
private:
    CascadeClassifier faceCascade;
    CascadeClassifier plateCascade;
    bool initFaceDetector();
    bool initPlateDetector();
    Mat preprocessImage(const Mat& img);
    vector<vector<Point>> getContours(const Mat& img);

public:
    OpenCVLearning();
    ~OpenCVLearning();

    // 基础功能
    void readImageVideoCamera();
    void basicFunctions();
    void resizeAndCrop();
    void drawShapesText();
    void perspectiveTransform();
    void colorDetection();
    void shapeContourDetection();
    void faceDetection();

    // 项目
    void virtualPainter();
    void documentScanner();
    void licensePlateDetector();

    // 辅助函数
    static Mat loadImage(const string& filename);
    static bool showImage(const string& name, const Mat& img, int delay = 0);
};

// 辅助函数实现
Mat OpenCVLearning::loadImage(const string& filename) {
    Mat img = imread(filename);
    if (img.empty()) {
        cout << "警告: 无法读取图像文件 " << filename << endl;

        // 尝试创建测试图像
        if (filename == "../test.jpg") {
            img = Mat::zeros(480, 640, CV_8UC3);
            putText(img, "Test Image", Point(200, 240),
                    FONT_HERSHEY_SIMPLEX, 1, Scalar(255, 255, 255), 2);
            cout << "已创建测试图像" << endl;
        }
    }
    return img;
}

bool OpenCVLearning::showImage(const string& name, const Mat& img, int delay) {
    if (img.empty()) {
        cout << "无法显示空图像: " << name << endl;
        return false;
    }
    imshow(name, img);
    return waitKey(delay) != ESCAPE_KEY;
}

OpenCVLearning::OpenCVLearning() {
    initFaceDetector();
    initPlateDetector();
}

OpenCVLearning::~OpenCVLearning() {
    destroyAllWindows();
}

bool OpenCVLearning::initFaceDetector() {
    vector<string> paths = {
        "/opt/homebrew/opt/opencv/share/opencv4/haarcascades/haarcascade_frontalface_default.xml",
        "/usr/share/opencv4/haarcascades/haarcascade_frontalface_default.xml",
        "haarcascade_frontalface_default.xml"
    };

    for (const auto& path : paths) {
        if (faceCascade.load(path)) {
            cout << "人脸检测器加载成功: " << path << endl;
            return true;
        }
    }

    cout << "警告: 无法加载人脸检测器" << endl;
    return false;
}

bool OpenCVLearning::initPlateDetector() {
    vector<string> paths = {
        "/opt/homebrew/opt/opencv/share/opencv4/haarcascades/haarcascade_russian_plate_number.xml",
        "/usr/share/opencv4/haarcascades/haarcascade_russian_plate_number.xml",
        "haarcascade_russian_plate_number.xml"
    };

    for (const auto& path : paths) {
        if (plateCascade.load(path)) {
            cout << "车牌检测器加载成功: " << path << endl;
            return true;
        }
    }

    cout << "警告: 无法加载车牌检测器" << endl;
    return false;
}

Mat OpenCVLearning::preprocessImage(const Mat& img) {
    Mat processed;
    GaussianBlur(img, processed, Size(5, 5), 3);
    return processed;
}

vector<vector<Point>> OpenCVLearning::getContours(const Mat& img) {
    Mat gray, blur, canny;
    cvtColor(img, gray, COLOR_BGR2GRAY);
    GaussianBlur(gray, blur, Size(3, 3), 3);
    Canny(blur, canny, 50, 150);

    vector<vector<Point>> contours;
    findContours(canny, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);
    return contours;
}

void OpenCVLearning::readImageVideoCamera() {
    cout << "\n=== 第1章 - 读取图像、视频和摄像头 ===" << endl;

    // 1. 读取图像
    Mat img = loadImage("../test.jpg");
    if (!img.empty()) {
        showImage("图像", img);
        destroyWindow("图像");
    }

    // 2. 读取视频
    VideoCapture cap("test.mp4");
    if (cap.isOpened()) {
        Mat frame;
        cout << "播放视频中，按 ESC 退出..." << endl;
        while (cap.read(frame)) {
            if (!showImage("视频", frame, 20)) break;
        }
        cap.release();
        destroyWindow("视频");
    } else {
        cout << "未找到视频文件 test.mp4" << endl;
    }

    // 3. 摄像头
    cap.open(0);
    if (cap.isOpened()) {
        Mat frame;
        cout << "摄像头预览中，按 ESC 退出..." << endl;
        while (cap.read(frame)) {
            if (!showImage("摄像头", frame, 1)) break;
        }
        cap.release();
        destroyWindow("摄像头");
    } else {
        cout << "无法打开摄像头" << endl;
    }
}

void OpenCVLearning::basicFunctions() {
    cout << "\n=== 第2章 - 基本功能 ===" << endl;

    Mat img = loadImage("../test.jpg");
    if (img.empty()) return;

    Mat gray, blur_img, canny, dilate_img, erode_img;

    cvtColor(img, gray, COLOR_BGR2GRAY);
    GaussianBlur(img, blur_img, Size(7, 7), 5);
    Canny(blur_img, canny, 50, 150);

    Mat kernel = getStructuringElement(MORPH_RECT, Size(5, 5));
    dilate(canny, dilate_img, kernel);
    erode(dilate_img, erode_img, kernel);

    // 显示所有结果
    vector<pair<string, Mat>> results = {
        {"原图", img}, {"灰度", gray}, {"模糊", blur_img},
        {"边缘", canny}, {"膨胀", dilate_img}, {"腐蚀", erode_img}
    };

    for (const auto& [name, mat] : results) {
        imshow(name, mat);
    }

    waitKey(0);
    destroyAllWindows();
}

void OpenCVLearning::resizeAndCrop() {
    cout << "\n=== 第3章 - 调整大小和裁剪 ===" << endl;

    Mat img = loadImage("../test.jpg");
    if (img.empty()) return;

    cout << "原始尺寸: " << img.size() << endl;

    Mat imgResize;
    resize(img, imgResize, DEFAULT_RESIZE_SIZE);
    cout << "调整后尺寸: " << imgResize.size() << endl;

    // 安全的裁剪
    int cropHeight = min(200, img.rows - 100);
    int cropWidth = min(200, img.cols - 200);
    Mat imgCropped = img(Range(100, 100 + cropHeight), Range(200, 200 + cropWidth));

    imshow("原图", img);
    imshow("调整大小", imgResize);
    imshow("裁剪", imgCropped);

    waitKey(0);
    destroyAllWindows();
}

void OpenCVLearning::drawShapesText() {
    cout << "\n=== 第4章 - 绘制形状和文字 ===" << endl;

    Mat img = Mat::zeros(512, 512, CV_8UC3);

    // 绘制各种形状
    circle(img, Point(256, 256), 100, Scalar(0, 0, 255), -1);  // 填充圆
    rectangle(img, Point(100, 100), Point(412, 412), Scalar(0, 255, 0), 3);
    line(img, Point(0, 0), Point(512, 512), Scalar(255, 0, 0), 2);

    // 添加文字
    putText(img, "OpenCV Learning", Point(150, 450),
            FONT_HERSHEY_SIMPLEX, 1, Scalar(255, 255, 255), 2);
    putText(img, "Press any key to continue", Point(150, 500),
            FONT_HERSHEY_SIMPLEX, 0.5, Scalar(200, 200, 200), 1);

    showImage("绘制形状和文字", img);
    destroyWindow("绘制形状和文字");
}

void OpenCVLearning::perspectiveTransform() {
    cout << "\n=== 第5章 - 透视变形 ===" << endl;

    Mat img = loadImage("../test.jpg");
    if (img.empty()) return;

    float w = 400, h = 500;
    // 这里需要根据实际图像调整坐标
    Point2f src[4] = {Point2f(100, 100), Point2f(400, 100),
                      Point2f(100, 400), Point2f(400, 400)};
    Point2f dst[4] = {Point2f(0, 0), Point2f(w, 0),
                      Point2f(0, h), Point2f(w, h)};

    Mat matrix = getPerspectiveTransform(src, dst);
    Mat imgOutput;
    warpPerspective(img, imgOutput, matrix, Point(w, h));

    imshow("原图", img);
    imshow("透视变换", imgOutput);

    waitKey(0);
    destroyAllWindows();
}

void OpenCVLearning::colorDetection() {
    cout << "\n=== 第6章 - 颜色检测 ===" << endl;

    Mat img = loadImage("../test.jpg");
    if (img.empty()) return;

    Mat imgHSV;
    cvtColor(img, imgHSV, COLOR_BGR2HSV);

    // 红色范围（HSV色彩空间）
    vector<pair<Scalar, Scalar>> colorRanges = {
        {Scalar(0, 120, 70), Scalar(10, 255, 255)},   // 红色下半部分
        {Scalar(170, 120, 70), Scalar(180, 255, 255)} // 红色上半部分
    };

    Mat mask, imgResult;
    inRange(imgHSV, colorRanges[0].first, colorRanges[0].second, mask);

    Mat mask2;
    inRange(imgHSV, colorRanges[1].first, colorRanges[1].second, mask2);
    mask = mask | mask2;

    bitwise_and(img, img, imgResult, mask);

    imshow("原图", img);
    imshow("颜色检测结果", imgResult);

    waitKey(0);
    destroyAllWindows();
}

void OpenCVLearning::shapeContourDetection() {
    cout << "\n=== 第7章 - 形状/轮廓检测 ===" << endl;

    Mat img = loadImage("../shapes.jpg");
    if (img.empty()) {
        // 创建示例图像
        img = Mat::zeros(512, 512, CV_8UC3);
        circle(img, Point(150, 150), 60, Scalar(255, 0, 0), -1);
        rectangle(img, Point(300, 80), Point(450, 230), Scalar(0, 255, 0), -1);
        ellipse(img, Point(380, 380), Size(80, 50), 0, 0, 360, Scalar(0, 0, 255), -1);
        cout << "创建示例图像用于轮廓检测" << endl;
    }

    Mat imgGray, imgCanny;
    cvtColor(img, imgGray, COLOR_BGR2GRAY);
    GaussianBlur(imgGray, imgGray, Size(3, 3), 3);
    Canny(imgGray, imgCanny, 50, 150);

    vector<vector<Point>> contours = getContours(img);
    Mat imgContours = img.clone();

    for (size_t i = 0; i < contours.size(); i++) {
        double area = contourArea(contours[i]);
        if (area > 1000) {
            drawContours(imgContours, contours, i, Scalar(0, 255, 255), 2);

            vector<Point> approx;
            approxPolyDP(contours[i], approx,
                        0.02 * arcLength(contours[i], true), true);

            string shape;
            if (approx.size() == 3) shape = "Triangle";
            else if (approx.size() == 4) shape = "Rectangle";
            else if (approx.size() > 6) shape = "Circle";
            else shape = "Polygon";

            if (!approx.empty()) {
                putText(imgContours, shape, approx[0],
                        FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 0, 0), 1);
            }
        }
    }

    imshow("原图", img);
    imshow("轮廓检测", imgContours);

    waitKey(0);
    destroyAllWindows();
}

void OpenCVLearning::faceDetection() {
    cout << "\n=== 第8章 - 人脸检测 ===" << endl;

    if (!initFaceDetector()) {
        cout << "人脸检测器未初始化，跳过此功能" << endl;
        return;
    }

    VideoCapture cap(0);
    if (!cap.isOpened()) {
        cout << "无法打开摄像头" << endl;
        return;
    }

    Mat frame;
    cout << "人脸检测中，按 ESC 退出..." << endl;

    while (cap.read(frame)) {
        flip(frame, frame, 1);  // 镜像显示

        Mat imgGray;
        cvtColor(frame, imgGray, COLOR_BGR2GRAY);

        vector<Rect> faces;
        faceCascade.detectMultiScale(imgGray, faces, 1.1, 4,
                                     CASCADE_SCALE_IMAGE, Size(30, 30));

        for (const auto& face : faces) {
            rectangle(frame, face, Scalar(0, 255, 0), 2);
            putText(frame, "Face", Point(face.x, face.y - 5),
                    FONT_HERSHEY_SIMPLEX, 0.5, Scalar(0, 255, 0), 1);
        }

        // 显示检测数量
        string info = "Faces detected: " + to_string(faces.size());
        putText(frame, info, Point(10, 30), FONT_HERSHEY_SIMPLEX, 0.7, Scalar(0, 255, 0), 1);

        if (!showImage("人脸检测", frame, 1)) break;
    }

    cap.release();
    destroyWindow("人脸检测");
}

void OpenCVLearning::virtualPainter() {
    cout << "\n=== 项目1 - 虚拟画师 ===" << endl;
    cout << "使用红色物体在摄像头前绘画" << endl;
    cout << "按 ESC 退出" << endl;

    VideoCapture cap(0);
    if (!cap.isOpened()) {
        cout << "无法打开摄像头" << endl;
        return;
    }

    Mat canvas;
    cap.read(canvas);
    canvas = Mat::zeros(canvas.size(), CV_8UC3);

    while (true) {
        Mat frame;
        cap.read(frame);
        flip(frame, frame, 1);

        Mat imgHSV;
        cvtColor(frame, imgHSV, COLOR_BGR2HSV);

        // 红色范围
        Scalar lower1(0, 120, 70), upper1(10, 255, 255);
        Scalar lower2(170, 120, 70), upper2(180, 255, 255);

        Mat mask1, mask2;
        inRange(imgHSV, lower1, upper1, mask1);
        inRange(imgHSV, lower2, upper2, mask2);
        Mat mask = mask1 | mask2;

        // 形态学操作去除噪点
        Mat kernel = getStructuringElement(MORPH_RECT, Size(5, 5));
        morphologyEx(mask, mask, MORPH_OPEN, kernel);
        morphologyEx(mask, mask, MORPH_CLOSE, kernel);

        vector<vector<Point>> contours;
        findContours(mask, contours, RETR_EXTERNAL, CHAIN_APPROX_SIMPLE);

        if (!contours.empty()) {
            auto largest = max_element(contours.begin(), contours.end(),
                [](const vector<Point>& a, const vector<Point>& b) {
                    return contourArea(a) < contourArea(b);
                });

            if (contourArea(*largest) > 500) {
                Moments m = moments(*largest);
                if (m.m00 != 0) {
                    Point p(static_cast<int>(m.m10/m.m00),
                           static_cast<int>(m.m01/m.m00));
                    circle(canvas, p, 8, Scalar(0, 0, 255), -1);
                }
            }
        }

        // 混合显示
        Mat combined;
        addWeighted(frame, 0.5, canvas, 0.5, 0, combined);

        imshow("摄像头", combined);
        imshow("画布", canvas);

        if (waitKey(1) == ESCAPE_KEY) break;
    }

    cap.release();
    destroyAllWindows();
}

void OpenCVLearning::documentScanner() {
    cout << "\n=== 项目2 - 文档扫描仪 ===" << endl;

    Mat img = loadImage("../document.jpg");
    if (img.empty()) {
        cout << "请提供文档扫描图像 document.jpg" << endl;
        return;
    }

    Mat imgGray, imgBlur, imgCanny;
    cvtColor(img, imgGray, COLOR_BGR2GRAY);
    GaussianBlur(imgGray, imgBlur, Size(5, 5), 3);
    Canny(imgBlur, imgCanny, 50, 150);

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

        // 重新排序点
        for (int i = 0; i < 4; i++) {
            src[i] = biggest[i];
        }

        Mat matrix = getPerspectiveTransform(src, dst);
        Mat imgOutput;
        warpPerspective(img, imgOutput, matrix, Point(w, h));

        imshow("原图", img);
        imshow("扫描结果", imgOutput);

        // 可选：保存结果
        imwrite("scanned_document.jpg", imgOutput);
        cout << "扫描结果已保存为 scanned_document.jpg" << endl;
    } else {
        cout << "未检测到文档边界" << endl;
        imshow("原图", img);
    }

    waitKey(0);
    destroyAllWindows();
}

void OpenCVLearning::licensePlateDetector() {
    cout << "\n=== 项目3 - 车牌检测器 ===" << endl;

    if (!initPlateDetector()) {
        cout << "车牌检测器未初始化，跳过此功能" << endl;
        return;
    }

    Mat img = loadImage("../car.jpg");
    if (img.empty()) {
        cout << "请提供汽车图像 car.jpg" << endl;
        return;
    }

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

        // 增强车牌区域显示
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

// 主程序
// 主程序（修复版）
int main() {
    OpenCVLearning app;
    int choice;

    while (true) {
        cout << "\n╔════════════════════════════════════════╗" << endl;
        cout << "║     OpenCV 图像识别学习项目 v2.0      ║" << endl;
        cout << "╠════════════════════════════════════════╣" << endl;
        cout << "║  1. 第1章 - 读取图像、视频和摄像头    ║" << endl;
        cout << "║  2. 第2章 - 基本功能                  ║" << endl;
        cout << "║  3. 第3章 - 调整大小和裁剪            ║" << endl;
        cout << "║  4. 第4章 - 绘制形状和文字            ║" << endl;
        cout << "║  5. 第5章 - 透视变形                  ║" << endl;
        cout << "║  6. 第6章 - 颜色检测                  ║" << endl;
        cout << "║  7. 第7章 - 形状/轮廓检测             ║" << endl;
        cout << "║  8. 第8章 - 人脸检测                  ║" << endl;
        cout << "║  9. 项目1 - 虚拟画师                  ║" << endl;
        cout << "║ 10. 项目2 - 文档扫描仪                ║" << endl;
        cout << "║ 11. 项目3 - 车牌检测器                ║" << endl;
        cout << "║  0. 退出                              ║" << endl;
        cout << "╚════════════════════════════════════════╝" << endl;
        cout << "请输入选择 (0-11): ";

        // 修复1: 检查输入是否有效
        if (!(cin >> choice)) {
            cin.clear();  // 清除错误状态
            cin.ignore(numeric_limits<streamsize>::max(), '\n');  // 清空缓冲区
            cout << "请输入有效的数字！" << endl;
            continue;
        }

        // 修复2: 函数映射表
        using Func = void (OpenCVLearning::*)();
        vector<pair<int, Func>> functions = {
            {1, &OpenCVLearning::readImageVideoCamera},
            {2, &OpenCVLearning::basicFunctions},
            {3, &OpenCVLearning::resizeAndCrop},
            {4, &OpenCVLearning::drawShapesText},
            {5, &OpenCVLearning::perspectiveTransform},
            {6, &OpenCVLearning::colorDetection},
            {7, &OpenCVLearning::shapeContourDetection},
            {8, &OpenCVLearning::faceDetection},
            {9, &OpenCVLearning::virtualPainter},
            {10, &OpenCVLearning::documentScanner},
            {11, &OpenCVLearning::licensePlateDetector}
        };

        if (choice == 0) {
            cout << "感谢使用！再见！" << endl;
            break;
        }

        bool found = false;
        for (const auto& [num, func] : functions) {
            if (choice == num) {
                (app.*func)();
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "无效选择，请重新输入 (0-11)！" << endl;
        }

        // 修复3: 清空输入缓冲区，等待用户按回车
        cout << "\n按 Enter 返回主菜单...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        cin.get();
    }

    return 0;
}