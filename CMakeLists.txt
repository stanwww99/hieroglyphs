cmake_minimum_required(VERSION 4.2)
project(hieroglyphs)

set(CMAKE_CXX_STANDARD 14)

include_directories(cpp)

add_executable(hieroglyphs
        cpp/grader.cpp
        cpp/hieroglyphs.cpp
        cpp/hieroglyphs.h)
