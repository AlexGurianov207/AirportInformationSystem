#ifndef ADDFLIGHTDIALOG_H
#define ADDFLIGHTDIALOG_H

#include "dialogs/BaseFlightDialog.h"
#include "utils/FlightValidator.h"

class AddFlightDialog : public BaseFlightDialog
{
    Q_OBJECT

public:
    explicit AddFlightDialog(CityManager& cityManager, QWidget *parent);

private slots:
    void validateAndAccept();
};

#endif
