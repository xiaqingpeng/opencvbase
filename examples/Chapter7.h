#ifndef CHAPTER7_H
#define CHAPTER7_H

#include "OpenCVExample.h"

namespace opencvdemo {

class Chapter7 : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "第7章 - 形状/轮廓检测"; }
    char getKey() const override { return '7'; }
};

} // namespace opencvdemo

#endif