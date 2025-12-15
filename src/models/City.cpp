#include "models/City.h"

City::City(const QString &name, const QString &country, bool isOurAirport)
    : name(name), country(country), isOAirport(isOurAirport)
{
}

QString City::getFullName() const
{
    return name + " (" + country + ")";
}
