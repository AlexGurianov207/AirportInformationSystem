#include "exceptions/AirportException.h"

AirportException::AirportException(const QString& message) 
    : message(message.toStdString())
{
}

const char* AirportException::what() const noexcept
{
    return message.c_str();
}

QString AirportException::getQMessage() const
{
    return QString::fromStdString(message);
}


