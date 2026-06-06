#ifndef PROJECT2_H
#define PROJECT2_H

#include "OpenCVExample.h"

namespace opencvdemo {

class Project2 : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "项目2 - 文档扫描仪"; }
    char getKey() const override { return 'a'; }
};

} // namespace opencvdemo

#endif