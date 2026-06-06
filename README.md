# OpenCV 图像识别学习项目

这是一个结构化的 OpenCV 图像识别示例项目，覆盖图像读取、基本功能、调整裁剪、绘制形状、透视变形、颜色检测、轮廓检测、人脸检测以及三个实战项目。项目使用 CMake 构建，通过交互式菜单运行各个示例。

示例尽量使用初学者容易理解的实际场景，比如读取摄像头、播放视频、检测人脸、扫描文档、识别车牌。每个示例都建议先运行，再回到源码里改一两个参数，重新构建后观察效果变化。

## 已实现模块

- 第1章：读取图像、视频和摄像头
- 第2章：基本功能（灰度转换、模糊、Canny边缘检测、膨胀腐蚀）
- 第3章：调整大小和裁剪
- 第4章：绘制形状和文字
- 第5章：透视变形
- 第6章：颜色检测（HSV颜色空间）
- 第7章：形状/轮廓检测
- 第8章：人脸检测（Haar Cascade）
- 项目1：虚拟画师（摄像头实时绘制）
- 项目2：文档扫描仪（透视矫正）
- 项目3：车牌检测器

## 示例风格

项目中的示例刻意使用通俗命名，减少抽象变量名：

- 图像读取：用摄像头、视频文件演示 OpenCV 的基本输入能力。
- 基本功能：用灰度、模糊、边缘检测演示图像预处理流程。
- 绘制形状：用直线、矩形、圆形、文字演示 OpenCV 的绘图能力。
- 颜色检测：用 HSV 颜色空间演示如何检测特定颜色的物体。
- 轮廓检测：用三角形、矩形、圆形演示形状识别。
- 人脸检测：用 Haar Cascade 分类器演示人脸定位。
- 虚拟画师：用彩色物体在摄像头画面中实时绘制轨迹。
- 文档扫描仪：用轮廓检测和透视变换演示文档矫正。
- 车牌检测器：用 Haar Cascade 演示车牌定位。

## 构建运行

推荐使用脚本构建：

```bash
cmake -S . -B cmake-build-debug
cmake --build cmake-build-debug
./cmake-build-debug/opencvbase
```

也可以手动执行：

```bash
cd cmake-build-debug
cmake ..
ninja
./opencvbase
```

## 项目结构

```text
.
├── CMakeLists.txt                              # CMake 构建配置
├── README.md                                   # 项目说明
├── main.cpp                                    # 程序入口
├── test.jpg                                    # 测试图像
├── shapes.jpg                                  # 形状检测测试图像
├── document.jpg                                # 文档扫描测试图像
├── car.jpg                                     # 车牌检测测试图像
├── test.mp4                                    # 测试视频
├── include/                                    # 头文件目录
│   ├── OpenCVExample.h                        # 示例基类
│   ├── OpenCVLearningApp.h                    # 应用类声明
│   ├── ExampleManager.h                       # 示例管理器声明
│   ├── ImageReading.h                         # 读取图像、视频和摄像头
│   ├── BasicOperations.h                      # 基本功能
│   ├── ResizeCrop.h                           # 调整大小和裁剪
│   ├── DrawingShapes.h                        # 绘制形状和文字
│   ├── PerspectiveTransform.h                 # 透视变形
│   ├── ColorDetection.h                       # 颜色检测
│   ├── ContourDetection.h                     # 形状/轮廓检测
│   ├── FaceDetection.h                        # 人脸检测
│   ├── VirtualPainter.h                       # 虚拟画师项目
│   ├── DocumentScanner.h                      # 文档扫描仪项目
│   └── LicensePlateDetector.h                 # 车牌检测器项目
└── src/                                        # 源文件目录
    ├── OpenCVLearningApp.cpp                  # 应用类实现
    ├── ExampleManager.cpp                     # 示例管理器实现
    ├── ImageReading.cpp                       # 读取图像、视频和摄像头
    ├── BasicOperations.cpp                    # 基本功能
    ├── ResizeCrop.cpp                         # 调整大小和裁剪
    ├── DrawingShapes.cpp                      # 绘制形状和文字
    ├── PerspectiveTransform.cpp               # 透视变形
    ├── ColorDetection.cpp                     # 颜色检测
    ├── ContourDetection.cpp                   # 形状/轮廓检测
    ├── FaceDetection.cpp                      # 人脸检测
    ├── VirtualPainter.cpp                     # 虚拟画师项目
    ├── DocumentScanner.cpp                    # 文档扫描仪项目
    └── LicensePlateDetector.cpp               # 车牌检测器项目
```

拆分原则：

- `main.cpp` 只作为程序入口。
- `include/` 目录存放所有头文件声明。
- `src/` 目录存放所有源文件实现。
- CMakeLists.txt 使用 `file(GLOB_RECURSE ...)` 自动收集 src 目录下的所有 .cpp 文件。
- `ExampleManager` 统一管理所有示例的创建和调度。
- 每个示例继承 `OpenCVExample` 基类，实现 `run()` 方法。

## 菜单

### 主菜单

```text
╔════════════════════════════════════════╗
║     OpenCV 图像识别学习项目 v2.0      ║
╠════════════════════════════════════════╣
║  1. 读取图像、视频和摄像头             ║
║  2. 基本功能（灰度、模糊、边缘检测）   ║
║  3. 调整大小和裁剪                    ║
║  4. 绘制形状和文字                    ║
║  5. 透视变形                          ║
║  6. 颜色检测                          ║
║  7. 形状/轮廓检测                     ║
║  8. 人脸检测                          ║
║  9. 虚拟画师                          ║
║  a. 文档扫描仪                        ║
║  b. 车牌检测器                        ║
║  0. 退出                              ║
╚════════════════════════════════════════╝
```

每个示例运行结束后按 Enter 返回主菜单。

## 各章节知识点

### 读取图像、视频和摄像头

| 知识点 | 说明 |
|---|---|
| `imread()` | 从文件读取图像 |
| `VideoCapture` | 打开视频文件或摄像头 |
| `imshow()` | 显示图像 |
| `waitKey()` | 等待按键输入 |
| 多路径尝试 | 自动尝试多个路径加载文件 |

### 第2章 - 基本功能

| 知识点 | 说明 |
|---|---|
| `cvtColor()` | 颜色空间转换（BGR → Gray） |
| `GaussianBlur()` | 高斯模糊降噪 |
| `Canny()` | Canny 边缘检测 |
| `dilate()` | 膨胀操作，扩大边缘 |
| `erode()` | 腐蚀操作，缩小边缘 |
| `getStructuringElement()` | 创建形态学操作核 |

### 第3章 - 调整大小和裁剪

| 知识点 | 说明 |
|---|---|
| `resize()` | 调整图像尺寸 |
| `Rect()` | 定义矩形区域 |
| 图像裁剪 | 使用 ROI (Region of Interest) |

### 绘制形状和文字

| 知识点 | 说明 |
|---|---|
| `line()` | 绘制直线 |
| `rectangle()` | 绘制矩形 |
| `circle()` | 绘制圆形 |
| `putText()` | 添加文字 |

### 第5章 - 透视变形

| 知识点 | 说明 |
|---|---|
| `getPerspectiveTransform()` | 计算透视变换矩阵 |
| `warpPerspective()` | 应用透视变换 |
| 四点映射 | 从源图像四角映射到目标四角 |

### 颜色检测

| 知识点 | 说明 |
|---|---|
| HSV 颜色空间 | 比 BGR 更适合颜色检测 |
| `inRange()` | 创建颜色掩码 |
| `bitwise_and()` | 应用掩码提取颜色区域 |

### 形状/轮廓检测

| 知识点 | 说明 |
|---|---|
| `findContours()` | 查找轮廓 |
| `contourArea()` | 计算轮廓面积 |
| `approxPolyDP()` | 多边形近似 |
| `boundingRect()` | 获取边界矩形 |
| 形状识别 | 根据边数判断三角形、矩形、圆形 |

### 人脸检测

| 知识点 | 说明 |
|---|---|
| Haar Cascade | 经典的人脸检测分类器 |
| `CascadeClassifier` | 加载分类器模型 |
| `detectMultiScale()` | 多尺度检测 |
| 灰度转换 | 人脸检测需要灰度图像 |

### 虚拟画师

| 知识点 | 说明 |
|---|---|
| 实时摄像头处理 | 每帧检测颜色并绘制 |
| 颜色追踪 | 检测特定颜色的物体位置 |
| `Moments()` | 计算轮廓中心点 |
| `addWeighted()` | 合成摄像头画面和画布 |

### 文档扫描仪

| 知识点 | 说明 |
|---|---|
| 文档边界检测 | 找到最大的四边形轮廓 |
| 透视矫正 | 将倾斜文档变换为正面视角 |
| 图像保存 | `imwrite()` 保存扫描结果 |

### 车牌检测器

| 知识点 | 说明 |
|---|---|
| Haar Cascade 车牌检测 | 使用预训练的车牌分类器 |
| ROI 提取 | 从检测区域提取车牌图像 |
| 二值化 | `threshold()` 增强车牌文字 |

## 测试文件说明

| 文件 | 用途 |
|---|---|
| `test.jpg` | 基础功能测试图像（建议 640x480） |
| `shapes.jpg` | 形状检测测试图像（包含三角形、矩形、圆形） |
| `document.jpg` | 文档扫描测试图像（倾斜的文档照片） |
| `car.jpg` | 车牌检测测试图像（包含车牌的汽车照片） |
| `test.mp4` | 视频播放测试文件 |

可以使用项目根目录下的 `generate_test_images.py` 生成测试图像：

```bash
python3 generate_test_images.py
```

## 推荐学习顺序

1. 先运行第1章，理解图像、视频、摄像头的基本读取方式。
2. 再运行第2章，理解灰度转换、模糊、边缘检测等预处理操作。
3. 然后运行第3-4章，学习调整大小、裁剪、绘制形状。
4. 接着运行第5-7章，学习透视变换、颜色检测、轮廓检测。
5. 最后运行第8章和三个项目，体验人脸检测、虚拟画师、文档扫描仪、车牌检测器。
6. 每个示例都建议先运行，再修改源码里的参数（如颜色范围、阈值），重新构建后观察效果变化。

## 添加新示例

新增章节时：

1. 在 `examples/` 目录下创建新的 `ChapterX.h` 和 `ChapterX.cpp` 文件。
2. 继承 `OpenCVExample` 基类，实现 `run()` 方法。
3. 在 `examples/ExampleManager.cpp` 中注册新示例。
4. 更新 `CMakeLists.txt` 添加新源文件。
5. 重新构建运行。

示例代码模板：

```cpp
// ChapterX.h
#ifndef CHAPTERX_H
#define CHAPTERX_H

#include "OpenCVExample.h"

namespace opencvdemo {

class ChapterX : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "第X章 - 示例名称"; }
    char getKey() const override { return 'x'; }
};

} // namespace opencvdemo

#endif

// ChapterX.cpp
#include "ChapterX.h"
#include <opencv2/opencv.hpp>
#include <iostream>

using namespace cv;
using namespace std;

namespace opencvdemo {

void ChapterX::run() {
    cout << "\n=== " << getName() << " ===" << endl;
    
    // 实现示例逻辑
    Mat img = imread("../test.jpg");
    if (img.empty()) {
        cout << "无法加载图像" << endl;
        return;
    }
    
    imshow("示例", img);
    waitKey(0);
    destroyAllWindows();
}

} // namespace opencvdemo
```

## 依赖

- OpenCV 4.x（通过 Homebrew 安装：`brew install opencv`）
- CMake 3.10+
- C++17 或更高

## macOS 摄像头权限

在 macOS 上运行摄像头相关示例时，需要在「系统设置 > 隐私与安全性 > 相机」中授权终端或 IDE 的摄像头访问权限。