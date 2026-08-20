#pragma once
#include <string>
#include <fstream>
#include <unordered_map>
#include <algorithm>

//Класс парсинга и хранения конфигурационных файлов
class LoggerConfig {
private:
    //Хеш-карта ключ-значение для хранения переменных окружения
    std::unordered_map<std::string, std::string> config;

    //Вспомогательный метод очистки от мусора (удаление пробелов, табуляции, символов переноса строк)
    std::string trim(const std::string& str) {
        //Индекс первого полезного символа
        auto first = str.find_first_not_of(" \t\r\n");
        //Если полезных символов нет - возвращаем пустую строку
        if (first == std::string::npos) return "";
        //Индекс последнего полезного символа
        auto last = str.find_last_not_of(" \t\r\n");
        return str.substr(first, (last - first + 1));
    }
public:
    explicit LoggerConfig(const std::string& filepath) {
        //Поток чтения файла конфигурации
        std::fstream file(filepath);
        if (!file.is_open()) return;

        //Построчно считываем весь файл
        std::string line;
        while (std::getline(file, line)) {
            //Очищаем строку от случайных пробелов
            line = trim(line);
            //Если комментарий - огнорируем
            if (line.empty() || line[0] == '#') continue;

            //Позиция знака равенства
            auto equalsPos = line.find('=');
            //Если такой нет - формат нарушен, пропускаем
            if (equalsPos == std::string::npos) continue;

            //Вырезаем все, что было до знака равенства
            auto key = trim(line.substr(0, equalsPos));
            //Вырезаем все, что было после
            auto value = trim(line.substr(equalsPos + 1));
            //Сохраняем пару в карту
            config[key] = value;
        }
    }

    //Метод безопасного получения строкового значения по ключу
    //Если ключ не найден, подстановка значения по умолчанию
    std::string get(const std::string& key, const std::string& defaultValue = "") const {
        //Ищем ключ внутри карты
        auto setting = config.find(key);
        //Если итератор не дошел до конца карты - настройка найдена
        if (setting != config.end()) {
            //Возвращаем значение
            return setting->second;
        }

        //Иначе возвращаем дефолт
        return defaultValue;
    }

    //Метод безопасного получения числового значения по ключу
    //Если ключ не найден, подстановка значения по умолчанию
    int getInt(const std::string& key, int defaultValue = 0) const {
        //Ищем ключ
        auto setting = config.find(key);
        //Если не конец - настройка найдена
        if (setting != config.end()) {
            //Перевод строки в число
            return std::stoi(setting->second);
        }

        //Иначе дефолт
        return defaultValue;
    }
};