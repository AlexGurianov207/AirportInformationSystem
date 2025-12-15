#include "services/FileService.h"
#include <QDebug>
#include <QFile>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QDir>
#include "exceptions/FileLoadException.h"
#include "exceptions/ValidationException.h"
#include "models/Flight.h"
#include "utils/ContainerUtils.h"
#include "utils/IteratorRangeUtils.h"
#include "utils/FlightValidator.h"

FileService::FileService(FlightService* flightService)
    : flightService(flightService)
{
}

bool FileService::saveToFile(const QString &fileName)const
{
    qDebug() << "=== FileService: saveToFile() ===";

    QJsonArray flightsArray;
    auto allFlights = flightService->getAllFlights();

    for (const Flight &flight : allFlights) {
        QJsonObject flightObj;
        flightObj["id"] = flight.getId();
        flightObj["flightNumber"] = flight.getFlightNumber();

        flightObj["departureCity"] = flight.getDepartureCity().getName();
        flightObj["departureCountry"] = flight.getDepartureCity().getCountry();
        flightObj["departureIsOurAirport"] = flight.getDepartureCity().isOurAirport();

        flightObj["arrivalCity"] = flight.getArrivalCity().getName();
        flightObj["arrivalCountry"] = flight.getArrivalCity().getCountry();
        flightObj["arrivalIsOurAirport"] = flight.getArrivalCity().isOurAirport();

        flightObj["departureTime"] = flight.getDepartureTime().toString(Qt::ISODate);
        flightObj["arrivalTime"] = flight.getArrivalTime().toString(Qt::ISODate);
        flightObj["priceEconomy"] = flight.getPriceEconomy();
        flightObj["priceBusiness"] = flight.getPriceBusiness();

        if (auto airplane = flight.getAirplane()) {
            QJsonObject planeObj;
            planeObj["registrationNumber"] = airplane->getRegistrationNumber();
            planeObj["model"] = airplane->getModel();

            QJsonArray seatsArray;
            auto allSeats = airplane->getAllSeats();
            for (const Seat &seat : allSeats) {
                QJsonObject seatObj;
                seatObj["number"] = seat.getNumber();
                seatObj["class"] = seat.getSeatClass();
                seatObj["isBooked"] = seat.getIsBooked();
                seatObj["passengerName"] = seat.getPassengerName();
                seatsArray.append(seatObj);
            }
            planeObj["seats"] = seatsArray;
            flightObj["airplane"] = planeObj;
        }

        flightsArray.append(flightObj);
        qDebug() << " - Saved flight:" << flight.getFlightNumber() << "ID:" << flight.getId();
    }

    QJsonDocument doc(flightsArray);
    QFile file(fileName);

    if (file.open(QIODevice::WriteOnly)) {
        file.write(doc.toJson());
        file.close();
        qDebug() << " SUCCESS: Saved" << allFlights.size() << "flights";
        return true;
    } else {
        qDebug() << " FAILED: Could not save file:" << file.errorString();
        return false;
    }
}

bool FileService::loadFromFile(const QString &fileName)
{
    qDebug() << "=== FileService: loadFromFile() ===";
    
    try {
        QByteArray data;
        if (!validateAndLoadFile(fileName, data)) {
            return false;
        }

        QJsonDocument doc = QJsonDocument::fromJson(data);
        if (!validateJsonDocument(doc, fileName)) {
            return false;
        }

        QJsonArray flightsArray = doc.array();
        qDebug() << "Found" << flightsArray.size() << "flights in file";

        processFlightArray(flightsArray);

        return true;
    } catch (const FileLoadException& e) {
        qDebug() << "FileLoadException in loadFromFile:" << e.getQMessage();
        createTestData();
        return false;
    }
}

bool FileService::validateAndLoadFile(const QString &fileName, QByteArray &data)const
{
    QFile file(fileName);

    if (!file.exists()) {
        qDebug() << " File does not exist, creating test data";
        throw FileLoadException("Файл не существует: " + fileName);
    }

    if (!file.open(QIODevice::ReadOnly)) {
        qDebug() << " Could not open file:" << file.errorString();
        throw FileLoadException("Не удалось открыть файл: " + fileName + " - " + file.errorString());
    }

    data = file.readAll();
    file.close();

    if (data.isEmpty()) {
        qDebug() << " File is empty, creating test data";
        throw FileLoadException("Файл пуст или не может быть прочитан: " + fileName);
    }

    return true;
}

bool FileService::validateJsonDocument(const QJsonDocument &doc, const QString &fileName)
{
    if (doc.isNull() || !doc.isArray()) {
        qDebug() << " Invalid JSON document, creating test data";
        QFile::rename(fileName, fileName + ".corrupted");
        createTestData();
        return false;
    }

    return true;
}

void FileService::processFlightArray(const QJsonArray &flightsArray)
{
    int successfullyLoaded = 0;

    for (int i = 0; i < flightsArray.size(); ++i) {
        QJsonValue flightValue = flightsArray[i];

        if (!flightValue.isObject()) {
            qDebug() << " Skipping non-object at index" << i;
            continue;
        }

        QJsonObject flightObj = flightValue.toObject();

        if (loadFlightFromJson(flightObj)) {
            successfullyLoaded++;
        }
    }

    qDebug() << "=== Loaded" << successfullyLoaded << "/" << flightsArray.size() << "flights ===";

    if (successfullyLoaded == 0) {
        qDebug() << " No flights loaded successfully, creating test data";
        createTestData();
    }
}

bool FileService::loadFlightFromJson(const QJsonObject &flightObj)
{
    if (auto validationResult = FlightValidator::validateFlightJson(flightObj);!validationResult.isValid) {
        qDebug() << "ValidationException:" << validationResult.errorMessage;
        return false;
    }

    int id = flightObj["id"].toInt();
    QString number = flightObj["flightNumber"].toString();

    QString depTimeStr = flightObj["departureTime"].toString();
    QString arrTimeStr = flightObj["arrivalTime"].toString();
    QDateTime depTime = QDateTime::fromString(depTimeStr, Qt::ISODate);
    QDateTime arrTime = QDateTime::fromString(arrTimeStr, Qt::ISODate);

    if (auto timeValidationResult = FlightValidator::validateFlightTimes(depTime, arrTime);!timeValidationResult.isValid) {
        qDebug() << " Invalid time for flight" << number << ":" << timeValidationResult.errorMessage;
        return false;
    }

    auto airplane = createAirplaneFromFlightJson(flightObj);
    City departureCity = createCityFromJson(flightObj, true);
    City arrivalCity = createCityFromJson(flightObj, false);

    try {
        double priceEcon = flightObj.contains("priceEconomy") ? flightObj["priceEconomy"].toDouble() : 5000.0;
        double priceBus = flightObj.contains("priceBusiness") ? flightObj["priceBusiness"].toDouble() : 15000.0;

        FlightData flightData{id, number, departureCity, arrivalCity, depTime, arrTime, priceEcon, priceBus, airplane};
        Flight flight(flightData);
        flightService->addFlight(flight);

        qDebug() << " SUCCESS: Loaded flight" << number << "ID:" << id;
        return true;

    } catch (const std::invalid_argument &e) {
        qDebug() << " Invalid argument creating flight" << number << ":" << e.what();
        return false;
    } catch (const std::out_of_range &e) {
        qDebug() << " Out of range creating flight" << number << ":" << e.what();
        return false;
    } catch (const std::length_error &e) {
        qDebug() << " Length error creating flight" << number << ":" << e.what();
        return false;
    } catch (const std::bad_alloc &e) {
        qDebug() << " Memory allocation error creating flight" << number << ":" << e.what();
        return false;
    }
}


std::shared_ptr<Airplane> FileService::createAirplaneFromFlightJson(const QJsonObject &flightObj)
{
    if (flightObj.contains("airplane") && flightObj["airplane"].isObject()) {
        QJsonObject planeObj = flightObj["airplane"].toObject();
        return createAirplaneFromJson(planeObj);
    } else {
        auto airplane = std::make_shared<Airplane>("RA-00000", "Boeing 737-800");
        airplane->initializeSeats(3, 5, 22, 6);
        return airplane;
    }
}

City FileService::createCityFromJson(const QJsonObject &flightObj, bool isDeparture)const
{
    QString prefix = isDeparture ? "departure" : "arrival";

    QString cityName = flightObj[prefix + "City"].toString();
    QString country = flightObj.contains(prefix + "Country") ? flightObj[prefix + "Country"].toString() : "";
    bool isOurAirport = flightObj.contains(prefix + "IsOurAirport") ? flightObj[prefix + "IsOurAirport"].toBool() : false;

    return City(cityName, country, isOurAirport);
}

std::shared_ptr<Airplane> FileService::createAirplaneFromJson(const QJsonObject &planeObj)
{
    QString model = planeObj.contains("model") ? planeObj["model"].toString() : "Boeing 737-800";

    auto airplane = AirplaneFactory::createAirplane(model);

    if (planeObj.contains("seats") && planeObj["seats"].isArray()) {
        QJsonArray seatsArray = planeObj["seats"].toArray();
        loadSeatBookings(airplane, seatsArray);
    }

    return airplane;
}

void FileService::loadSeatBookings(std::shared_ptr<Airplane> airplane, const QJsonArray &seatsArray)const
{
    int loadedBookings = 0;

    for (const QJsonValue &seatValue : seatsArray) {
        if (seatValue.isObject()) {
            QJsonObject seatObj = seatValue.toObject();
            QString seatNumber = seatObj["number"].toString();
            bool isBooked = seatObj["isBooked"].toBool();
            QString passengerName = seatObj["passengerName"].toString();

            Seat* seat = airplane->findSeat(seatNumber);
            if (seat && isBooked && !passengerName.isEmpty()) {
                seat->book(passengerName);
                loadedBookings++;
            }
        }
    }
    qDebug() << "   Loaded" << loadedBookings << "seat bookings";
}

void FileService::createTestData()
{
    qDebug() << "Creating test flights with CURRENT dates...";

    auto today = QDate::currentDate();

    auto todayTime = QDateTime(today, QTime(14, 30));

    auto tomorrowTime = QDateTime(today.addDays(1), QTime(16, 45));

    auto nextWeekTime = QDateTime(today.addDays(7), QTime(10, 15));

    auto testPlane = std::make_shared<Airplane>("RA-12345", "Boeing 737-800");
    testPlane->initializeSeats(4, 6, 20, 6);

    FlightData testFlightData1{1, "SU-100", City("Шереметьево", "Россия", true),
                                City("Лондон", "Великобритания", false), todayTime,
                                todayTime.addSecs(4 * 3600), 5000.0, 15000.0, testPlane};
    Flight testFlight(testFlightData1);
    flightService->addFlight(testFlight);

    auto testPlane2 = std::make_shared<Airplane>("RA-67890", "Airbus A320");
    testPlane2->initializeSeats(4, 6, 20, 6);

    FlightData testFlightData2{2, "S7-200", City("Париж", "Франция", false),
                                City("Шереметьево", "Россия", true), tomorrowTime,
                                tomorrowTime.addSecs(3 * 3600), 4500.0, 12000.0, testPlane2};
    Flight testFlight2(testFlightData2);
    flightService->addFlight(testFlight2);

    auto testPlane3 = std::make_shared<Airplane>("RA-54321", "Boeing 777");
    testPlane3->initializeSeats(6, 8, 31, 8);

    FlightData testFlightData3{3, "FV-300", City("Шереметьево", "Россия", true),
                                City("Нью-Йорк", "США", false), nextWeekTime,
                                nextWeekTime.addSecs(8 * 3600), 15000.0, 35000.0, testPlane3};
    Flight testFlight3(testFlightData3);

    flightService->addFlight(testFlight3);

    saveToFile();
    qDebug() << " Test data created with current dates";
    qDebug() << "   - Flight SU-100: Today at 14:30";
    qDebug() << "   - Flight S7-200: Tomorrow at 16:45";
    qDebug() << "   - Flight FV-300: Next week at 10:15";
}
