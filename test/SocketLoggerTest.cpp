#include "SocketLogger.h"
#include <iostream>
#include <thread>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>
#include <cassert>

enum messageLevel {
    DEBUG = 1,
    INFO,
    WARN
};

const int TEST_PORT = 9999;

void runTestServer() {
    int serverId = socket(AF_INET, SOCK_STREAM, 0);
    int option = 1;
    setsockopt(serverId, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(TEST_PORT);
    address.sin_addr.s_addr = INADDR_ANY;

    bind(serverId, (struct sockaddr*)&address, sizeof(address));

    listen(serverId, 1);

    int clientId = accept(serverId, nullptr, nullptr);

    char buffer[1024] = {0};
    int read = recv(clientId, buffer, sizeof(buffer) - 1, 0);

    if (read > 0) {
        std::cout << "[СЕРВЕР] Получено из сети:\n" << buffer;
    }

    close(clientId);
    close(serverId);
}

int main() {
    std::cout << "[ТЕСТ] Запуск теста SocketLogger...\n";

    std::thread serverThread(runTestServer);

    std::this_thread::sleep_for(std::chrono::milliseconds(50));

    {
        SocketLogger logger("127.0.0.1", TEST_PORT, messageLevel::INFO);
        logger.log("Сетевой логгер успешно работает", messageLevel::DEBUG);
        logger.log("Сетевой логгер успешно работает", messageLevel::INFO);
        logger.log("Сетевой логгер успешно работает", messageLevel::WARN);
    }

    serverThread.join();

    std::cout << "[УСПЕХ] Сетевой тест завершен\n";

    return 0;
}