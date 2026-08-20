#Добавление выполняемых файлов тестов FileLogger и SocketLogger для бибилотеки
add_executable(test_file_logger FileLoggerTest.cpp)
target_link_libraries(test_file_logger PRIVATE logger_lib)
target_include_directories(test_file_logger PRIVATE ../logger_manager/include)

add_executable(test_socket_logger SocketLoggerTest.cpp)
target_link_libraries(test_socket_logger PRIVATE logger_lib)