cmake_minimum_required(VERSION 3.2)

set(CMAKE_BUILD_TYPE Debug)

project(least_squares_method)

add_executable(1_line_fitting 1_line_fitting.cpp)
add_executable(2_curve_fitting 2_curve_fitting.cpp)
add_executable(3_curve_fitting 3_curve_fitting.cpp)