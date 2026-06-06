#ifndef PERSPECTIVETRANSFORM_H
#define PERSPECTIVETRANSFORM_H

#include "OpenCVExample.h"

namespace opencvdemo {

class PerspectiveTransform : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "透视变形"; }
    char getKey() const override { return '5'; }
};

} // namespace opencvdemo

#endif