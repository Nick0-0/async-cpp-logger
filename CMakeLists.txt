cmake_minimum_required(VERSION 3.10)
project(CPPLogger VERSION 1.0)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

add_subdirectory(logger_lib)

add_executable(logger_app test/FileLoggerTest.cpp)

target_link_libraries(logger_app PRIVATE logger_lib)