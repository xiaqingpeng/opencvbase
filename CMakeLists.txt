cmake_minimum_required(VERSION 4.2)
project(opencvbase)

set(CMAKE_CXX_STANDARD 26)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})

add_executable(opencvbase main.cpp)
target_link_libraries(opencvbase ${OpenCV_LIBS})
