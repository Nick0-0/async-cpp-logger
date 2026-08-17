#include "FileLogger.h"
#include <iostream>
#include <fstream>
#include <string>

enum messageLevels {
    DEBUG = 1,
    INFO,
    WARN
};

int main() {
    std::cout << "[ТЕСТ] Запуск теста логгирования в файл...\n";
    
    std::string testFileName = "test_output_default.log";
    {
        std::cout << "[ТЕСТ] Запись с уровнем по умолчанию\n";
        FileLogger logger(testFileName);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::INFO);
        logger.log("Тестовое сообщение по умолчанию", messageLevels::WARN);

        std::cout << "[ТЕСТ] Установка уровня логирования и запись\n";
        logger.setMessageLevel(messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::WARN);
        
        std::cout << "[ТЕСТ] Установка уровня логирования и запись\n";
        logger.setMessageLevel(messageLevels::WARN);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::DEBUG);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::INFO);
        logger.log("Тестовое сообщение по установленному уровню", messageLevels::WARN);
    }

    std::ifstream fileCheck(testFileName);
    if (!fileCheck.is_open()) {
        std::cerr << "[ОШИБКА] Файл лога не был создан!\n";
        return 1;
    }

    std::string text = "";
    std::string line;
    while (std::getline(fileCheck, line)) {
        text += line + "\n";
    }
    fileCheck.close();

    if (text.find("Тестовое сообщение") != std::string::npos) {
        std::cout << "[УСПЕХ] Тест успешно пройден! Файл создан, данные верны.\n";
        std::cout << "Содержимое файла:\n" << text << std::endl;
        return 0;
    } else {
        std::cerr << "[ОШИБКА] Содержимое файла некорректно:\n" << text << std::endl;
        return 1;
    }

    return 5;
}