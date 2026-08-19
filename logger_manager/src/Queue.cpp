#include "Queue.h"

void Queue::push(const LogRecord& record) {
    std::lock_guard<std::mutex> lock(mutex);
    if (isStopped) return;

    queue.push(record);
    signal.notify_one();
}

bool Queue::pop(LogRecord& record) {
    std::unique_lock<std::mutex> lock(mutex);

    signal.wait(lock, [this]() {
        return !queue.empty() || isStopped;
    });

    if (queue.empty() && isStopped) {
        return false;
    }

    record = queue.front();
    queue.pop();

    return true;
}

void Queue::stop() {
    std::lock_guard<std::mutex> lock(mutex);
    isStopped = true;
    signal.notify_all();
}