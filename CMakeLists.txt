#Базовая настройка проекта
#Минимальная версия cmake
cmake_minimum_required(VERSION 3.10)
#Название и версия проекта
project(CPPLogger VERSION 1.0)

#Настройка стандарта с++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#Добавление подкаталога библиотеки и консольного приложения
add_subdirectory(logger_lib)

#Добавление выполняемых файлов тестов FileLogger и SocketLogger для бибилотеки
add_executable(test_file_logger test/FileLoggerTest.cpp)
target_link_libraries(test_file_logger PRIVATE logger_lib)

add_executable(test_socket_logger test/SocketLoggerTest.cpp)
target_link_libraries(test_socket_logger PRIVATE logger_lib)

#Добавление выполняемого файла консольного приложения
# add_executable(logger_app app/main.cpp)
# target_link_libraries(logger_app PRIVATE logger_lib)