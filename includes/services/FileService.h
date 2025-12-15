#ifndef FILESERVICE_H
#define FILESERVICE_H

#include <QObject>
#include <vector>
#include <algorithm>
#include <ranges>
#include "models/Flight.h"
#include "services/FlightService.h"
#include "models/AirplaneFactory.h"
#include <memory>

class FileService
{
public:
    explicit FileService(FlightService* flightService);

    bool saveToFile(const QString &fileName = "flights.json")const;
    bool loadFromFile(const QString &fileName = "flights.json");
    void createTestData();

private:
    FlightService* flightService;

    std::shared_ptr<Airplane> createAirplaneFromJson(const QJsonObject &planeObj);
    void loadSeatBookings(std::shared_ptr<Airplane> airplane, const QJsonArray &seatsArray)const;

    bool validateAndLoadFile(const QString &fileName, QByteArray &data)const;
    bool validateJsonDocument(const QJsonDocument &doc, const QString &fileName);
    void processFlightArray(const QJsonArray &flightsArray);
    bool loadFlightFromJson(const QJsonObject &flightObj);
    std::shared_ptr<Airplane> createAirplaneFromFlightJson(const QJsonObject &flightObj);
    City createCityFromJson(const QJsonObject &flightObj, bool isDeparture)const;
};

#endif
