#ifndef FLIGHTMANAGEMENTVIEW_H
#define FLIGHTMANAGEMENTVIEW_H

#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QMessageBox>
#include "models/AirportSystem.h"
#include "dialogs/AddFlightDialog.h"
#include "dialogs/FlightDetailsDialog.h"
#include "dialogs/EditFlightDialog.h"

class FlightManagementView : public QWidget
{
    Q_OBJECT

public:
    explicit FlightManagementView(AirportSystem* system, QWidget *parent = nullptr);
    void refreshTable();

signals:
    void needsRefresh();

private slots:
    void onAddFlight();
    void onDeleteFlight();
    void onViewFlight();
    void onEditFlight(int flightId);

private:
    void setupUI();
    void setupTable();

    AirportSystem* system;
    QTableWidget* flightsTable;
    QPushButton* addButton;
};

#endif
