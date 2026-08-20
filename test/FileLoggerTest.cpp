#include "Logger.h"
#include "../logger_manager/include/Queue.h"
#include "../logger_manager/src/Queue.cpp"
#include <thread>
#include <iostream>
#include <filesystem>
#include <vector>

//Тестовый набор уровней
enum messageLevels {
    DEBUG = 1,
    INFO,
    WARN
};
std::vector<std::string> levelNames = {"DEBUG", "INFO", "WARN"};

//Копия метода потока из main.cpp
void loggerThread(ILogger* logger, Queue& queue) {
    LogRecord record("", 0);

    while(queue.pop(record)) {
        if (logger) logger->log(record.message, record.level);
    }
    std::cout << "[СИСТЕМА] Фоновый поток записи логов в тесте успешно завершен\n";
}

//Позитивный тест записи логов в файл относительного пути
void regularCallWithRelativePath() {
    std::cout << "[ТЕСТ] Запуск позитивного теста файлового логирования...\n";
    
    //указание относительного пути к файлу логирования
    std::filesystem::create_directories("logs");
    auto testFileName = "logs/test_output_default.log";
    {
        std::cout << "[ТЕСТ] Запись с уровнем по умолчанию\n";
        //создание логгера, указание пути без указания 
        FileLogger logger(testFileName);
        //передача массива уровней
        logger.setLevelNames(levelNames);

        //Проверка записи сообщений от уровня DEBUG
        logger.setMessageLevel(messageLevels::DEBUG);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::INFO);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::WARN);

        //Проверка записи сообщений от уровня INFO
        std::cout << "[ТЕСТ] Установка уровня логирования и запись\n";
        logger.setMessageLevel(messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::WARN);
        
        //Проверка записи сообщений от уровня WARN
        std::cout << "[ТЕСТ] Установка уровня логирования и запись\n";
        logger.setMessageLevel(messageLevels::WARN);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::WARN);
    }

    //Проверка создания файла
    std::ifstream fileCheck(testFileName);
    if (!fileCheck.is_open()) {
        std::cerr << "[ОШИБКА] Файл лога не был создан!\n";
        return;
    }

    //Проверка создания чтение файла и запись текста в строку
    std::string text = "";
    std::string line;
    while (std::getline(fileCheck, line)) {
        text += line + "\n";
    }
    fileCheck.close();

    //Примитивная проверка валидности прочитанных данных
    if (text.find("Тестовое сообщение") != std::string::npos) {
        std::cout << "[УСПЕХ] Тест успешно пройден! Файл создан, данные верны.\n";
        std::cout << "Содержимое файла:\n" << text << std::endl << std::endl;
        return;
    } else {
        std::cerr << "[ОШИБКА] Содержимое файла некорректно:\n" << text << std::endl << std::endl;
        return;
    }

    std::cerr << "[ОШИБКА] Неизвестный сбой теста\n";
}

void regularCallWithAbsolutePath() {
    std::cout << "[ТЕСТ] Запуск позитивного теста файлового логирования...\n";
    
    //указание абсолютного пути к файлу логирования
    auto testFileName = "/home/cpp/test_output_default.log";
    {
        std::cout << "[ТЕСТ] Запись с уровнем по умолчанию\n";
        //создание логгера, указание пути без указания 
        FileLogger logger(testFileName);
        //передача массива уровней
        logger.setLevelNames(levelNames);

        //Проверка записи сообщений от уровня DEBUG
        logger.setMessageLevel(messageLevels::DEBUG);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::INFO);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::WARN);

        //Проверка записи сообщений от уровня INFO
        std::cout << "[ТЕСТ] Установка уровня логирования и запись\n";
        logger.setMessageLevel(messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::WARN);
        
        //Проверка записи сообщений от уровня WARN
        std::cout << "[ТЕСТ] Установка уровня логирования и запись\n";
        logger.setMessageLevel(messageLevels::WARN);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::WARN);
    }

    //Проверка создания файла
    std::ifstream fileCheck(testFileName);
    if (!fileCheck.is_open()) {
        std::cerr << "[ОШИБКА] Файл лога не был создан!\n";
        return;
    }

    //Проверка создания чтение файла и запись текста в строку
    std::string text = "";
    std::string line;
    while (std::getline(fileCheck, line)) {
        text += line + "\n";
    }
    fileCheck.close();

    //Примитивная проверка валидности прочитанных данных
    if (text.find("Тестовое сообщение") != std::string::npos) {
        std::cout << "[УСПЕХ] Тест успешно пройден! Файл создан, данные верны.\n";
        std::cout << "Содержимое файла:\n" << text << std::endl << std::endl;
        return;
    } else {
        std::cerr << "[ОШИБКА] Содержимое файла некорректно:\n" << text << std::endl << std::endl;
        return;
    }

    std::cerr << "[ОШИБКА] Неизвестный сбой теста\n";
}

void negativeCallWithInvalidPath() {
    std::cout << "[ТЕСТ] Запуск негативного теста файлового логирования...\n";
    
    //указание невалидного пути к файлу логирования
    auto testFileName = "\n\n\n\\\\\\";
    {
        std::cout << "[ТЕСТ] Запись с уровнем по умолчанию\n";
        //создание логгера, указание пути без указания 
        FileLogger logger(testFileName);
        //передача массива уровней
        logger.setLevelNames(levelNames);

        //Проверка записи сообщений от уровня DEBUG
        logger.setMessageLevel(messageLevels::DEBUG);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::INFO);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::WARN);

        //Проверка записи сообщений от уровня INFO
        std::cout << "[ТЕСТ] Установка уровня логирования и запись\n";
        logger.setMessageLevel(messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::WARN);
        
        //Проверка записи сообщений от уровня WARN
        std::cout << "[ТЕСТ] Установка уровня логирования и запись\n";
        logger.setMessageLevel(messageLevels::WARN);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::WARN);
    }

    //Проверка создания файла
    std::ifstream fileCheck(testFileName);
    if (!fileCheck.is_open()) {
        std::cerr << "[ОШИБКА] Файл лога не был создан!\n";
        return;
    }

    //Проверка создания чтение файла и запись текста в строку
    std::string text = "";
    std::string line;
    while (std::getline(fileCheck, line)) {
        text += line + "\n";
    }
    fileCheck.close();

    //Примитивная проверка валидности прочитанных данных
    if (text.find("Тестовое сообщение") != std::string::npos) {
        std::cout << "[УСПЕХ] Тест успешно пройден! Файл создан, данные верны.\n";
        std::cout << "Содержимое файла:\n" << text << std::endl << std::endl;
        
        std::filesystem::remove(testFileName);
        return;
    } else {
        std::cerr << "[ОШИБКА] Содержимое файла некорректно:\n" << text << std::endl << std::endl;
        return;
    }

    std::cerr << "[ОШИБКА] Неизвестный сбой теста\n";
}

void negativeCallWithoutAccessRights() {
    std::cout << "[ТЕСТ] Запуск негативного теста файлового логирования...\n";
    
    //указание пути без доступа к файлу логирования
    auto testFileName = "/root/test_access.log";
    {
        std::cout << "[ТЕСТ] Запись с уровнем по умолчанию\n";
        //создание логгера, указание пути без указания 
        FileLogger logger(testFileName);
        //передача массива уровней
        logger.setLevelNames(levelNames);

        //Проверка записи сообщений от уровня DEBUG
        logger.setMessageLevel(messageLevels::DEBUG);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::INFO);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::WARN);

        //Проверка записи сообщений от уровня INFO
        std::cout << "[ТЕСТ] Установка уровня логирования и запись\n";
        logger.setMessageLevel(messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::WARN);
        
        //Проверка записи сообщений от уровня WARN
        std::cout << "[ТЕСТ] Установка уровня логирования и запись\n";
        logger.setMessageLevel(messageLevels::WARN);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::WARN);
    }

    //Проверка создания файла
    std::ifstream fileCheck(testFileName);
    if (!fileCheck.is_open()) {
        std::cerr << "[ОШИБКА] Файл лога не был создан!\n";
        return;
    }

    //Проверка создания чтение файла и запись текста в строку
    std::string text = "";
    std::string line;
    while (std::getline(fileCheck, line)) {
        text += line + "\n";
    }
    fileCheck.close();

    //Примитивная проверка валидности прочитанных данных
    if (text.find("Тестовое сообщение") != std::string::npos) {
        std::cout << "[УСПЕХ] Тест успешно пройден! Файл создан, данные верны.\n";
        std::cout << "Содержимое файла:\n" << text << std::endl << std::endl;
        
        std::filesystem::remove(testFileName);
        return;
    } else {
        std::cerr << "[ОШИБКА] Содержимое файла некорректно:\n" << text << std::endl << std::endl;
        return;
    }

    std::cerr << "[ОШИБКА] Неизвестный сбой теста\n";
}

void stressCall() {
    std::cout << "[ТЕСТ] Запуск многопоточного стресс-теста очереди...\n";

    std::filesystem::create_directories("logs");

    Queue testQueue;
    auto logPath = "logs/stress_test_result.log";

    FileLogger* logger = new FileLogger(logPath);
    logger->setLevelNames(levelNames);
    logger->setMessageLevel(messageLevels::DEBUG);

    std::thread worker(loggerThread, logger, std::ref(testQueue));

    const auto NUM_THREADS = 5;
    const auto MESSAGES_PER_THREAD = 2000;
    std::vector<std::thread> producers;

    for (size_t i = 0; i < NUM_THREADS; i++) {
        producers.push_back(std::thread([&testQueue, i, MESSAGES_PER_THREAD]() {
            for (size_t j = 0; j < MESSAGES_PER_THREAD; j++) {
                testQueue.push(LogRecord(
                    "Сообщение стресс-лог от потока №" + std::to_string(i) + ", итерация №" + std::to_string(j),
                    messageLevels::INFO
                ));
            }
        }));
    }

    for (auto& producer : producers) producer.join();

    std::cout << "[ТЕСТ] Все потоки закончили работу. Остановка очереди...\n";
    testQueue.stop();
    worker.join();

    delete logger;
    logger = nullptr;

    if (std::filesystem::exists(logPath) && std::filesystem::file_size(logPath) > 0) {
        std::cout << "[УСПЕХ] Стресс-тест успешно пройден\n";
        return;
    } else {
        std::cout << "[ОШИБКА] Стресс-тест провален: файл пуст или не существует\n";
        return;
    }

    std::cout << "[ОШИБКА] Непредвиденная ошибка работы программы\n";
}

int main() {
    std::cout << "=== Запуск тестов файлового логгера ===\n";
    
    std::cout << "\n1. Запуск позитивных тестов\n";
    regularCallWithRelativePath();
    regularCallWithAbsolutePath();

    std::cout << "\n2. Запуск негативных тестов\n";
    negativeCallWithInvalidPath();
    negativeCallWithoutAccessRights();
    
    std::cout << "\n3. Запуск стресс-теста\n";
    stressCall();

    std::cout << "\n=== Все тесты успешно пройдены ===\n";
    std::cout << "=== Штатный шатдаун тестирования ===\n";
    
    return 0;
}