#ifndef CITYMANAGER_H
#define CITYMANAGER_H

#include <vector>
#include "models/City.h"

class CityManager
{
public:
    CityManager() = default;

    City* findCity(const QString& name);
    City* findCityByFullName(const QString& fullName);
    QString getCityFullName(const QString& cityName);
    std::vector<City> getAllCities() const;
    std::vector<City> getRegularCities() const;

private:
    std::vector<City> cities = {
        City("Шереметьево", "Россия", true),
        City("Москва", "Россия"),
        City("Санкт-Петербург", "Россия"),
        City("Сочи", "Россия"),
        City("Екатеринбург", "Россия"),
        City("Новосибирск", "Россия"),
        City("Красноярск", "Россия"),
        City("Владивосток", "Россия"),
        City("Казань", "Россия"),
        City("Калининград", "Россия"),
        City("Минеральные Воды", "Россия"),
        City("Лондон", "Великобритания"),
        City("Париж", "Франция"),
        City("Берлин", "Германия"),
        City("Рим", "Италия"),
        City("Мадрид", "Испания"),
        City("Прага", "Чехия"),
        City("Стамбул", "Турция"),
        City("Амстердам", "Нидерланды"),
        City("Вена", "Австрия"),
        City("Афины", "Греция"),
        City("Дубай", "ОАЭ"),
        City("Токио", "Япония"),
        City("Сеул", "Южная Корея"),
        City("Пекин", "Китай"),
        City("Бангкок", "Таиланд"),
        City("Сингапур", "Сингапур"),
        City("Нью-Йорк", "США"),
        City("Лос-Анджелес", "США"),
        City("Майами", "США"),
        City("Торонто", "Канада"),
        City("Мехико", "Мексика"),
        City("Каир", "Египет"),
        City("Тель-Авив", "Израиль"),
        City("Дели", "Индия")
    };
};

#endif
