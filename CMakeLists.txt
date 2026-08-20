#Базовая настройка проекта
#Минимальная версия cmake
cmake_minimum_required(VERSION 3.10)
#Название и версия проекта
project(CPPLogger VERSION 1.0)

#Настройка стандарта с++
set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

#настройка поиска подключения динамических библиотек
set(CMAKE_SKIP_BUILD_RPATH FALSE)
set(CMAKE_BUILD_WITH_INSTALL_RPATH TRUE)
set(CMAKE_INSTALL_RPATH "\$ORIGIN")

#Подключение тестов
enable_testing()

#Добавление подкаталога библиотеки, консольного приложения и тестов
add_subdirectory(logger_lib)
add_subdirectory(logger_manager)
add_subdirectory(test)
