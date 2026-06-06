#ifndef CHAPTER2_H
#define CHAPTER2_H

#include "OpenCVExample.h"

namespace opencvdemo {

class Chapter2 : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "第2章 - 基本功能"; }
    char getKey() const override { return '2'; }
};

} // namespace opencvdemo

#endif