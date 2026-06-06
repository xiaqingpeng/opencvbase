#ifndef VIRTUAL_PAINTER_H
#define VIRTUAL_PAINTER_H

#include "OpenCVExample.h"

namespace opencvdemo {

class VirtualPainter : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "虚拟画师"; }
    char getKey() const override { return '9'; }
};

} // namespace opencvdemo

#endif