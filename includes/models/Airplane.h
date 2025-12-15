#ifndef AIRPLANE_H
#define AIRPLANE_H

#include <QString>
#include <vector>
#include <QSharedPointer>
#include "models/Seat.h"
#include <map>
#include "models/Transport.h"

class Airplane : public Transport
{
public:
    explicit Airplane(const QString &regNumber = "", const QString &model = "");

    void initializeSeats(int businessRows, int premiumRows, int economyRows, int seatsPerRow);

    int getTotalCapacity() const override { return seats.size(); }
    QString getTransportType() const override { return "Самолет"; }
    std::vector<Seat> getAllSeats() const override { return seats; }
    
    QString getInfo() const override {
        return QString("Самолет %1 (%2)").arg(getModel()).arg(getRegistrationNumber());
    }
    
    int getTotalSeats() const { return seats.size(); }
    int getAvailableSeats() const;
    std::vector<Seat> getAvailableSeatsByClass(const QString &seatClass) const;

    bool bookSeat(const QString &seatNumber, const QString &passengerName);
    bool cancelSeatBooking(const QString &seatNumber);


    Seat* findSeat(const QString &seatNumber);

    std::map<QString, std::vector<Seat>> getAvailableSeatsGroupedByClass() const;
private:
    std::vector<Seat> seats;
};

#endif
