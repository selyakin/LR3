cmake_minimum_required(VERSION 3.24)
project(lr3_cpp LANGUAGES CXX)

add_library(adt INTERFACE)
target_include_directories(adt INTERFACE include)
target_compile_features(adt INTERFACE cxx_std_17)
target_sources(adt INTERFACE include/adt/tree.cpp include/adt/binary_serialization.cpp)

add_executable(lr3 main.cpp)
target_link_libraries(lr3 PRIVATE adt)
set_target_properties(lr3 PROPERTIES CXX_EXTENSIONS OFF)

include(cmake/Tests.cmake)
include(cmake/Coverage.cmake)
include(cmake/Benchmarks.cmake)
