#include "exceptions/FileLoadException.h"

FileLoadException::FileLoadException(const QString& message) 
    : AirportException("File Load Error: " + message)
{
}


