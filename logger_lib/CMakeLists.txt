option(BUILD_SHARED_LIBS "Is dynamic library" OFF)

add_library(logger_lib
    src/FileLogger.cpp
    src/SocketLogger.cpp
)

set_target_properties(logger_lib PROPERTIES WINDOWS_EXPORT_ALL_SYMBOLS ON)

target_include_directories(logger_lib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)