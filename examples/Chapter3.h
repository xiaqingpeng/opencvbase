#ifndef CHAPTER3_H
#define CHAPTER3_H

#include "OpenCVExample.h"

namespace opencvdemo {

class Chapter3 : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "第3章 - 调整大小和裁剪"; }
    char getKey() const override { return '3'; }
};

} // namespace opencvdemo

#endif