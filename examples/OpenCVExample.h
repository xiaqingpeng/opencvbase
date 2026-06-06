#ifndef OPENCV_EXAMPLE_H
#define OPENCV_EXAMPLE_H

#include <string>

namespace opencvdemo {

class OpenCVExample {
public:
    virtual ~OpenCVExample() = default;
    virtual void run() = 0;
    virtual std::string getName() const = 0;
    virtual char getKey() const = 0;
};

} // namespace opencvdemo

#endif