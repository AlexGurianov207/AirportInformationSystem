#include "utils/FlightValidator.h"
#include <QDateTime>
#include <QJsonObject>
#include <QJsonDocument>

FlightValidator::ValidationResult FlightValidator::validateFlightNumber(const QString& flightNumber)
{
    if (flightNumber.isEmpty()) {
        return ValidationResult(false, "Номер рейса не может быть пустым");
    }

    if (flightNumber.length() < 3) {
        return ValidationResult(false, "Номер рейса слишком короткий");
    }

    return ValidationResult(true);
}

FlightValidator::ValidationResult FlightValidator::validateCities(const City& departureCity, const City& arrivalCity)
{
    if (departureCity.getName() == arrivalCity.getName()) {
        return ValidationResult(false, "Города вылета и назначения не могут совпадать");
    }

    if (!departureCity.isOurAirport() && !arrivalCity.isOurAirport()) {
        return ValidationResult(false, "Рейс должен быть либо ИЗ нашего аэропорта, либо В наш аэропорт");
    }

    return ValidationResult(true);
}

FlightValidator::ValidationResult FlightValidator::validateTimes(const QDateTime& departureTime, const QDateTime& arrivalTime)
{
    if (!departureTime.isValid() || !arrivalTime.isValid()) {
        return ValidationResult(false, "Некорректное время вылета или прилета");
    }

    if (arrivalTime <= departureTime) {
        return ValidationResult(false, "Время прилета должно быть после времени вылета");
    }

    if (departureTime < QDateTime::currentDateTime()) {
        return ValidationResult(false, "Время вылета не может быть в прошлом");
    }

    if (departureTime.secsTo(arrivalTime) < 1800) {
        return ValidationResult(false, "Длительность полета должна быть не менее 30 минут");
    }

    return ValidationResult(true);
}

FlightValidator::ValidationResult FlightValidator::validateTimesForEdit(const QDateTime& departureTime, const QDateTime& arrivalTime)
{
    if (!departureTime.isValid() || !arrivalTime.isValid()) {
        return ValidationResult(false, "Некорректное время вылета или прилета");
    }

    if (arrivalTime <= departureTime) {
        return ValidationResult(false, "Время прилета должно быть после времени вылета");
    }

    if (departureTime.secsTo(arrivalTime) < 1800) {
        return ValidationResult(false, "Длительность полета должна быть не менее 30 минут");
    }

    return ValidationResult(true);
}

FlightValidator::ValidationResult FlightValidator::validatePrices(double economyPrice, double businessPrice)
{
    if (economyPrice < 1000 || economyPrice > 100000) {
        return ValidationResult(false, "Цена эконом-класса должна быть от 1000 до 100000 руб.");
    }

    if (businessPrice < 5000 || businessPrice > 300000) {
        return ValidationResult(false, "Цена бизнес-класса должна быть от 5000 до 300000 руб.");
    }

    if (businessPrice <= economyPrice) {
        return ValidationResult(false, "Цена бизнес-класса должна быть выше цены эконом-класса");
    }

    return ValidationResult(true);
}

FlightValidator::ValidationResult FlightValidator::validateFlight(const QString& flightNumber,
                                                                  const City& departureCity, const City& arrivalCity,
                                                                  const QDateTime& departureTime, const QDateTime& arrivalTime,
                                                                  double economyPrice, double businessPrice)
{
    if (auto numberResult = validateFlightNumber(flightNumber);!numberResult.isValid) return numberResult;

    if (auto citiesResult = validateCities(departureCity, arrivalCity);!citiesResult.isValid) return citiesResult;

    if (auto timesResult = validateTimes(departureTime, arrivalTime);!timesResult.isValid) return timesResult;

    if (auto pricesResult = validatePrices(economyPrice, businessPrice);!pricesResult.isValid) return pricesResult;

    return ValidationResult(true);
}

FlightValidator::ValidationResult FlightValidator::validateFlightForEdit(const QString& flightNumber,
                                                                          const City& departureCity, const City& arrivalCity,
                                                                          const QDateTime& departureTime, const QDateTime& arrivalTime,
                                                                          double economyPrice, double businessPrice)
{
    if (auto numberResult = validateFlightNumber(flightNumber);!numberResult.isValid) return numberResult;

    if (auto citiesResult = validateCities(departureCity, arrivalCity);!citiesResult.isValid) return citiesResult;

    if (auto timesResult = validateTimesForEdit(departureTime, arrivalTime);!timesResult.isValid) return timesResult;

    if (auto pricesResult = validatePrices(economyPrice, businessPrice);!pricesResult.isValid) return pricesResult;

    return ValidationResult(true);
}

FlightValidator::ValidationResult FlightValidator::validateFlightNumberSearch(const QString& flightNumber)
{
    if (flightNumber.isEmpty()) {
        return ValidationResult(false, "Введите номер рейса для поиска");
    }
    return ValidationResult(true);
}

FlightValidator::ValidationResult FlightValidator::validateDepartureCitySearch(const QString& city)
{
    if (city.isEmpty()) {
        return ValidationResult(false, "Выберите город вылета");
    }
    return ValidationResult(true);
}

FlightValidator::ValidationResult FlightValidator::validateArrivalCitySearch(const QString& city)
{
    if (city.isEmpty()) {
        return ValidationResult(false, "Выберите город назначения");
    }
    return ValidationResult(true);
}

FlightValidator::ValidationResult FlightValidator::validateRouteSearch(const QString& fromCity, const QString& toCity)
{
    if (fromCity.isEmpty() || toCity.isEmpty()) {
        return ValidationResult(false, "Выберите города вылета и назначения");
    }
    if (fromCity == toCity) {
        return ValidationResult(false, "Города вылета и назначения не могут совпадать");
    }
    return ValidationResult(true);
}

FlightValidator::ValidationResult FlightValidator::validateFlightJson(const QJsonObject& flightObj)
{
    const QStringList requiredFields = {"id", "flightNumber", "departureCity", "arrivalCity", "departureTime", "arrivalTime"};
    
    for (const QString& field : requiredFields) {
        if (!flightObj.contains(field)) {
            return ValidationResult(false, "Отсутствует обязательное поле: " + field);
        }
    }
    return ValidationResult(true);
}

FlightValidator::ValidationResult FlightValidator::validateFlightTimes(const QDateTime& depTime, const QDateTime& arrTime)
{
    if (!depTime.isValid() || !arrTime.isValid()) {
        return ValidationResult(false, "Некорректное время вылета или прилета");
    }
    return ValidationResult(true);
}
