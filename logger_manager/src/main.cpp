#include <iostream>
#include <thread>
#include <memory>
#include <algorithm>
#include <vector>
#include <sstream>
#include <filesystem>
#include "FileLogger.h"
#include "SocketLogger.h"
#include "Queue.h"
#include "LoggerConfig.h"

std::vector<std::string> allowedLevels;

std::vector<std::string> parseLevels(const std::string& line) {
    std::vector<std::string> tokens;
    std::string token;
    std::istringstream tokenStream(line);

    while(std::getline(tokenStream, token, ',')) {
        size_t start = token.find_first_not_of(" \t\r\n");
        size_t end = token.find_last_not_of(" \t\r\n");

        if (start != std::string::npos && end != std::string::npos) {
            token = token.substr(start, end - start + 1);
        } else {
            token = "";
        }

        if (!token.empty()) tokens.push_back(token);
    }
    return tokens;
}

int stringToLevel(const std::string& line) {
    auto index = std::find(allowedLevels.begin(), allowedLevels.end(), line);

    if (index != allowedLevels.end()) {
        return std::distance(allowedLevels.begin(), index) + 1;
    }
    return ILogger::defaultLevel;
}

std::string levelToString(int lvl) {
    if (lvl > 0 && lvl <= static_cast<int>(allowedLevels.size())) {
        return allowedLevels[lvl - 1];
    }
    return "UNKNOWN";
}

int stringToProtocol(const std::string& protocol) {
    if (protocol == "IPv6") return AF_INET6;
    return AF_INET;
}

void loggerThread(ILogger* logger, Queue& queue) {
    LogRecord record("", 0);

    while(queue.pop(record)) {
        if (logger) logger->log(record.message, record.level);
    }
    std::cout << "[СИСТЕМА] Фоновый поток записи логов успешно завершен\n";
}

int askForLevel(int currentLevel) {
    std::cout << "Введите уровень важности сообщения: \n";
    for (size_t i = 0; i < allowedLevels.size(); i++) {
        std::cout << (i + 1) << "-" << allowedLevels[i] << std::endl;
    }
    std::cout << "Или нажмите Enter, чтобы оставить прежний: ";

    std::string lvlInput;
    std::getline(std::cin, lvlInput);

    if (!lvlInput.empty()) {
        if (std::all_of(lvlInput.begin(), lvlInput.end(), ::isdigit)) {
            auto inputNum = std::stoi(lvlInput);
            if (inputNum > 0 && inputNum <= static_cast<int>(allowedLevels.size())) {
                return inputNum;
            } else {
                std::cout << "[ПРЕДУПРЕЖДЕНИЕ] Число вне диапазона. Уровень остается прежним\n";
            }
        } else {
            std::cout << "[ПРЕДУПРЕЖДЕНИЕ] Введены некорректные символы. Уровень остается прежним\n";
        }
    }
    return currentLevel;
}

int main(int argc, char* argv[]) {
    std::cout << "--- Менеджер логирования запущен ---\n\n";
    std::cout << "[СИСТЕМА] Парсинг переменных окружения...\n";

    auto binaryPath = std::filesystem::absolute(argv[0]);
    auto configPath = binaryPath.parent_path() / ".env";
    LoggerConfig config(configPath.string());

    auto lvlsStr = config.get("MSG_LVLS", "DEBUG,INFO,WARN");
    allowedLevels = parseLevels(lvlsStr);

    auto globalLevelStr = config.get("GLOBAL_LOG_LEVEL", "INFO");
    auto defaultAppLevel = stringToLevel(globalLevelStr);
    
    auto logType = config.get("LOG_TYPE", "FILE");
    ILogger* logger = nullptr;

    if (logType == "FILE") {
        auto envPath = config.get("LOG_FILE_PATH", "app_errors.log");
        
        std::filesystem::path targetPath(envPath);
        std::filesystem::path finalLogPath;
        
        if (targetPath.is_absolute()) {
            finalLogPath = targetPath;
        } else {
            auto binaryDir = binaryPath.parent_path();
            finalLogPath = binaryDir.parent_path() / targetPath;
        }

        if (finalLogPath.has_parent_path() && !std::filesystem::exists(finalLogPath.parent_path())) {
            std::cout << "[СИСТЕМА] Создаю внешнюю папку для логов: " << finalLogPath.parent_path() << "\n";
            std::filesystem::create_directories(finalLogPath.parent_path());
        }

        std::cout << "[СИСТЕМА] Авто-выбор: запись логов в файл \"" << finalLogPath.string() << "\"\n";
        logger = new FileLogger(finalLogPath.string());
    }
    else if (logType == "SOCKET") {
        auto ip = config.get("IP", "127.0.0.1");
        auto port = config.getInt("PORT", 8080);
        auto protocolStr = config.get("IP_PROTOCOL", "IPv4");
        auto protocol = stringToProtocol(protocolStr);
        auto timeout = config.getInt("SOCKET_TIMEOUT_MS", 5000);

        std::cout << "[СИСТЕМА] Авто-выбор: запись логов по сети. Сервер: " << ip << ":" << port 
            << "\tПротокол: " << protocolStr << ", таймаут: " << timeout << "мс\n";
        logger = new SocketLogger(ip.c_str(), port, protocol, timeout, defaultAppLevel);
    }
    if (!logger) {
        std::cerr << "[ОШИБКА] Не удалось инициализировать логгер. Завершение работы программы...\n";
        return 1;
    }

    logger->setLevelNames(allowedLevels);
    logger->setMessageLevel(defaultAppLevel);

    Queue logQueue;
    std::thread log(loggerThread, logger, std::ref(logQueue));

    std::cout << "\n--- Система готова к работе ---\n";
    std::cout << "--- Для завершения работы введите \"выход\" ---\n";

    while(true) {
        std::string message;
        std::cout << "\nВведите команду:\n" 
            << "\"уровень\" - изменить уровень логирования\n" 
            << "\"выход\" - завершение работы программы\n" 
            << "Или сообщение для логирования: ";
        std::getline(std::cin, message);

        if (message == "выход") break;
        if (message.empty()) continue;

        if (message == "уровень") {
            std::cout << "Уровень логирования по умолчанию: " << levelToString(defaultAppLevel) << std::endl;

            defaultAppLevel = askForLevel(defaultAppLevel);
            
            logger->setMessageLevel(defaultAppLevel);
            continue;
        }

        std::cout << "Уровень логирования по умолчанию: " << levelToString(defaultAppLevel) << std::endl;

        int messageLevel = askForLevel(defaultAppLevel);

        logQueue.push(LogRecord(message, messageLevel));
    }

    std::cout << "[СИСТЕМА] Завершение работы программы, ожидание записи оставшихся логов...\n";
    logQueue.stop();
    log.join();

    delete logger;
    logger = nullptr;

    std::cout << "--- Штатный шатдаун программы ---\n";
    return 0;
}