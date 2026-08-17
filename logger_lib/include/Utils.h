#pragma once
#include <string>
#include <chrono>
#include <ctime>

class TimeUtils {
public:
    static std::string getTime() {
        auto currentTime = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        std::tm localTime{};
        localtime_r(&currentTime, &localTime);
    
        char buffer[16];
        std::strftime(buffer, sizeof(buffer), "%H:%M:%S", &localTime);

        return std::string(buffer);
    }
};