#pragma once
#include "ILogger.h"
#include "Utils.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

//Класс логгера по сети
class SocketLogger : public ILogger {
private:
    //Дескриптор сокета (уникальный системный ID подключения)
    //Инициализируется значением -1 (соединение закрыто)
    int socketDescriptor = -1;
    //Системная структура для хранения IPv4-адреса и порта
    sockaddr_in Address{};
public:
    SocketLogger(
        const char* ip, 
        const int port,
        const int protocol = AF_INET,
        const int timeout_ms = 5000,
        const int lvl = ILogger::defaultLevel
    );
    ~SocketLogger() override;

    void setMessageLevel(const int lvl) override;
    void log(const std::string& message, const int lvl) override;
};