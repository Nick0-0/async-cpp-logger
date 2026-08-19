add_executable(logger_manager
    src/main.cpp
    src/Queue.cpp
)

target_include_directories(logger_manager PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

find_package(Threads REQUIRED)

target_link_libraries(logger_manager PRIVATE 
    logger_lib
    Threads::Threads
)

configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/../.env"
    "${CMAKE_CURRENT_BINARY_DIR}/.env"
    COPYONLY
)