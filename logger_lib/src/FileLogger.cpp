#include "FileLogger.h"
#include <iostream>

FileLogger::FileLogger(const std::string& filename, const int lvl) {
    fileStream.open(filename, std::ios::app);
    if (!fileStream.is_open()) {
        std::cerr << "[ОШИБКА] Не удалось открыть файл для записи сообщений: " << filename << std::endl;
    }
    currentLevel = lvl;
}
FileLogger::~FileLogger() {
    if (fileStream.is_open()) fileStream.close();
    else std::cerr << "[ОШИБКА] Не удалось закрыть файловый поток\n";
}

void FileLogger::setMessageLevel(const int lvl) {
    std::cout << "[ПРЕДУПРЕЖДЕНИЕ] Изменен уровень логирования: " + std::to_string(currentLevel) + " -> " + std::to_string(lvl) + "\n";
    currentLevel = lvl;
}
void FileLogger::log(const std::string& msg, const int lvl) {
    if (fileStream.is_open() && lvl >= currentLevel) {
        fileStream << "[" << TimeUtils::getTime() << "] [" << getLevelName(lvl) << "] :\t" << msg << std::endl;
    } else {
        std::cerr << "[ОШИБКА] Невозможно записать текущее сообщение в файл\n";
    }
}