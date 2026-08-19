#include <iostream>
#include <thread>
#include <memory>
#include <algorithm>
#include "FileLogger.h"
#include "SocketLogger.h"
#include "Queue.h"

enum messageLevel {
    DEBUG = 1,
    INFO,
    WARN
};

enum actions {
    pickFileLogger = 1,
    pickSocketLogger,
    changeTargetFile,
    changeSocket
};

void loggerThread(ILogger* logger, Queue& queue) {
    LogRecord record("", 0);

    while(queue.pop(record)) {
        if (logger) logger->log(record.message, record.level);
    }
    std::cout << "[ПОТОК] Фоновый поток записи логов успешно завершен\n";
}

int main() {
    ILogger* logger = nullptr;
    int choice = 0;

    std::cout << "Менеджер логирования запущен\n\n";
    std::cout << "Выберите место записи логов:\n";
    std::cout << pickFileLogger << " - запись в файл\n";
    std::cout << pickSocketLogger << " - отправка по сети\n";
    std::cout << "Ваш выбор: ";
    
    if (std::cin >> choice) {
        std::cin.ignore();

        if (choice == pickFileLogger) {
            std::string filename;
            std::cout << "Укажите целевой файл записи: ";
            std::getline(std::cin, filename);

            logger = new FileLogger(filename);
        }
        else if (choice == pickSocketLogger) {
            std::string ip;
            int port;
            
            std::cout << "Укажите IP адрес сервера: ";
            std::getline(std::cin, ip);
            std::cout << "Укажите порт адрес сервера: ";
            std::cin >> port;
            std::cin.ignore();

            logger = new SocketLogger(ip.c_str(), port);
        }

        if (!logger) {
            std::cerr << "[ОШИБКА] Неверно указан путь логирования. Завершение работы программы\n";
            return 1;
        }

        Queue logQueue;
        std::thread log(loggerThread, logger, std::ref(logQueue));

        std::cout << "\n--- Система готова к работе ---\n";
        std::cout << "Для завершения работы введите \"выход\"\n";

        while(true) {
            std::string message;
            std::cout << "\nВведите сообщение: ";
            std::getline(std::cin, message);

            if (message == "выход") break;
            if (message.empty()) {
                std::cout << "[ПРЕДУПРЕЖДЕНИЕ] Нельзя отправить пустое сообщение\n";
            }

            int level = ILogger::defaultLevel;
            std::cout << "Уровень логирования по умолчанию: " + std::to_string(messageLevel(level)) + "\n";
            
            std::cout << "Введите уровень важности (1-DEBUG, 2-INFO, 3-WARN) или нажмите Enter, чтобы оставить прежний: ";
            std::string levelInput;
            std::getline(std::cin, levelInput);
            if (!levelInput.empty()) {
                if (std::all_of(levelInput.begin(), levelInput.end(), isdigit)) {
                    level = std::stoi(levelInput);
                } else {
                    std::cout << "[ПРЕДУПРЕЖДЕНИЕ] Введены некорренктные символы. Уровень логирования остается по умолчанию\n";
                    level = ILogger::defaultLevel;
                }
            }

            logQueue.push(LogRecord(message, level));
        }

        std::cout << "Завершение работы программы, ожидание записи оставшихся логов...\n";
        logQueue.stop();
        log.join();

        delete logger;
        logger = nullptr;

    } else {
        std::cerr << "[ОШИБКА] Введеный символ не является числом\n";
        std::cin.clear();
        std::cin.ignore();
    }

    std::cout << "Штатный шатдаун программы\n";
    return 0;
}