cmake_minimum_required(VERSION 4.2)
project(opencvbase)

set(CMAKE_CXX_STANDARD 26)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})
include_directories(${PROJECT_SOURCE_DIR})

add_executable(opencvbase 
    main.cpp 
    Menu.cpp 
    OpenCVLearningApp.cpp
    examples/OpenCVExample.cpp
    examples/ImageReading.cpp
    examples/BasicOperations.cpp
    examples/ResizeCrop.cpp
    examples/DrawingShapes.cpp
    examples/PerspectiveTransform.cpp
    examples/ColorDetection.cpp
    examples/ContourDetection.cpp
    examples/FaceDetection.cpp
    examples/VirtualPainter.cpp
    examples/DocumentScanner.cpp
    examples/LicensePlateDetector.cpp
    examples/ExampleManager.cpp
)

target_link_libraries(opencvbase ${OpenCV_LIBS})