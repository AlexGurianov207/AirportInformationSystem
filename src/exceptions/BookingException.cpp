#include "exceptions/BookingException.h"

BookingException::BookingException(const QString& message) 
    : AirportException("Booking Error: " + message)
{
}


