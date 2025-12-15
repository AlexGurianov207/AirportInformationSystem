#ifndef SEARCHSERVICE_H
#define SEARCHSERVICE_H

#include <vector>
#include "services/FlightService.h"

class SearchService
{
public:
    explicit SearchService(FlightService* flightService);

    std::vector<Flight> searchByFlightNumber(const QString &number) const;
    std::vector<Flight> searchByDepartureCity(const QString &city) const;
    std::vector<Flight> searchByArrivalCity(const QString &city) const;
    std::vector<Flight> searchByRoute(const QString &from, const QString &to) const;
    std::vector<Flight> getTodayFlights() const;
    std::vector<Flight> getFlightsByDateRange(const QDate &start, const QDate &end) const;

    std::vector<Flight> getSortedFlightsByDeparture() const;
    QString getFlightStatus(const Flight& flight) const;

private:
    FlightService* flightService;
};

#endif
