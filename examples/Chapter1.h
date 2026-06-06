#ifndef CHAPTER1_H
#define CHAPTER1_H

#include "OpenCVExample.h"

namespace opencvdemo {

class Chapter1 : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "第1章 - 读取图像、视频和摄像头"; }
    char getKey() const override { return '1'; }
};

} // namespace opencvdemo

#endif