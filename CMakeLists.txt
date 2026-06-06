cmake_minimum_required(VERSION 3.16)
project(opencvbase)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

find_package(OpenCV REQUIRED)
include_directories(${OpenCV_INCLUDE_DIRS})
include_directories(${PROJECT_SOURCE_DIR}/include)

file(GLOB_RECURSE OPENCVBASE_SOURCES CONFIGURE_DEPENDS
        "${CMAKE_CURRENT_SOURCE_DIR}/src/*.cpp"
)

add_executable(opencvbase main.cpp ${OPENCVBASE_SOURCES})
target_include_directories(opencvbase PRIVATE "${CMAKE_CURRENT_SOURCE_DIR}/include")

target_link_libraries(opencvbase ${OpenCV_LIBS})