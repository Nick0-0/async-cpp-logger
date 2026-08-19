#pragma once
#include <string>
#include <vector>
#include <atomic>

class ILogger {
private:
    std::vector<std::string> levelNames;
protected:
    std::atomic<int> currentLevel;
    
    std::string getLevelName(const int lvl) {
        if (levelNames.empty() || lvl < 1 || lvl > static_cast<int>(levelNames.size())) {
            return std::to_string(lvl);
        }
        return levelNames[lvl - 1];
    }
public:
    static constexpr int defaultLevel = 1;
    virtual ~ILogger() = default;

    virtual void setMessageLevel(const int lvl) = 0;
    void setLevelNames(const std::vector<std::string>& names) {
        levelNames = names;
    }
    virtual void log(const std::string& message, const int lvl) = 0;
};