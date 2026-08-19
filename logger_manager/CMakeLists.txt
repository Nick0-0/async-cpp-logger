add_executable(logger_manager
    src/main.cpp
    src/Queue.cpp
)

target_include_directories(logger_manager PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

target_link_libraries(logger_manager PRIVATE logger_lib)

find_package(Threads REQUIRED)
target_link_libraries(logger_manager PRIVATE Threads::Threads)