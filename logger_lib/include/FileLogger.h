#pragma once
#include "ILogger.h"
#include "Utils.h"
#include <fstream>

//Класс логгера в файл
class FileLogger : public ILogger {
private:
    //Файловый поток
    std::ofstream fileStream;
public:
    FileLogger(const std::string& filename, const int lvl = defaultLevel);
    ~FileLogger() override;

    void setMessageLevel(const int lvl) override;
    void log(const std::string& message, const int lvl) override;
};