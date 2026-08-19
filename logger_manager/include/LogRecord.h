#pragma once
#include <string>

struct LogRecord {
    std::string message;
    int level;

    LogRecord(const std::string& msg, const int lvl) : message(msg), level(lvl) {}
};