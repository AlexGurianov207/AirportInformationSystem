#ifndef CITY_H
#define CITY_H

#include <QString>

class City
{
public:
    explicit City(const QString &name = "", const QString &country = "", bool isOurAirport = false);

    QString getName() const { return name; }
    QString getCountry() const { return country; }
    QString getFullName() const;

    bool isOurAirport() const { return isOAirport; }
private:
    QString name;
    QString country;
    bool isOAirport = false;
};

#endif
