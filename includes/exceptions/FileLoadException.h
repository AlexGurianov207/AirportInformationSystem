#ifndef FILELOADEXCEPTION_H
#define FILELOADEXCEPTION_H

#include "exceptions/AirportException.h"

class FileLoadException : public AirportException
{
public:
    explicit FileLoadException(const QString& message);
};

#endif


