#include "services/BookingService.h"
#include "exceptions/BookingException.h"
#include "utils/IteratorRangeUtils.h"

BookingService::BookingService(FlightService* flightService)
    : flightService(flightService)
{
}

bool BookingService::bookSeat(int flightId, const QString &seatNumber, const QString &passengerName)
{
    const Flight* flight = flightService->findFlightById(flightId);
    if (!flight) {
        try {
            throw BookingException("Рейс с ID " + QString::number(flightId) + " не найден");
        } catch (const BookingException& e) {
            qDebug() << "Booking error:" << e.getQMessage();
            return false;
        }
    }

    if (flight->hasDeparted()) {
        try {
            throw BookingException("Невозможно забронировать место: рейс уже вылетел");
        } catch (const BookingException& e) {
            qDebug() << "Booking error:" << e.getQMessage();
            return false;
        }
    }

    auto transport = flight->getTransport();
    if (!transport) {
        return false;
    }
    
    (void)transport->getTransportType();
    
    auto airplane = flight->getAirplane();
    if (!airplane) {
        return false;
    }

    bool success = airplane->bookSeat(seatNumber, passengerName);

    if (success) {
        qDebug() << "Место" << seatNumber << "успешно забронировано для" << passengerName;
    } else {
        try {
            throw BookingException("Место " + seatNumber + " уже забронировано или не существует");
        } catch (const BookingException& e) {
            qDebug() << "Booking error:" << e.getQMessage();
        }
    }

    return success;
}

bool BookingService::cancelBooking(int flightId, const QString &seatNumber)
{
    const Flight* flight = flightService->findFlightById(flightId);
    if (!flight) {
        return false;
    }

    if (flight->hasDeparted()) {
        return false;
    }

    auto airplane = flight->getAirplane();
    if (!airplane) {
        return false;
    }

    bool success = airplane->cancelSeatBooking(seatNumber);

    return success;
}

std::vector<std::pair<Flight, Seat>> BookingService::getAllBookings() const
{
    std::vector<std::pair<Flight, Seat>> allBookings;
    auto allFlights = flightService->getAllFlights();

    for (const Flight& flight : allFlights) {
        auto airplane = flight.getAirplane();
        if (!airplane) continue;

        auto allSeats = airplane->getAllSeats();
        for (const Seat& seat : makeRange(allSeats)) {
            if (seat.getIsBooked()) {
                allBookings.emplace_back(flight, seat);
            }
        }
    }
    return allBookings;
}

bool BookingService::canBookSeat(int flightId, const QString& seatNumber) const
{
    const Flight* flight = flightService->findFlightById(flightId);
    if (!flight || flight->hasDeparted()) {
        return false;
    }

    auto airplane = flight->getAirplane();
    if (!airplane) return false;

    const Seat* seat = airplane->findSeat(seatNumber);
    return seat && !seat->getIsBooked();
}

QString BookingService::getBookingStatus(const Flight& flight) const
{
    return flight.hasDeparted() ? "Рейс вылетел" : "Забронировано";
}
