#ifndef AIRPORTEXCEPTION_H
#define AIRPORTEXCEPTION_H

#include <stdexcept>
#include <QString>

class AirportException : public std::exception
{
public:
    explicit AirportException(const QString& message);
    
    const char* what() const noexcept override;
    QString getQMessage() const;

private:
    std::string message;
};

#endif


