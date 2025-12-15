#include "models/AirplaneFactory.h"

std::shared_ptr<Airplane> AirplaneFactory::createAirplane(const QString& model)
{
    QString regNumber = "RA-" + QString::number(QRandomGenerator::global()->bounded(10000, 100000));

    auto airplane = std::make_shared<Airplane>(regNumber, model);

    if (model == "Boeing 737-800") {
        airplane->initializeSeats(3, 5, 22, 6);
    } else if (model == "Airbus A320") {
        airplane->initializeSeats(3, 5, 22, 6);
    } else if (model == "Boeing 777") {
        airplane->initializeSeats(6, 8, 31, 8);
    } else if (model == "Airbus A330") {
        airplane->initializeSeats(4, 6, 25, 8);
    } else {
        airplane->initializeSeats(3, 5, 22, 6);
    }

    return airplane;
}
