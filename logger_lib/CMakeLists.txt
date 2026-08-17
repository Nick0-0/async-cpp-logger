option(BUILD_SHARED_LIBS "Is dynamic library" OFF)

add_library(logger_lib
    src/FileLogger.cpp
    src/SocketLogger.cpp
)

target_include_directories(logger_lib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)