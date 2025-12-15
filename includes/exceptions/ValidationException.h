#ifndef VALIDATIONEXCEPTION_H
#define VALIDATIONEXCEPTION_H

#include "exceptions/AirportException.h"

class ValidationException : public AirportException
{
public:
    explicit ValidationException(const QString& message);
};

#endif


