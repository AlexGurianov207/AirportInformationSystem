#include "services/FlightService.h"
#include "models/Flight.h"

void FlightService::addFlight(const Flight &flight) {
    if (auto it = std::ranges::find_if(flights,
                                       [&flight](const Flight& f) { return f == flight; });it != flights.end()) {
        return;
    }
    
    flights.push_back(flight);
    notifyChange();
}

void FlightService::removeFlight(int id) {
    auto [newEnd, oldEnd] = std::ranges::remove_if(flights,
                                                   [id](const Flight &f) { return f.getId() == id; });

    flights.erase(newEnd, oldEnd);
    notifyChange();
}

void FlightService::notifyChange()const
{
    if (onChangeCallback) {
        onChangeCallback();
    }
}

std::vector<Flight> FlightService::getAllFlights() const {
    return flights;
}

Flight* FlightService::findFlightById(int id) {    
    if (auto it = std::ranges::find_if(flights,
                                       [id](const Flight& f) { return f.getId() == id; });it != flights.end()) {
        return std::to_address(it);
    }
    return nullptr;
}

bool FlightService::isFlightNumberUnique(const QString& flightNumber, int excludeId) const
{
    return std::ranges::none_of(flights,
                                [&flightNumber, excludeId](const Flight& flight) {
                                    return flight.getId() != excludeId && flight.getFlightNumber() == flightNumber;
                                });
}

int FlightService::getNextFlightId()
{
    int maxId = 0;
    for (const auto& flight : flights) {
        if (flight.getId() > maxId) {
            maxId = flight.getId();
        }
    }
    if (maxId >= nextFlightId) {
        nextFlightId = maxId + 1;
    }
    return nextFlightId++;
}

