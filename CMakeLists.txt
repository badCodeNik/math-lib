cmake_minimum_required(VERSION 3.20)

project(MathLibrary LANGUAGES CXX)


add_library(math_library INTERFACE)

target_include_directories(math_library INTERFACE
${CMAKE_CURRENT_SOURCE_DIR}/include
)


