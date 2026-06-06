#ifndef PROJECT1_H
#define PROJECT1_H

#include "OpenCVExample.h"

namespace opencvdemo {

class Project1 : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "项目1 - 虚拟画师"; }
    char getKey() const override { return '9'; }
};

} // namespace opencvdemo

#endif