#pragma once
#include <string>
#include <vector>
#include <atomic>

//Абстрактный интерфейс логгеров
class ILogger {
private:
    //Список названий уровней
    std::vector<std::string> levelNames;
protected:
    //Атомарный указатель на текущий уровень.
    //Атомарноть защищает от состояния гонки потоков
    std::atomic<int> currentLevel;
    
    //Вспомогательный метод получения названия уровня для записи лога
    std::string getLevelName(const int lvl) {
        if (levelNames.empty() || lvl < 1 || lvl > static_cast<int>(levelNames.size())) {
            return std::to_string(lvl);
        }
        return levelNames[lvl - 1];
    }
public:
    //Общая константная переменная уровня. Вычисляется в момент сборки программы
    static constexpr int defaultLevel = 1;
    virtual ~ILogger() = default;

    //Метод установки уровня сообщения
    virtual void setMessageLevel(const int lvl) = 0;
    //Метод установки списка уровней
    void setLevelNames(const std::vector<std::string>& names) {
        levelNames = names;
    }
    //Метод логгирования сообщения
    virtual void log(const std::string& message, const int lvl) = 0;
};