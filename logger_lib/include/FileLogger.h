#pragma once
#include "ILogger.h"
#include <fstream>

class FileLogger : public ILogger {
private:
    int currentLevel;
    std::ofstream fileStream;
    
    std::string getTime() const;
public:
    FileLogger(const std::string& filename, const int lvl = defaultLevel);
    ~FileLogger() override;

    void setMessageLevel(const int lvl) override;
    void log(const std::string& message, const int lvl) override;
};