#pragma once
#include <string>
#include <chrono>
#include <ctime>

//Вспомогательный класс работы со временем
class TimeUtils {
public:
    //Статический метод получения времени лога
    static std::string getTime() {
        //Получаем текущую микросекунду системных часов
        //Переводим в стандартный системный тип time_t (секунды с 1970 года)
        auto currentTime = std::chrono::system_clock::to_time_t(std::chrono::system_clock::now());
        //Создаем пустую структуру для разложения секунд на часы:минуты:секунды
        std::tm localTime{};
        //перевод общих секунд в структуру локального времени
        localtime_r(&currentTime, &localTime);
    
        char buffer[16];
        //Форматирование данных структуры в текст
        std::strftime(buffer, sizeof(buffer), "%H:%M:%S", &localTime);

        return std::string(buffer);
    }
};