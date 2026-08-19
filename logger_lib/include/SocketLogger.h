#pragma once
#include "ILogger.h"
#include "Utils.h"
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

class SocketLogger : public ILogger {
private:
    int currentLevel;
    int socketDescriptor = -1;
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