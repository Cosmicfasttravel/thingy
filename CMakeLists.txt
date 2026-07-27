cmake_minimum_required(VERSION 3.20)

project(OpencvTest)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)

add_executable(OpencvTest pointMasks.cpp)

target_link_libraries(OpencvTest PRIVATE ${OpenCV_LIBS})