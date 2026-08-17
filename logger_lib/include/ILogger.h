#pragma once
#include <string>

class ILogger {
public:
    static constexpr int defaultLevel = 1;
    virtual ~ILogger() = default;

    virtual void setMessageLevel(const int lvl) = 0;
    virtual void log(const std::string& message, const int lvl) = 0;
};