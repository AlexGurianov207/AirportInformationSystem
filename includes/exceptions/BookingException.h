#ifndef BOOKINGEXCEPTION_H
#define BOOKINGEXCEPTION_H

#include "exceptions/AirportException.h"

class BookingException : public AirportException
{
public:
    explicit BookingException(const QString& message);
};

#endif


