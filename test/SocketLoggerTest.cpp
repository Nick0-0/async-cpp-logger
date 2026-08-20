#include "SocketLogger.h"
#include <iostream>
#include <thread>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cassert>
#include <vector>

//Тестовый набор уровне
enum messageLevel {
    DEBUG = 1,
    INFO,
    WARN
};
std::vector<std::string> levelNames = {"DEBUG", "INFO", "WARN"};

//Тестовый порт
const int POS_TEST_PORT = 9999;
const int INVALID_TEST_PORT = 9998;
const int TIMEOUT_TEST_PORT = 9997;

//Метод запуска тестового сервера на IPv4
void runTestServer(const int port) {
    //Установка сокета
    auto serverId = socket(AF_INET, SOCK_STREAM, 0);
    if (serverId < 0) return;

    auto option = 1;
    setsockopt(serverId, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));

    //Настройка адреса сервера
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = INADDR_ANY;

    //Присвоение имени
    if (bind(serverId, (struct sockaddr*)&address, sizeof(address)) < 0) {
        std::cerr << "[СЕРВЕР ОШИБКА] Не удалось занять порт\n";
        close(serverId);
        return;
    }

    //Установка очереди запросов по 1
    if (listen(serverId, 1) < 0) {
        close(serverId);
        return;
    }

    //Выбор соединения из очереди
    auto clientId = accept(serverId, nullptr, nullptr);
    if (clientId < 0) {
        close(serverId);
        return;
    }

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

void regularCallSocket() {
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "[ТЕСТ] Запуск теста SocketLogger...\n";

    //Запуск сервера в фоновом потоке
    std::thread serverThread(runTestServer, POS_TEST_PORT);

    //Остановка текущего потока, чтобы фоновый успел подняться
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    {
        //Создание логгера по сети, передача уровня по умолчанию INFO
        SocketLogger logger("127.0.0.1", POS_TEST_PORT, AF_INET, 3000, messageLevel::INFO);
        //Установка списка уровней
        logger.setLevelNames(levelNames);
        //Проверка корректности работы сокета
        logger.log("Сетевой логгер успешно работает", messageLevel::DEBUG);
        logger.log("Сетевой логгер успешно работает", messageLevel::INFO);
        logger.log("Сетевой логгер успешно работает", messageLevel::WARN);
    }

    //Ждем пока фоновый поток завершит работу
    serverThread.join();

    std::cout << "[УСПЕХ] Сетевой тест завершен\n\n";
}

void negativeCallWithInvalidIP() {
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "[ТЕСТ] Запуск теста SocketLogger...\n";

    //Запуск сервера в фоновом потоке
    std::thread serverThread(runTestServer, INVALID_TEST_PORT);

    //Остановка текущего потока, чтобы фоновый успел подняться
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    {
        //Создание логгера по сети, передача уровня по умолчанию INFO
        SocketLogger logger("256.0.0.1", INVALID_TEST_PORT, AF_INET, 3000, messageLevel::INFO);
        //Установка списка уровней
        logger.setLevelNames(levelNames);
        //Проверка корректности работы сокета
        logger.log("Сетевой логгер успешно работает", messageLevel::DEBUG);
        logger.log("Сетевой логгер успешно работает", messageLevel::INFO);
        logger.log("Сетевой логгер успешно работает", messageLevel::WARN);
    }

    //Если сервер завис, делаем фейковое подключение
    int dummy = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in dummy_addr{};
    dummy_addr.sin_family = AF_INET;
    dummy_addr.sin_port = htons(INVALID_TEST_PORT);
    inet_pton(AF_INET, "127.0.0.1", &dummy_addr.sin_addr);
    connect(dummy, (struct sockaddr*)&dummy_addr, sizeof(dummy_addr));
    close(dummy);

    //Ждем пока фоновый поток завершит работу
    serverThread.join();

    std::cout << "[УСПЕХ] Сетевой тест завершен\n\n";
}

void negativeCallWithTimeoutSocket() {
    std::this_thread::sleep_for(std::chrono::milliseconds(100));
    std::cout << "[ТЕСТ] Запуск теста SocketLogger...\n";

    //Запуск сервера в фоновом потоке
    std::thread serverThread(runTestServer, TIMEOUT_TEST_PORT);

    //Остановка текущего потока, чтобы фоновый успел подняться
    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    {
        //Создание логгера по сети, передача уровня по умолчанию INFO
        SocketLogger logger("192.0.2.1", TIMEOUT_TEST_PORT, AF_INET, 3000, messageLevel::INFO);
        //Установка списка уровней
        logger.setLevelNames(levelNames);
        //Проверка корректности работы сокета
        logger.log("Сетевой логгер успешно работает", messageLevel::DEBUG);
        logger.log("Сетевой логгер успешно работает", messageLevel::INFO);
        logger.log("Сетевой логгер успешно работает", messageLevel::WARN);
    }

    //Если сервер завис, делаем фейковое подключение
    int dummy = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in dummy_addr{};
    dummy_addr.sin_family = AF_INET;
    dummy_addr.sin_port = htons(TIMEOUT_TEST_PORT);
    inet_pton(AF_INET, "127.0.0.1", &dummy_addr.sin_addr);
    connect(dummy, (struct sockaddr*)&dummy_addr, sizeof(dummy_addr));
    close(dummy);

    //Ждем пока фоновый поток завершит работу
    serverThread.join();

    std::cout << "[УСПЕХ] Сетевой тест завершен\n\n";
}

int main() {
    std::cout << "=== Запуск тестов сетевого логгера ===\n";
    
    std::cout << "\n1. Запуск позитивных тестов\n";
    regularCallSocket();

    std::cout << "\n2. Запуск негативных тестов\n";
    negativeCallWithInvalidIP();
    negativeCallWithTimeoutSocket();

    std::cout << "\n=== Все тесты успешно пройдены ===\n";
    std::cout << "=== Штатный шатдаун тестирования ===\n";
    
    return 0;
}