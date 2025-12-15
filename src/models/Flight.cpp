#include "models/Flight.h"
#include <iostream>
#include <iomanip>
#include <QDebug>

Flight::Flight()
    : id(0), priceEconomy(0), priceBusiness(0)
{
}

Flight::Flight(const FlightData& data)
    : id(data.id), flightNumber(data.number), departureCity(data.depCity),
    arrivalCity(data.arrCity), departureTime(data.depTime),
    arrivalTime(data.arrTime), priceEconomy(data.priceEcon),
    priceBusiness(data.priceBus), airplane(data.plane)
{
    qDebug() << "=== Flight Constructor ===";
    qDebug() << "ID:" << data.id;
    qDebug() << "Number:" << data.number;
    qDebug() << "Departure:" << data.depCity.getName();
    qDebug() << "Arrival:" << data.arrCity.getName();
    qDebug() << "Departure Time:" << data.depTime.toString("dd.MM.yyyy HH:mm");
    qDebug() << "Arrival Time:" << data.arrTime.toString("dd.MM.yyyy HH:mm");
    qDebug() << "Airplane:" << (data.plane ? data.plane->getModel() : "NULL");
    qDebug() << "=== Flight Created ===";
}

int Flight::getAvailableSeatsCount() const
{
    if (airplane) {
        return airplane->getAvailableSeats();
    }
    return 0;
}

bool Flight::hasDeparted() const
{
    return departureTime < QDateTime::currentDateTime();
}

std::map<QString, std::vector<Seat>> Flight::getAvailableSeatsGroupedByClass() const
{
    if (airplane) {
        return airplane->getAvailableSeatsGroupedByClass();
    }
    return std::map<QString, std::vector<Seat>>();
}

std::shared_ptr<Transport> Flight::getTransport() const
{
    return std::static_pointer_cast<Transport>(airplane);
}
