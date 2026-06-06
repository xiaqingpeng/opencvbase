#ifndef DRAWINGSHAPES_H
#define DRAWINGSHAPES_H

#include "OpenCVExample.h"

namespace opencvdemo {

class DrawingShapes : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "绘制形状和文字"; }
    char getKey() const override { return '4'; }
};

} // namespace opencvdemo

#endif