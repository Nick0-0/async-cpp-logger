#include "SocketLogger.h"
#include <iostream>
#include <thread>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cassert>
#include <vector>

//Тестовый набор уровне
const enum messageLevel {
    DEBUG = 1,
    INFO,
    WARN
};
const std::vector<std::string> levelNames = {"DEBUG", "INFO", "WARN"};

//Тестовый порт
const int TEST_PORT = 9999;

//Метод запуска тестового сервера на IPv4
void runTestServer() {
    //Установка сокета
    auto serverId = socket(AF_INET, SOCK_STREAM, 0);
    auto option = 1;
    setsockopt(serverId, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));

    //Настройка адреса сервера
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(TEST_PORT);
    address.sin_addr.s_addr = INADDR_ANY;

    //Присвоение имени
    bind(serverId, (struct sockaddr*)&address, sizeof(address));

    //Установка очереди запросов по 1
    listen(serverId, 1);

    //Выбор соединения из очереди
    auto clientId = accept(serverId, nullptr, nullptr);

    //Чтение потока данных
    char buffer[1024] = {0};
    auto read = recv(clientId, buffer, sizeof(buffer) - 1, 0);

    //Проверка потока
    if (read > 0) {
        std::cout << "[СЕРВЕР] Получено из сети:\n" << buffer;
    }

    //Остановка сокетов
    close(clientId);
    close(serverId);
}

int main() {
    std::cout << "[ТЕСТ] Запуск теста SocketLogger...\n";

    //Запуск сервера в фоновом потоке
    std::thread serverThread(runTestServer);

    //Остановка текущего потока, чтобы фоновый успел подняться
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    {
        //Создание логгера по сети, передача уровня по умолчанию INFO
        SocketLogger logger("127.0.0.1", TEST_PORT, AF_INET, 3000, messageLevel::INFO);
        //Установка списка уровней
        logger.setLevelNames(levelNames);
        //Проверка корректности работы сокета
        logger.log("Сетевой логгер успешно работает", messageLevel::DEBUG);
        logger.log("Сетевой логгер успешно работает", messageLevel::INFO);
        logger.log("Сетевой логгер успешно работает", messageLevel::WARN);
    }

    //Ждем пока фоновый поток завершит работу
    serverThread.join();

    std::cout << "[УСПЕХ] Сетевой тест завершен\n";

    return 0;
}