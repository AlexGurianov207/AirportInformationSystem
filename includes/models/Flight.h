#ifndef FLIGHT_H
#define FLIGHT_H

#include <QString>
#include <QDateTime>
#include <QSharedPointer>
#include "models/City.h"
#include "models/Airplane.h"
#include "models/Transport.h"
#include <map>
#include <memory>
#include <iostream>

struct FlightData {
    int id;
    QString number;
    City depCity;
    City arrCity;
    QDateTime depTime;
    QDateTime arrTime;
    double priceEcon;
    double priceBus;
    std::shared_ptr<Airplane> plane;
};

class Flight
{
public:
    Flight();
    explicit Flight(const FlightData& data);

    int getId() const { return id; }
    QString getFlightNumber() const { return flightNumber; }
    City getDepartureCity() const { return departureCity; }
    City getArrivalCity() const { return arrivalCity; }
    QDateTime getDepartureTime() const { return departureTime; }
    QDateTime getArrivalTime() const { return arrivalTime; }
    double getPriceEconomy() const { return priceEconomy; }
    double getPriceBusiness() const { return priceBusiness; }
    std::shared_ptr<Airplane> getAirplane() const { return airplane; }

    int getAvailableSeatsCount() const;
    bool hasDeparted() const;

    std::map<QString, std::vector<Seat>> getAvailableSeatsGroupedByClass() const;

    std::shared_ptr<Transport> getTransport() const;

    friend std::ostream& operator<<(std::ostream& os, const Flight& flight)
    {
        os << "Flight[" << flight.id << "] "
           << flight.flightNumber.toStdString() << " "
           << flight.departureCity.getName().toStdString() << " -> "
           << flight.arrivalCity.getName().toStdString();
        return os;
    }

    friend bool operator==(const Flight& lhs, const Flight& rhs)
    {
        return lhs.id == rhs.id &&
               lhs.flightNumber == rhs.flightNumber;
    }

private:
    int id;
    QString flightNumber;
    City departureCity;
    City arrivalCity;
    QDateTime departureTime;
    QDateTime arrivalTime;
    double priceEconomy;
    double priceBusiness;
    std::shared_ptr<Airplane> airplane;
};

std::ostream& operator<<(std::ostream& os, const Flight& flight);
bool operator==(const Flight& lhs, const Flight& rhs);

#endif
