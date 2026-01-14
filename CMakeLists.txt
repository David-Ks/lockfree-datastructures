cmake_minimum_required(VERSION 3.15)

project(lockfree VERSION 1.0 LANGUAGES CXX)

add_library(lockfree INTERFACE)

target_include_directories(lockfree INTERFACE
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_compile_features(lockfree INTERFACE cxx_std_20)

add_subdirectory(benchmark)
