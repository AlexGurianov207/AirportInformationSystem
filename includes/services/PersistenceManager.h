#ifndef PERSISTENCEMANAGER_H
#define PERSISTENCEMANAGER_H

#include "services/FileService.h"
#include "services/FlightService.h"

class PersistenceManager
{
public:
    PersistenceManager(FlightService* flightService, FileService* fileService);
    
    void save() const;
    void load();
    
    void enableAutoSave(bool enable) { autoSave = enable; }
    bool isAutoSaveEnabled() const { return autoSave; }

private:
    FlightService* flightService;
    FileService* fileService;
    bool autoSave = false;
};

#endif


