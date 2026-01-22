cmake_minimum_required(VERSION 3.10)
project(labwork3)

set(CMAKE_CXX_STANDARD 17)

add_library(argparser 
    lib/argparser.cpp 
    lib/argparser.h
)
target_include_directories(argparser PUBLIC lib)

add_executable(labwork3 bin/main.cpp)

target_link_libraries(labwork3 argparser)