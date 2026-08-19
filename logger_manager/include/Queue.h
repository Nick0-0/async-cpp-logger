#pragma once
#include "LogRecord.h"
#include <queue>
#include <mutex>
#include <condition_variable>

class Queue {
private:
    std::queue<LogRecord> queue;
    std::mutex mutex;
    std::condition_variable signal;
    bool isStopped = false;
public:
    Queue() = default;

    void push(const LogRecord& record);
    bool pop(LogRecord& record);

    void stop();
};