#ifndef FLIGHTDETAILSDIALOG_H
#define FLIGHTDETAILSDIALOG_H

#include <QDialog>
#include "models/Flight.h"

class FlightDetailsDialog : public QDialog
{
    Q_OBJECT

public:
    explicit FlightDetailsDialog(const Flight &flight, QWidget *parent = nullptr, bool showEditButton = false);
    ~FlightDetailsDialog() override = default;

signals:
    void editRequested(int flightId);

private slots:
    void onEditClicked();

private:
    void setupUI(const Flight &flight, bool showEditButton);

    Flight currentFlight;
    bool canEdit;
};

#endif
