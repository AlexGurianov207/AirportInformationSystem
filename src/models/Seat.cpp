#include "models/Seat.h"
#include <iostream>
#include <iomanip>

Seat::Seat(const QString &number, const QString &seatClass)
    : number(number), seatClass(seatClass)
{
}

bool Seat::book(const QString &newPassengerName)
{
    if (isBooked) {
        return false;
    }

    passengerName = newPassengerName;
    isBooked = true;
    return true;
}

bool Seat::cancelBooking()
{
    if (!isBooked) {
        return false;
    }

    passengerName = "";
    isBooked = false;
    return true;
}
