#include "services/PersistenceManager.h"

PersistenceManager::PersistenceManager(FlightService* flightService, FileService* fileService)
    : flightService(flightService), fileService(fileService)
{
}

void PersistenceManager::save() const
{
    if (fileService) {
        fileService->saveToFile();
    }
}

void PersistenceManager::load()
{
    if (fileService) {
        fileService->loadFromFile();
    }
}


