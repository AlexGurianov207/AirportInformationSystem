#ifndef AIRPLANEFACTORY_H
#define AIRPLANEFACTORY_H

#include <QSharedPointer>
#include <QRandomGenerator>
#include "models/Airplane.h"
#include <memory>

class AirplaneFactory
{
public:
    static std::shared_ptr<Airplane> createAirplane(const QString& model);
};

#endif
