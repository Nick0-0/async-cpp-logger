#include <iostream>
#include <thread>
#include <algorithm>
#include <vector>
#include <filesystem>
#include "Queue.h"
#include "LoggerConfig.h"
#include "Logger.h"

//Массив для парсинга уровней из переменной окружения
std::vector<std::string> allowedLevels;

//Метод парсинга уровней
std::vector<std::string> parseLevels(const std::string& line) {
    //Временная меременная хранения токенов
    std::vector<std::string> tokens;
    //Одиночный токен уровня
    std::string token;
    //Создаем поток для чтения строки по разделителю
    std::istringstream tokenStream(line);

    //находим первую подстроку до разделителя, записываем в токен
    while(std::getline(tokenStream, token, ',')) {
        //Ищем границы текста, чтобы обрезать случайные символы

        //Индекс первого полезного символа
        auto start = token.find_first_not_of(" \t\r\n");
        //Индекс последнего полезного символа
        auto end = token.find_last_not_of(" \t\r\n");

        //Если полезные символы найдены, вырезаем подстроку
        if (start != std::string::npos && end != std::string::npos) {
            token = token.substr(start, end - start + 1);
        } else {
            //Иначе оставляем пустым
            token = "";
        }

        //Если токен не пустой, добавляем его в итоговый список
        if (!token.empty()) tokens.push_back(token);
    }
    //Возвращаем список токенов
    return tokens;
}

//Метод для перевода названия уровня в его индекс
int stringToLevel(const std::string& line) {
    //Ищем текстовое имя уровня внутри массива уровней
    auto index = std::find(allowedLevels.begin(), allowedLevels.end(), line);

    //если слово найдено, вычисляем его позицию
    if (index != allowedLevels.end()) {
        //возвращаем позицию + 1, чтобы уровни начинались с 1
        return std::distance(allowedLevels.begin(), index) + 1;
    }
    //Если слово неизвестно (некорректный .env), возвращаем дефолтный уровень
    return ILogger::defaultLevel;
}

//Метод перевода индекса уровня в название
std::string levelToString(int lvl) {
    //Проверка: входит ли число в границы вектора
    if (lvl > 0 && lvl <= static_cast<int>(allowedLevels.size())) {
        //возвращаем название уровня индексом - 1
        return allowedLevels[lvl - 1];
    }
    //Если уровень некорректный или не настроен
    return "UNKNOWN";
}

//Метод парсинга текстовой настройки протокола
int stringToProtocol(const std::string& protocol) {
    if (protocol == "IPv6") return AF_INET6;
    return AF_INET;
}

//Метод фонового потока, крутится в бесконечном цикле и записывает логи
void loggerThread(ILogger* logger, Queue& queue) {
    //Создание пустой записи лога
    LogRecord record("", 0);

    //Пока очередь не пуста, достаем оттуда записи и пиредаем логгеру
    while(queue.pop(record)) {
        if (logger) logger->log(record.message, record.level);
    }
    std::cout << "[СИСТЕМА] Фоновый поток записи логов успешно завершен\n";
}

//Метод запроса уровня логгирования|сообщения
int askForLevel(int currentLevel) {
    std::cout << "Введите уровень важности сообщения: \n";
    //Выводим все уровни и обозначаем по числу
    for (size_t i = 0; i < allowedLevels.size(); i++) {
        std::cout << (i + 1) << "-" << allowedLevels[i] << std::endl;
    }
    std::cout << "Или нажмите Enter, чтобы оставить прежний: ";

    //Ждем ввода уровня от пользователя
    std::string lvlInput;
    std::getline(std::cin, lvlInput);

    //Если ввод не пуст
    if (!lvlInput.empty()) {
        //Если ввод состоит исключительно из цифр
        if (std::all_of(lvlInput.begin(), lvlInput.end(), ::isdigit)) {
            //Переводим строку в число
            auto inputNum = std::stoi(lvlInput);
            //Проверяем диапазон
            if (inputNum > 0 && inputNum <= static_cast<int>(allowedLevels.size())) {
                //Успешно возвращаем число
                return inputNum;
            } else {
                //Иначе ничего и уходим в возврат старого уровня
                std::cout << "[ПРЕДУПРЕЖДЕНИЕ] Число вне диапазона. Уровень остается прежним\n";
            }
        } else {
            std::cout << "[ПРЕДУПРЕЖДЕНИЕ] Введены некорректные символы. Уровень остается прежним\n";
        }
    }
    //Возвращаем старый уровень
    return currentLevel;
}

int main(int argc, char* argv[]) {
    std::cout << "--- Менеджер логирования запущен ---\n\n";
    std::cout << "[СИСТЕМА] Парсинг переменных окружения...\n";

    //Ищем файл переменных окружения
    auto binaryPath = std::filesystem::absolute(argv[0]);
    auto configPath = binaryPath.parent_path() / ".env";
    //Создание конфига
    LoggerConfig config(configPath.string());

    //Присваивание массиву уровней либо список из .env, либо по умолчанию
    allowedLevels = parseLevels(config.get("MSG_LVLS", "DEBUG,INFO,WARN"));

    //Создание глобального уровня логгирования либо из окружения, либо по умолчанию
    auto defaultAppLevel = stringToLevel(config.get("GLOBAL_LOG_LEVEL", "INFO"));
    
    //Тип логгера либо из окружения, либо по умолчанию
    auto logType = config.get("LOG_TYPE", "FILE");
    ILogger* logger = nullptr;

    if (logType == "FILE") {
        //Парсинг пути к файлу
        auto envPath = config.get("LOG_FILE_PATH", "app_errors.log");
        
        //Создание финального пути
        std::filesystem::path targetPath(envPath);
        std::filesystem::path finalLogPath;
        
        //если путь абсолютный, передаем какой есть
        if (targetPath.is_absolute()) {
            finalLogPath = targetPath;
        } else {
            //Иначе передаем путь от папки проекта
            auto binaryDir = binaryPath.parent_path();
            finalLogPath = binaryDir.parent_path() / targetPath;
        }

        //Проверка существования директории, создание директории
        if (finalLogPath.has_parent_path() && !std::filesystem::exists(finalLogPath.parent_path())) {
            std::cout << "[СИСТЕМА] Создание внешней папки для логов: " << finalLogPath.parent_path() << "\n";
            std::filesystem::create_directories(finalLogPath.parent_path());
        }

        //Указываем тип логгера и передаем настройки
        std::cout << "[СИСТЕМА] Авто-выбор: запись логов в файл \"" << finalLogPath.string() << "\"\n";
        logger = new FileLogger(finalLogPath.string());
    }
    else if (logType == "SOCKET") {
        //Парсим настройки из окружения
        auto ip = config.get("IP", "127.0.0.1");
        auto port = config.getInt("PORT", 8080);
        auto protocolStr = config.get("IP_PROTOCOL", "IPv4");
        auto protocol = stringToProtocol(protocolStr);
        auto timeout = config.getInt("SOCKET_TIMEOUT_MS", 5000);

        std::cout << "[СИСТЕМА] Авто-выбор: запись логов по сети. Сервер: " << ip << ":" << port 
            << "\tПротокол: " << protocolStr << ", таймаут: " << timeout << "мс\n";
        //Указвваем тип логгера и передаем настройки
        logger = new SocketLogger(ip.c_str(), port, protocol, timeout, defaultAppLevel);
    }
    //Если логгер не создан или неверно указан тип логгера в окружении
    if (!logger) {
        std::cerr << "[ОШИБКА] Не удалось инициализировать логгер. Завершение работы программы...\n";
        return 1;
    }

    //Передаем внутрь массив уровней и уровень по умолчанию
    logger->setLevelNames(allowedLevels);
    logger->setMessageLevel(defaultAppLevel);

    //Создаем очередь и фоновый процесс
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
    //Передаем команду остановки потоку
    logQueue.stop();
    //Ожидаем остановки фонового потока
    log.join();

    //Безопасно очищаем память
    delete logger;
    logger = nullptr;

    std::cout << "--- Штатный шатдаун программы ---\n";
    return 0;
}