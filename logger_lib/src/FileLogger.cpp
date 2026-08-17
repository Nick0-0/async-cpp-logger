#include "FileLogger.h"
#include <iostream>
#include <chrono>
#include <ctime>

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

std::string FileLogger::getTime() const {
    auto currentTime = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
    auto localTime = std::localtime(&currentTime);
    
    char buffer[16];
    std::strftime(buffer, sizeof(buffer), "%H:%M:%S", localTime);

    return std::string(buffer);
}

void FileLogger::setMessageLevel(const int lvl) {
    currentLevel = lvl;
}
void FileLogger::log(const std::string& msg, const int lvl) {
    if (fileStream.is_open() && lvl >= currentLevel) {
        fileStream << "[" << getTime() << "] [" << currentLevel << "] :\t" << msg << std::endl;
    } else {
        std::cerr << "Невозможно записать текущее сообщение в файл\n";
    }
}