#ifndef FLIGHTSERVICE_H
#define FLIGHTSERVICE_H

#include <QObject>
#include <vector>
#include <algorithm>
#include <ranges>
#include <functional>
#include "models/Flight.h"

class PersistenceManager;

class FlightService
{
public:
    explicit FlightService() = default;
    
    void setOnChangeCallback(const std::function<void()>& callback) { onChangeCallback = callback; }

    void addFlight(const Flight &flight);
    void removeFlight(int id);
    std::vector<Flight> getAllFlights() const;
    Flight* findFlightById(int id);

    bool isFlightNumberUnique(const QString& flightNumber, int excludeId = 0) const;
    
    int getNextFlightId();

private:
    void notifyChange()const;
    
    std::vector<Flight> flights;
    int nextFlightId = 1;
    std::function<void()> onChangeCallback;
};

#endif
