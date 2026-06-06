#ifndef DOCUMENT_SCANNER_H
#define DOCUMENT_SCANNER_H

#include "OpenCVExample.h"

namespace opencvdemo {

class DocumentScanner : public OpenCVExample {
public:
    void run() override;
    std::string getName() const override { return "文档扫描仪"; }
    char getKey() const override { return 'a'; }
};

} // namespace opencvdemo

#endif