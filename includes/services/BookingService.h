#ifndef BOOKINGSERVICE_H
#define BOOKINGSERVICE_H

#include <QObject>
#include "services/FlightService.h"
#include <vector>
#include <utility>

class BookingService
{
public:
    explicit BookingService(FlightService* flightService);

    bool bookSeat(int flightId, const QString &seatNumber, const QString &passengerName);
    bool cancelBooking(int flightId, const QString &seatNumber);

    std::vector<std::pair<Flight, Seat>> getAllBookings() const;
    bool canBookSeat(int flightId, const QString& seatNumber) const;
    QString getBookingStatus(const Flight& flight) const;

private:
    FlightService* flightService;
};

#endif
