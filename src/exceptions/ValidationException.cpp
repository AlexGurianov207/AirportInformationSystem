#include "exceptions/ValidationException.h"

ValidationException::ValidationException(const QString& message) 
    : AirportException("Validation Error: " + message)
{
}


