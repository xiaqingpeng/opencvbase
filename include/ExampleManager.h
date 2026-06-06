#ifndef EXAMPLE_MANAGER_H
#define EXAMPLE_MANAGER_H

#include "OpenCVExample.h"
#include <memory>
#include <vector>
#include <map>
#include <string>

namespace opencvdemo {

class ExampleManager {
public:
    ExampleManager();
    ~ExampleManager();
    
    void runExample(char key);
    void showMenu() const;
    
private:
    std::map<char, std::unique_ptr<OpenCVExample>> examples_;
};

} // namespace opencvdemo

#endif