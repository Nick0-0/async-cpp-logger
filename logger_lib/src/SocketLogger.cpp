#include "SocketLogger.h"
#include <iostream>

SocketLogger::SocketLogger(
    const char* ip,
    const int port,
    const int lvl
) {
    currentLevel = lvl;

    socketDescriptor = socket(AF_INET, SOCK_STREAM, 0);
    if (socketDescriptor == -1) {
        std::cerr << "[ОШИБКА] Не удалось создать сетевой сокет\n";
        return;
    }

    Address.sin_family = AF_INET;
    Address.sin_port = htons(port);
    inet_pton(AF_INET, ip, &Address.sin_addr);

    auto result = connect(socketDescriptor, (struct sockaddr*)&Address, sizeof(Address));
    if (result < 0) {
        std::cerr << "Не удалось запустить сервер по порту: " << port << std::endl;
        socketDescriptor = -1;
        return;
    } else {
        std::cout << "Сервер запущен и слушает порт: " << port << std::endl;
    }
}
SocketLogger::~SocketLogger() {
    if (socketDescriptor != -1) close(socketDescriptor);
}

void SocketLogger::setMessageLevel(const int lvl) {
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