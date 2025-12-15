#ifndef AIRPORTSYSTEM_H
#define AIRPORTSYSTEM_H

#include "services/FlightService.h"
#include "services/BookingService.h"
#include "services/SearchService.h"
#include "services/FileService.h"
#include "models/CityManager.h"
#include "services/PersistenceManager.h"
#include <vector>
#include <map>
#include <utility>

class AirportSystem
{
public:
    explicit AirportSystem();

    AirportSystem(const AirportSystem&) = delete;
    AirportSystem& operator=(const AirportSystem&) = delete;

    AirportSystem(AirportSystem&& other) = delete;
    AirportSystem& operator=(AirportSystem&& other) = delete;

    ~AirportSystem();

    void addFlight(const Flight &flight) { flightService->addFlight(flight); }
    void removeFlight(int id) { flightService->removeFlight(id); }
    std::vector<Flight> getAllFlights() const { return flightService->getAllFlights(); }

    bool bookSeat(int flightId, const QString &seatNumber, const QString &passengerName)
    { return bookingService->bookSeat(flightId, seatNumber, passengerName); }
    bool cancelBooking(int flightId, const QString &seatNumber)
    { return bookingService->cancelBooking(flightId, seatNumber); }

    std::vector<Flight> searchFlights(const QString &criteria) const
    { return searchService->searchByFlightNumber(criteria); }
    std::vector<Flight> searchFlightsByDepartureCity(const QString &city) const
    { return searchService->searchByDepartureCity(city); }
    std::vector<Flight> searchFlightsByArrivalCity(const QString &city) const
    { return searchService->searchByArrivalCity(city); }
    std::vector<Flight> searchFlightsByRoute(const QString &from, const QString &to) const
    { return searchService->searchByRoute(from, to); }
    std::vector<Flight> getTodayFlights() const
    { return searchService->getTodayFlights(); }
    std::vector<Flight> getFlightsByDateRange(const QDate &start, const QDate &end) const
    { return searchService->getFlightsByDateRange(start, end); }

    Flight* findFlightById(int id) { return flightService->findFlightById(id); }
    CityManager& getCityManager() { return cityManager; }

    std::vector<Flight> getSortedFlightsForBoard() const;
    QString getFlightStatus(int flightId) const;

    std::vector<std::pair<Flight, Seat>> getAllBookings() const;
    bool validateBooking(int flightId, const QString& seatNumber, const QString& passengerName) const;
    QString getBookingStatus(int flightId) const;

    std::vector<Flight> performSearch(int searchType, const QString& searchText,
                                  const QString& departureCity, const QString& arrivalCity) const;

    bool isFlightNumberUnique(const QString& flightNumber, int excludeId = 0) const;

    std::map<QString, std::vector<Seat>> getAvailableSeatsGroupedByClass(int flightId) const;
    
    int getNextFlightId();
    
    void save() const;
    void load();
    
private:
    FlightService* flightService = new FlightService();
    BookingService* bookingService;
    SearchService* searchService;
    FileService* fileService;
    CityManager cityManager;
    PersistenceManager* persistenceManager;
};

#endif

