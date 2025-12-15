#include "models/CityManager.h"
#include <QDebug>

City* CityManager::findCity(const QString& name)
{
    QString searchName = name;

    if (name.contains("(")) {
        searchName = name.left(name.indexOf("(")).trimmed();
    }

    for (auto& city : cities) {
        if (city.getName() == searchName) {
            return &city;
        }
    }
    return nullptr;
}

std::vector<City> CityManager::getAllCities() const
{
    return cities;
}

City* CityManager::findCityByFullName(const QString& fullName)
{
    QString cityName = fullName;
    if (fullName.contains("(")) {
        cityName = fullName.left(fullName.indexOf("(")).trimmed();
    }

    return findCity(cityName);
}

QString CityManager::getCityFullName(const QString& cityName)
{
    if (const City* city = findCity(cityName)) {
        return city->getFullName();
    }
    return cityName;
}

std::vector<City> CityManager::getRegularCities() const
{
    std::vector<City> result;
    for (const auto& city : cities) {
        if (!city.isOurAirport()) {
            result.push_back(city);
        }
    }
    return result;
}
