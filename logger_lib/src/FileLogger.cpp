#include "FileLogger.h"
#include <iostream>

FileLogger::FileLogger(const std::string& filename, const int lvl) {
    fileStream.open(filename, std::ios::app);
    if (!fileStream.is_open()) {
        std::cerr << "Не удалось открыть файл для записи сообщений: " << filename << std::endl;
    }
    currentLevel = lvl;
}
FileLogger::~FileLogger() {
    if (fileStream.is_open()) fileStream.close();
}

void FileLogger::setMessageLevel(const int lvl) {
    currentLevel = lvl;
}
void FileLogger::log(const std::string& msg, const int lvl) {
    if (fileStream.is_open() && lvl >= currentLevel) {
        fileStream << "[" << TimeUtils::getTime() << "] [" << lvl << "] :\t" << msg << std::endl;
    } else {
        std::cerr << "Невозможно записать текущее сообщение в файл\n";
    }
}