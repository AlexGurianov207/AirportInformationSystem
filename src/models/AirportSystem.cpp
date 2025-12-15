#include "models/AirportSystem.h"
#include "utils/FlightValidator.h"

AirportSystem::AirportSystem()
{
    fileService = new FileService(flightService);
    persistenceManager = new PersistenceManager(flightService, fileService);
    
    persistenceManager->enableAutoSave(true);
    flightService->setOnChangeCallback([this]() {
        if (persistenceManager && persistenceManager->isAutoSaveEnabled()) {
            persistenceManager->save();
        }
    });
    
    bookingService = new BookingService(flightService);
    searchService = new SearchService(flightService);

    persistenceManager->load();
}

AirportSystem::~AirportSystem()
{
    if (persistenceManager) {
        persistenceManager->save();
    }
    
    delete persistenceManager;
    delete fileService;
    delete searchService;
    delete bookingService;
    delete flightService;
}

std::vector<Flight> AirportSystem::getSortedFlightsForBoard() const
{
    return searchService->getSortedFlightsByDeparture();
}

QString AirportSystem::getFlightStatus(int flightId) const
{
    if (const Flight* flight = flightService->findFlightById(flightId)) {
        return searchService->getFlightStatus(*flight);
    }
    return "Неизвестно";
}

std::vector<std::pair<Flight, Seat>> AirportSystem::getAllBookings() const
{
    return bookingService->getAllBookings();
}

bool AirportSystem::validateBooking(int flightId, const QString& seatNumber, const QString& passengerName) const
{
    if (seatNumber.isEmpty() || passengerName.isEmpty()) {
        return false;
    }
    return bookingService->canBookSeat(flightId, seatNumber);
}

QString AirportSystem::getBookingStatus(int flightId) const
{
    if (const Flight* flight = flightService->findFlightById(flightId)) {
        return bookingService->getBookingStatus(*flight);
    }
    return "Неизвестно";
}

std::vector<Flight> AirportSystem::performSearch(int searchType, const QString& searchText,
                                             const QString& departureCity, const QString& arrivalCity) const
{
    switch (searchType) {
    case 0: {
        if (auto result = FlightValidator::validateFlightNumberSearch(searchText);!result.isValid) {
            return std::vector<Flight>();
        }
        return searchService->searchByFlightNumber(searchText);
    }

    case 1: {
        if (auto result = FlightValidator::validateDepartureCitySearch(departureCity);!result.isValid) {
            return std::vector<Flight>();
        }
        return searchService->searchByDepartureCity(departureCity);
    }

    case 2: {
        if (auto result = FlightValidator::validateArrivalCitySearch(arrivalCity);!result.isValid) {
            return std::vector<Flight>();
        }
        return searchService->searchByArrivalCity(arrivalCity);
    }

    case 3: {
        if (auto result = FlightValidator::validateRouteSearch(departureCity, arrivalCity);!result.isValid) {
            return std::vector<Flight>();
        }
        return searchService->searchByRoute(departureCity, arrivalCity);
    }

    default:
        return std::vector<Flight>();
    }
}

bool AirportSystem::isFlightNumberUnique(const QString& flightNumber, int excludeId) const
{
    return flightService->isFlightNumberUnique(flightNumber, excludeId);
}

std::map<QString, std::vector<Seat>> AirportSystem::getAvailableSeatsGroupedByClass(int flightId) const
{
    if (const Flight* flight = flightService->findFlightById(flightId)) {
        return flight->getAvailableSeatsGroupedByClass();
    }
    return std::map<QString, std::vector<Seat>>();
}

int AirportSystem::getNextFlightId()
{
    return flightService->getNextFlightId();
}

void AirportSystem::save() const
{
    if (persistenceManager) {
        persistenceManager->save();
    }
}

void AirportSystem::load()
{
    if (persistenceManager) {
        persistenceManager->load();
    }
}

