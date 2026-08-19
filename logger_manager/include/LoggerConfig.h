#pragma once
#include <string>
#include <fstream>
#include <unordered_map>
#include <algorithm>

class LoggerConfig {
private:
    std::unordered_map<std::string, std::string> config;

    std::string trim(const std::string& str) {
        size_t first = str.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) return "";
        size_t last = str.find_last_not_of(" \t\r\n");
        return str.substr(first, (last - first + 1));
    }
public:
    explicit LoggerConfig(const std::string& filepath) {
        std::fstream file(filepath);
        if (!file.is_open()) return;

        std::string line;
        while (std::getline(file, line)) {
            line = trim(line);
            if (line.empty() || line[0] == '#') continue;

            size_t equalsPos = line.find('=');
            if (equalsPos == std::string::npos) continue;

            std::string key = trim(line.substr(0, equalsPos));
            std::string value = trim(line.substr(equalsPos + 1));
            config[key] = value;
        }
    }

    std::string get(const std::string& key, const std::string& defaultValue = "") const {
        auto setting = config.find(key);
        if (setting != config.end()) {
            return setting->second;
        }

        return defaultValue;
    }

    int getInt(const std::string& key, int defaultValue = 0) const {
        auto setting = config.find(key);
        if (setting != config.end()) {
            return std::stoi(setting->second);
        }

        return defaultValue;
    }
};