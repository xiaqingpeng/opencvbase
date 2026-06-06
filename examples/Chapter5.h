#ifndef CHAPTER5_H
#define CHAPTER5_H

#include "OpenCVExample.h"

namespace opencvdemo {

class Chapter5 : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "第5章 - 透视变形"; }
    char getKey() const override { return '5'; }
};

} // namespace opencvdemo

#endif