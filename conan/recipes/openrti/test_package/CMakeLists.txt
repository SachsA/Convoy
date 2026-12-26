cmake_minimum_required(VERSION 3.23)
project(test_package LANGUAGES CXX)

find_package(OpenRTI CONFIG REQUIRED)

add_executable(test_package main.cpp)
target_link_libraries(test_package PRIVATE OpenRTI::rti1516e)
