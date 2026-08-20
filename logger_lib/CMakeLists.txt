#Опция (флаг) при сборке указывает собирать библиотеку:
# OFF - статически (.a)
# ON - динамически (.so)
option(BUILD_SHARED_LIBS "Is dynamic library" OFF)

#Создание библиотеки из исполняемых файлов
add_library(logger_lib
    src/FileLogger.cpp
    src/SocketLogger.cpp
)

#Указываем где хранятся заголовочные файлы .h
target_include_directories(logger_lib PUBLIC
    $<BUILD_INTERFACE:${CMAKE_CURRENT_SOURCE_DIR}/include>
)