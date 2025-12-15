#include "services/SearchService.h"
#include <QDate>
#include "utils/ContainerUtils.h"
#include "utils/IteratorRangeUtils.h"
#include "models/Flight.h"
#include <algorithm>

SearchService::SearchService(FlightService* flightService)
    : flightService(flightService)
{
}

std::vector<Flight> SearchService::searchByFlightNumber(const QString &number) const
{
    std::vector<Flight> results;
    auto allFlights = flightService->getAllFlights();

    for (const Flight& flight : allFlights) {
        if (flight.getFlightNumber().contains(number, Qt::CaseInsensitive)) {
            results.push_back(flight);
        }
    }
    return results;
}

std::vector<Flight> SearchService::searchByDepartureCity(const QString &city) const
{
    std::vector<Flight> results;
    auto allFlights = flightService->getAllFlights();

    for (const auto &flight : allFlights) {
        if (flight.getDepartureCity().getName().contains(city, Qt::CaseInsensitive)) {
            results.push_back(flight);
        }
    }
    return results;
}

std::vector<Flight> SearchService::searchByArrivalCity(const QString &city) const
{
    std::vector<Flight> results;
    auto allFlights = flightService->getAllFlights();

    for (const auto &flight : allFlights) {
        if (flight.getArrivalCity().getName().contains(city, Qt::CaseInsensitive)) {
            results.push_back(flight);
        }
    }
    return results;
}

std::vector<Flight> SearchService::searchByRoute(const QString &from, const QString &to) const
{
    std::vector<Flight> results;
    auto allFlights = flightService->getAllFlights();

    for (const auto &flight : allFlights) {
        if (flight.getDepartureCity().getName() == from &&
            flight.getArrivalCity().getName() == to) {
            auto it = findInContainer(results, flight);
            if (it == results.end()) {
                results.push_back(flight);
            }
        }
    }
    return results;
}

std::vector<Flight> SearchService::getTodayFlights() const
{
    std::vector<Flight> results;
    QDate today = QDate::currentDate();
    auto allFlights = flightService->getAllFlights();

    for (const auto &flight : allFlights) {
        if (flight.getDepartureTime().date() == today) {
            results.push_back(flight);
        }
    }
    return results;
}

std::vector<Flight> SearchService::getFlightsByDateRange(const QDate &start, const QDate &end) const
{
    std::vector<Flight> results;
    auto allFlights = flightService->getAllFlights();

    for (const auto &flight : allFlights) {
        QDate flightDate = flight.getDepartureTime().date();
        if (flightDate >= start && flightDate <= end) {
            results.push_back(flight);
        }
    }
    return results;
}

std::vector<Flight> SearchService::getSortedFlightsByDeparture() const
{
    auto allFlights = flightService->getAllFlights();
    sortContainer(allFlights, [](const Flight &a, const Flight &b) {
        return a.getDepartureTime() < b.getDepartureTime();
    });
    return allFlights;
}

QString SearchService::getFlightStatus(const Flight& flight) const
{
    if (flight.getDepartureTime() < QDateTime::currentDateTime()) {
        return "Вылетел";
    } else if (flight.getDepartureTime() < QDateTime::currentDateTime().addSecs(3600)) {
        return "Регистрация";
    }
    return "По расписанию";
}


