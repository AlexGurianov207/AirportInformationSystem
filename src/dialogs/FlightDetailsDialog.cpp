#include "dialogs/FlightDetailsDialog.h"
#include <QVBoxLayout>
#include <QFormLayout>
#include <QLabel>
#include <QTableWidget>
#include <QHeaderView>
#include <QPushButton>
#include <QHBoxLayout>

FlightDetailsDialog::FlightDetailsDialog(const Flight &flight, QWidget *parent, bool showEditButton)
    : QDialog(parent), currentFlight(flight), canEdit(showEditButton)
{
    setupUI(flight, showEditButton);
}

void FlightDetailsDialog::setupUI(const Flight &flight, bool showEditButton)
{
    setWindowTitle("Детали рейса " + flight.getFlightNumber());
    setMinimumSize(600, 500);

    auto *mainLayout = new QVBoxLayout(this);

    auto *infoLayout = new QFormLayout();
    infoLayout->addRow("Номер рейса:", new QLabel(flight.getFlightNumber()));
    infoLayout->addRow("Откуда:", new QLabel(flight.getDepartureCity().getFullName()));
    infoLayout->addRow("Куда:", new QLabel(flight.getArrivalCity().getFullName()));
    infoLayout->addRow("Вылет:", new QLabel(flight.getDepartureTime().toString("dd.MM.yyyy HH:mm")));
    infoLayout->addRow("Прилет:", new QLabel(flight.getArrivalTime().toString("dd.MM.yyyy HH:mm")));
    infoLayout->addRow("Самолет:", new QLabel(flight.getAirplane()->getModel()));
    infoLayout->addRow("Свободных мест:", new QLabel(QString::number(flight.getAvailableSeatsCount())));

    mainLayout->addLayout(infoLayout);

    auto *seatsLabel = new QLabel("Доступные места по классам:");
    mainLayout->addWidget(seatsLabel);

    auto *seatsTable = new QTableWidget();
    seatsTable->setColumnCount(3);
    seatsTable->setHorizontalHeaderLabels({"Номер", "Класс", "Статус"});

    auto groupedSeats = flight.getAvailableSeatsGroupedByClass();

    int row = 0;

    int totalSeats = 0;
    for (const auto& [seatClass, seats] : groupedSeats) {
        totalSeats += seats.size();
    }
    seatsTable->setRowCount(totalSeats);

    for (const auto& [seatClass, seats] : groupedSeats) {
        for (const auto &seat : seats) {
            seatsTable->setItem(row, 0, new QTableWidgetItem(seat.getNumber()));
            seatsTable->setItem(row, 1, new QTableWidgetItem(seat.getSeatClass()));
            seatsTable->setItem(row, 2, new QTableWidgetItem("Свободно"));
            row++;
        }
    }

    seatsTable->horizontalHeader()->setStretchLastSection(true);
    mainLayout->addWidget(seatsTable);

    if (showEditButton) {
        auto *buttonLayout = new QHBoxLayout();
        auto *editButton = new QPushButton("Редактировать рейс");
        auto *closeButton = new QPushButton("Закрыть");

        buttonLayout->addStretch();
        buttonLayout->addWidget(editButton);
        buttonLayout->addWidget(closeButton);

        mainLayout->addLayout(buttonLayout);

        connect(editButton, &QPushButton::clicked, this, &FlightDetailsDialog::onEditClicked);
        connect(closeButton, &QPushButton::clicked, this, &FlightDetailsDialog::accept);
    } else {
        auto *closeButton = new QPushButton("Закрыть");
        mainLayout->addWidget(closeButton);
        connect(closeButton, &QPushButton::clicked, this, &FlightDetailsDialog::accept);
    }
}

void FlightDetailsDialog::onEditClicked()
{
    emit editRequested(currentFlight.getId());
    accept();
}
