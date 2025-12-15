#include "models/Airplane.h"
#include "models/Seat.h"
#include <QDebug>
#include <algorithm>

Airplane::Airplane(const QString &regNumber, const QString &model)
    : Transport(regNumber, model)
{
}

void Airplane::initializeSeats(int businessRows, int premiumRows, int economyRows, int seatsPerRow)
{
    seats.clear();

    int rowNumber = 1;

    for (int row = 0; row < businessRows; ++row) {
        for (int seatNum = 0; seatNum < seatsPerRow; ++seatNum) {
            char seatLetter = 'A' + seatNum;
            QString seatNumber = QString(seatLetter) + QString::number(rowNumber);
            seats.emplace_back(seatNumber, "Бизнес");
        }
        rowNumber++;
    }

    for (int row = 0; row < premiumRows; ++row) {
        for (int seatNum = 0; seatNum < seatsPerRow; ++seatNum) {
            char seatLetter = 'A' + seatNum;
            QString seatNumber = QString(seatLetter) + QString::number(rowNumber);
            seats.emplace_back(seatNumber, "Премиум");
        }
        rowNumber++;
    }

    for (int row = 0; row < economyRows; ++row) {
        for (int seatNum = 0; seatNum < seatsPerRow; ++seatNum) {
            char seatLetter = 'A' + seatNum;
            QString seatNumber = QString(seatLetter) + QString::number(rowNumber);
            seats.emplace_back(seatNumber, "Эконом");
        }
        rowNumber++;
    }
}

int Airplane::getAvailableSeats() const
{
    int count = 0;
    for (const auto &seat : seats) {
        if (!seat.getIsBooked()) {
            count++;
        }
    }
    return count;
}

std::vector<Seat> Airplane::getAvailableSeatsByClass(const QString &seatClass) const
{
    std::vector<Seat> result;
    for (const auto &seat : seats) {
        if (seat.getSeatClass() == seatClass && !seat.getIsBooked()) {
            result.push_back(seat);
        }
    }
    return result;
}

bool Airplane::bookSeat(const QString &seatNumber, const QString &passengerName)
{
    if (Seat* seat = findSeat(seatNumber); seat && !seat->getIsBooked()) {
        return seat->book(passengerName);
    }
    return false;
}

bool Airplane::cancelSeatBooking(const QString &seatNumber)
{
    if (Seat* seat = findSeat(seatNumber); seat && seat->getIsBooked()) {
        return seat->cancelBooking();
    }
    return false;
}

Seat* Airplane::findSeat(const QString &seatNumber)
{
    if (auto it = std::ranges::find_if(seats,
                                       [&seatNumber](const Seat& s) { return s.getNumber() == seatNumber; });it != seats.end()) {
        return std::to_address(it);
    }
    return nullptr;
}

std::map<QString, std::vector<Seat>> Airplane::getAvailableSeatsGroupedByClass() const
{
    std::map<QString, std::vector<Seat>> groupedSeats;

    for (const auto &seat : seats) {
        if (!seat.getIsBooked()) {
            groupedSeats[seat.getSeatClass()].push_back(seat);
        }
    }

    return groupedSeats;
}
