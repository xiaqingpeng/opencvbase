#include "ExampleManager.h"
#include "ImageReading.h"
#include "BasicOperations.h"
#include "ResizeCrop.h"
#include "DrawingShapes.h"
#include "PerspectiveTransform.h"
#include "ColorDetection.h"
#include "ContourDetection.h"
#include "FaceDetection.h"
#include "VirtualPainter.h"
#include "DocumentScanner.h"
#include "LicensePlateDetector.h"
#include <iostream>

using namespace std;

namespace opencvdemo {

ExampleManager::ExampleManager() {
    examples_['1'] = make_unique<ImageReading>();
    examples_['2'] = make_unique<BasicOperations>();
    examples_['3'] = make_unique<ResizeCrop>();
    examples_['4'] = make_unique<DrawingShapes>();
    examples_['5'] = make_unique<PerspectiveTransform>();
    examples_['6'] = make_unique<ColorDetection>();
    examples_['7'] = make_unique<ContourDetection>();
    examples_['8'] = make_unique<FaceDetection>();
    examples_['9'] = make_unique<VirtualPainter>();
    examples_['a'] = make_unique<DocumentScanner>();
    examples_['b'] = make_unique<LicensePlateDetector>();
}

ExampleManager::~ExampleManager() = default;

void ExampleManager::runExample(char key) {
    auto it = examples_.find(key);
    if (it != examples_.end()) {
        it->second->run();
    } else {
        cout << "无效选择: " << key << endl;
    }
}

void ExampleManager::showMenu() const {
    cout << "\n╔════════════════════════════════════════╗\n";
    cout << "║     OpenCV 图像识别学习项目 v2.0      ║\n";
    cout << "╠════════════════════════════════════════╣\n";
    
    for (const auto& pair : examples_) {
        cout << "║  " << pair.first << ". " << pair.second->getName();
        size_t padding = max(0, 33 - (int)pair.second->getName().length() - 4);
        cout << string(padding, ' ') << "║\n";
    }
    
    cout << "║  0. 退出                              ║\n";
    cout << "╚════════════════════════════════════════╝\n";
    cout << "请输入选择: ";
}

} // namespace opencvdemo