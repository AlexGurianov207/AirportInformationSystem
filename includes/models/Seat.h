#ifndef SEAT_H
#define SEAT_H

#include <QString>
#include <iostream>

class Seat
{
public:
    explicit Seat(const QString &number = "", const QString &seatClass = "Эконом");

    QString getNumber() const { return number; }
    QString getSeatClass() const { return seatClass; }
    bool getIsBooked() const { return isBooked; }
    QString getPassengerName() const { return passengerName; }

    bool book(const QString &passengerName);
    bool cancelBooking();

    friend std::ostream& operator<<(std::ostream& os, const Seat& seat)
    {
        os << "Seat[" << seat.number.toStdString() << "] "
           << seat.seatClass.toStdString()
           << (seat.isBooked ? " (Booked)" : " (Available)");
        return os;
    }

    friend bool operator==(const Seat& lhs, const Seat& rhs)
    {
        return lhs.number == rhs.number &&
               lhs.seatClass == rhs.seatClass &&
               lhs.isBooked == rhs.isBooked;
    }

private:
    QString number;
    QString seatClass;
    bool isBooked = false;
    QString passengerName = "";
};

std::ostream& operator<<(std::ostream& os, const Seat& seat);
bool operator==(const Seat& lhs, const Seat& rhs);

#endif
