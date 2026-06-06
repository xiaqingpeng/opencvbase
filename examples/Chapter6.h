#ifndef CHAPTER6_H
#define CHAPTER6_H

#include "OpenCVExample.h"

namespace opencvdemo {

class Chapter6 : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "第6章 - 颜色检测"; }
    char getKey() const override { return '6'; }
};

} // namespace opencvdemo

#endif