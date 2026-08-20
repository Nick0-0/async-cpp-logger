#include "FileLogger.h"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>

//Тестовый набор уровней
const enum messageLevels {
    DEBUG = 1,
    INFO,
    WARN
};
const std::vector<std::string> levelNames = {"DEBUG", "INFO", "WARN"};

//Позитивный тест на проверку работы файлового логгера
int main() {
    std::cout << "[ТЕСТ] Запуск теста логгирования в файл...\n";
    
    //указание относительного пути к файлу логирования
    auto testFileName = "test_output_default.log";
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
        return 1;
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
        std::cout << "Содержимое файла:\n" << text << std::endl;
        return 0;
    } else {
        std::cerr << "[ОШИБКА] Содержимое файла некорректно:\n" << text << std::endl;
        return 1;
    }

    std::cerr << "[ОШИБКА] Неизвестный сбой теста\n";
    return 1;
}