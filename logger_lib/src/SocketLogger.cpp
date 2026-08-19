#include "SocketLogger.h"
#include <iostream>

SocketLogger::SocketLogger(
    const char* ip,
    const int port,
    const int protocol,
    const int timeout_ms,
    const int lvl
) {
    currentLevel = lvl;

    socketDescriptor = socket(protocol, SOCK_STREAM, 0);
    if (socketDescriptor == -1) {
        std::cerr << "[ОШИБКА] Не удалось создать сетевой сокет\n";
        return;
    }

    struct timeval timeValue;
    timeValue.tv_sec = timeout_ms / 1000;
    timeValue.tv_usec = (timeout_ms % 1000) * 1000;

    setsockopt(socketDescriptor, SOL_SOCKET, SO_SNDTIMEO, (const char*)&timeValue, sizeof(timeValue));
    setsockopt(socketDescriptor, SOL_SOCKET, SO_RCVTIMEO, (const char*)&timeValue, sizeof(timeValue));

    Address.sin_family = protocol;
    Address.sin_port = htons(port);
    inet_pton(protocol, ip, &Address.sin_addr);

    auto result = connect(socketDescriptor, (struct sockaddr*)&Address, sizeof(Address));
    if (result < 0) {
        std::cerr << "[ОШИБКА] Не удалось запустить сервер по порту: " << port << std::endl;
        socketDescriptor = -1;
        return;
    } else {
        std::cout << "[УСПЕХ] Сервер запущен и слушает порт: " << port << std::endl;
    }
}
SocketLogger::~SocketLogger() {
    if (socketDescriptor != -1) close(socketDescriptor);
    else std::cerr << "[ОШИБКА] Не удалось закрыть сетевой поток\n";
}

void SocketLogger::setMessageLevel(const int lvl) {
    std::cout << "[ПРЕДУПРЕЖДЕНИЕ] Изменен уровень логирования: " + std::to_string(currentLevel) + " -> " + std::to_string(lvl) + "\n";
    currentLevel = lvl;
}
void SocketLogger::log(const std::string& msg, const int lvl) {
    if (socketDescriptor != -1 && lvl >= currentLevel) {
        auto Message = "[" + TimeUtils::getTime() + "] [" + std::to_string(lvl) + "] :\t" + msg + "\n";
        send(socketDescriptor, Message.c_str(), Message.size(), 0);
    } else {
        std::cerr << "[ОШИБКА] Невозможно отправить лог в сокет\n";
    }
}