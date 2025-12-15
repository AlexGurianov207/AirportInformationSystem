#ifndef TRANSPORT_H
#define TRANSPORT_H

#include <QString>
#include <vector>
#include "models/Seat.h"

class Transport
{
public:
    Transport(const QString& registrationNumber, const QString& model)
        : registrationNumber(registrationNumber), model(model) {}
    
    virtual ~Transport() = default;
    
    virtual int getTotalCapacity() const = 0;
    virtual QString getTransportType() const = 0;
    virtual std::vector<Seat> getAllSeats() const = 0;
    
    virtual QString getInfo() const {
        return QString("%1 (%2)").arg(getModel()).arg(getRegistrationNumber());
    }
    
    QString getRegistrationNumber() const { return registrationNumber; }
    QString getModel() const { return model; }

private:
    QString registrationNumber;
    QString model;
};

#endif


