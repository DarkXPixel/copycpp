cmake_minimum_required(VERSION 4.1)

project(copycpp LANGUAGES CXX)

add_executable(launch src/main.cpp)
target_compile_features(launch PRIVATE cxx_std_23)