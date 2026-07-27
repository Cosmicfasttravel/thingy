cmake_minimum_required(VERSION 3.20)

project(opencvtest LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)

find_package(OpenCV REQUIRED)

add_executable(opencvtest pointMasks.cpp)

target_link_libraries(
        opencvtest
        PRIVATE
        ${OpenCV_LIBS}
)