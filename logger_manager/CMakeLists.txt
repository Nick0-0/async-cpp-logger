#Создание исполняемого файла менеджера (консольного приложения)
add_executable(logger_manager
    src/main.cpp
    src/Queue.cpp
)

#Подключение видимости директории заголовочных файлов
target_include_directories(logger_manager PRIVATE 
    ${CMAKE_CURRENT_SOURCE_DIR}/include
)

#Подключение готовых установленных сторонних библиотек
find_package(Threads REQUIRED)

#Подключение внутренних библиотек
target_link_libraries(logger_manager PRIVATE 
    logger_lib
    Threads::Threads
)

#Подключение файла переменных окружения
configure_file(
    "${CMAKE_CURRENT_SOURCE_DIR}/../.env"
    "${CMAKE_CURRENT_BINARY_DIR}/.env"
    COPYONLY
)