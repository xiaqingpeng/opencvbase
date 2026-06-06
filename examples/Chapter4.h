#ifndef CHAPTER4_H
#define CHAPTER4_H

#include "OpenCVExample.h"

namespace opencvdemo {

class Chapter4 : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "第4章 - 绘制形状和文字"; }
    char getKey() const override { return '4'; }
};

} // namespace opencvdemo

#endif