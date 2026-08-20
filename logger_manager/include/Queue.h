#pragma once
#include "LogRecord.h"
#include <queue>
#include <mutex>
#include <condition_variable>

//Класс очереди для хранения записей логов
class Queue {
private:
    //Очередь логов
    std::queue<LogRecord> queue;
    //Замок мьютех для потокобезопасной работы
    std::mutex mutex;
    //Условная переменная для усыпления/пробуждения потока
    std::condition_variable signal;
    //Флаг остановки очереди
    bool isStopped = false;
public:
    Queue() = default;

    void push(const LogRecord& record);
    bool pop(LogRecord& record);

    void stop();
};