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
    examples/OpenCVExample.h
    examples/OpenCVExample.cpp
    examples/Chapter1.cpp
    examples/Chapter2.cpp
    examples/Chapter3.cpp
    examples/Chapter4.cpp
    examples/Chapter5.cpp
    examples/Chapter6.cpp
    examples/Chapter7.cpp
    examples/Chapter8.cpp
    examples/Project1.cpp
    examples/Project2.cpp
    examples/Project3.cpp
    examples/ExampleManager.cpp
)

target_link_libraries(opencvbase ${OpenCV_LIBS})