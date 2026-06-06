#include "ExampleManager.h"
#include "Chapter1.h"
#include "Chapter2.h"
#include "Chapter3.h"
#include "Chapter4.h"
#include "Chapter5.h"
#include "Chapter6.h"
#include "Chapter7.h"
#include "Chapter8.h"
#include "Project1.h"
#include "Project2.h"
#include "Project3.h"
#include <iostream>

using namespace std;

namespace opencvdemo {

ExampleManager::ExampleManager() {
    examples_['1'] = make_unique<Chapter1>();
    examples_['2'] = make_unique<Chapter2>();
    examples_['3'] = make_unique<Chapter3>();
    examples_['4'] = make_unique<Chapter4>();
    examples_['5'] = make_unique<Chapter5>();
    examples_['6'] = make_unique<Chapter6>();
    examples_['7'] = make_unique<Chapter7>();
    examples_['8'] = make_unique<Chapter8>();
    examples_['9'] = make_unique<Project1>();
    examples_['a'] = make_unique<Project2>();
    examples_['b'] = make_unique<Project3>();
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