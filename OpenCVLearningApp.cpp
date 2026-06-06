#include "OpenCVLearningApp.h"
#include <iostream>
#include <limits>

using namespace std;

namespace opencvdemo {

OpenCVLearningApp::OpenCVLearningApp() {
    exampleManager_ = new ExampleManager();
}

OpenCVLearningApp::~OpenCVLearningApp() {
    delete exampleManager_;
}

void OpenCVLearningApp::run() const {
    while (true) {
        cout << "\033[2J\033[H";
        exampleManager_->showMenu();
        
        char choice;
        cin >> choice;
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
        
        if (choice == '0') {
            cout << "\n感谢使用！再见！" << endl;
            break;
        }
        
        exampleManager_->runExample(choice);
        
        cout << "\n按 Enter 返回主菜单...";
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

} // namespace opencvdemo