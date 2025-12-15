#ifndef EDITFLIGHTDIALOG_H
#define EDITFLIGHTDIALOG_H

#include "dialogs/BaseFlightDialog.h"
#include "models/Flight.h"
#include "utils/FlightValidator.h"

class EditFlightDialog : public BaseFlightDialog
{
    Q_OBJECT

public:
    explicit EditFlightDialog(const Flight &flight, CityManager& cityManager, QWidget *parent = nullptr);
    ~EditFlightDialog() override = default;

    int getFlightId() const { return flightId; }

private slots:
    void validateAndAccept();

private:
    void loadFlightData(const Flight &flight);

    int flightId;
};

#endif
