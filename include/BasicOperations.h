#ifndef BASIC_OPERATIONS_H
#define BASIC_OPERATIONS_H

#include "OpenCVExample.h"

namespace opencvdemo {

class BasicOperations : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "基本功能（灰度、模糊、边缘检测）"; }
    char getKey() const override { return '2'; }
};

} // namespace opencvdemo

#endif