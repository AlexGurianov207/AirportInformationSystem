#ifndef FLIGHTVALIDATOR_H
#define FLIGHTVALIDATOR_H

#include <QString>
#include <QDateTime>
#include "models/City.h"

class FlightValidator
{
public:
    struct ValidationResult {
        bool isValid;
        QString errorMessage;

        explicit ValidationResult(bool valid = true, const QString& error = "")
            : isValid(valid), errorMessage(error) {}
    };

    static ValidationResult validateFlightNumber(const QString& flightNumber);
    static ValidationResult validateCities(const City& departureCity, const City& arrivalCity);
    static ValidationResult validateTimes(const QDateTime& departureTime, const QDateTime& arrivalTime);
    static ValidationResult validateTimesForEdit(const QDateTime& departureTime, const QDateTime& arrivalTime);
    static ValidationResult validatePrices(double economyPrice, double businessPrice);
    static ValidationResult validateFlight(const QString& flightNumber,
                                           const City& departureCity, const City& arrivalCity,
                                           const QDateTime& departureTime, const QDateTime& arrivalTime,
                                           double economyPrice, double businessPrice);
    
    static ValidationResult validateFlightForEdit(const QString& flightNumber,
                                                   const City& departureCity, const City& arrivalCity,
                                                   const QDateTime& departureTime, const QDateTime& arrivalTime,
                                                   double economyPrice, double businessPrice);

    static ValidationResult validateFlightNumberSearch(const QString& flightNumber);
    static ValidationResult validateDepartureCitySearch(const QString& city);
    static ValidationResult validateArrivalCitySearch(const QString& city);
    static ValidationResult validateRouteSearch(const QString& fromCity, const QString& toCity);

    static ValidationResult validateFlightJson(const QJsonObject& flightObj);
    static ValidationResult validateFlightTimes(const QDateTime& depTime, const QDateTime& arrTime);

private:
    FlightValidator() = delete;
};

#endif
