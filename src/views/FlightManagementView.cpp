#include "views/FlightManagementView.h"

FlightManagementView::FlightManagementView(AirportSystem* system, QWidget *parent)
    : QWidget(parent), system(system)
{
    setupUI();
    refreshTable();
}

void FlightManagementView::setupUI()
{
    auto* layout = new QVBoxLayout(this);

    auto* buttonLayout = new QHBoxLayout();
    addButton = new QPushButton("+");
    addButton->setFixedSize(40, 40);
    addButton->setStyleSheet("QPushButton { font-size: 18px; font-weight: bold; border: 2px solid #0078D7; border-radius: 5px; background-color: #0078D7; color: white; } QPushButton:hover { background-color: #106EBE; }");

    buttonLayout->addStretch();
    buttonLayout->addWidget(addButton);

    flightsTable = new QTableWidget();
    setupTable();

    layout->addLayout(buttonLayout);
    layout->addWidget(flightsTable);

    connect(addButton, &QPushButton::clicked, this, &FlightManagementView::onAddFlight);
}

void FlightManagementView::setupTable()
{
    flightsTable->setColumnCount(10);
    flightsTable->setHorizontalHeaderLabels({
        "ID", "Рейс", "Откуда", "Куда", "Вылет", "Прилет", "Самолет", "Свободно", "Статус", "Действия"
    });
    flightsTable->horizontalHeader()->setStretchLastSection(true);
    flightsTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    flightsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    flightsTable->setSortingEnabled(true);
    flightsTable->sortByColumn(4, Qt::AscendingOrder);
}

void FlightManagementView::refreshTable()
{
    flightsTable->setSortingEnabled(false);
    flightsTable->setRowCount(0);

    auto allFlights = system->getSortedFlightsForBoard();

    int row = 0;
    for (const Flight &flight : allFlights) {

        flightsTable->insertRow(row);
        flightsTable->setItem(row, 0, new QTableWidgetItem(QString::number(flight.getId())));
        flightsTable->setItem(row, 1, new QTableWidgetItem(flight.getFlightNumber()));
        flightsTable->setItem(row, 2, new QTableWidgetItem(flight.getDepartureCity().getName()));
        flightsTable->setItem(row, 3, new QTableWidgetItem(flight.getArrivalCity().getName()));
        flightsTable->setItem(row, 4, new QTableWidgetItem(flight.getDepartureTime().toString("dd.MM.yyyy HH:mm")));
        flightsTable->setItem(row, 5, new QTableWidgetItem(flight.getArrivalTime().toString("dd.MM.yyyy HH:mm")));

        if (flight.getAirplane()) {
            flightsTable->setItem(row, 6, new QTableWidgetItem(flight.getAirplane()->getModel()));

            int availableSeats = flight.getAvailableSeatsCount();
            int totalSeats = flight.getAirplane()->getTotalSeats();
            flightsTable->setItem(row, 7, new QTableWidgetItem(QString("%1/%2").arg(availableSeats).arg(totalSeats)));
        } else {
            flightsTable->setItem(row, 6, new QTableWidgetItem("Нет данных"));
            flightsTable->setItem(row, 7, new QTableWidgetItem("0/0"));
        }

        QString status = system->getFlightStatus(flight.getId());
        flightsTable->setItem(row, 8, new QTableWidgetItem(status));

        auto *actionsWidget = new QWidget();
        auto *actionsLayout = new QHBoxLayout(actionsWidget);
        actionsLayout->setContentsMargins(4, 2, 4, 2);
        actionsLayout->setSpacing(4);

        auto *viewBtn = new QPushButton("👁");
        viewBtn->setFixedSize(30, 25);
        viewBtn->setProperty("flightId", flight.getId());
        viewBtn->setToolTip("Просмотр деталей рейса");

        auto *deleteBtn = new QPushButton("🗑");
        deleteBtn->setFixedSize(30, 25);
        deleteBtn->setProperty("flightId", flight.getId());
        deleteBtn->setToolTip("Удалить рейс");

        actionsLayout->addWidget(viewBtn);
        actionsLayout->addWidget(deleteBtn);
        actionsLayout->addStretch();

        actionsWidget->setLayout(actionsLayout);
        flightsTable->setCellWidget(row, 9, actionsWidget);

        connect(viewBtn, &QPushButton::clicked, this, &FlightManagementView::onViewFlight);
        connect(deleteBtn, &QPushButton::clicked, this, &FlightManagementView::onDeleteFlight);

        row++;
    }
}

void FlightManagementView::onAddFlight()
{
    AddFlightDialog dialog(system->getCityManager(), this);
    if (dialog.exec() == QDialog::Accepted) {
        QString newFlightNumber = dialog.getFlightNumber();

        if (!system->isFlightNumberUnique(newFlightNumber)) {
            QMessageBox::warning(this, "Ошибка",
                                 QString("Рейс с номером %1 уже существует!").arg(newFlightNumber));
            return;
        }

        int newId = system->getNextFlightId();

        FlightData newFlightData{newId, newFlightNumber, dialog.getDepartureCity(),
                                 dialog.getArrivalCity(), dialog.getDepartureTime(),
                                 dialog.getArrivalTime(), dialog.getPriceEconomy(),
                                 dialog.getPriceBusiness(), dialog.getAirplane()};
        Flight newFlight(newFlightData);

        system->addFlight(newFlight);
        refreshTable();
        emit needsRefresh();
    }
}
void FlightManagementView::onDeleteFlight()
{
    const QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    int flightId = button->property("flightId").toInt();

    const Flight* flight = system->findFlightById(flightId);
    if (!flight) {
        QMessageBox::warning(this, "Ошибка", "Рейс не найден");
        return;
    }

    QString flightNumber = flight->getFlightNumber();

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Подтверждение удаления",
        QString("Вы уверены, что хотите удалить рейс %1?").arg(flightNumber),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        system->removeFlight(flightId);
        refreshTable();
        emit needsRefresh();
        QMessageBox::information(this, "Успех", "Рейс успешно удален");
    }
}

void FlightManagementView::onViewFlight()
{
    const QPushButton *button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    int flightId = button->property("flightId").toInt();
    
    const Flight* flight = system->findFlightById(flightId);
    if (!flight) {
        QMessageBox::warning(this, "Ошибка", "Рейс не найден");
        return;
    }

    auto *dialog = new FlightDetailsDialog(*flight, this, true);
    connect(dialog, &FlightDetailsDialog::editRequested, this, &FlightManagementView::onEditFlight);
    dialog->exec();
    delete dialog;
}

void FlightManagementView::onEditFlight(int flightId)
{
    const Flight* flightToEdit = system->findFlightById(flightId);

    if (!flightToEdit) {
        QMessageBox::warning(this, "Ошибка", "Рейс не найден!");
        return;
    }

    EditFlightDialog dialog(*flightToEdit, system->getCityManager(), this);
    if (dialog.exec() == QDialog::Accepted) {

        if (QString newFlightNumber = dialog.getFlightNumber();!system->isFlightNumberUnique(newFlightNumber, flightId)) {
            QMessageBox::warning(this, "Ошибка",
                                 QString("Рейс с номером %1 уже существует!").arg(newFlightNumber));
            return;
        }

        FlightData updatedFlightData{flightId, dialog.getFlightNumber(),
                                     dialog.getDepartureCity(), dialog.getArrivalCity(),
                                     dialog.getDepartureTime(), dialog.getArrivalTime(),
                                     dialog.getPriceEconomy(), dialog.getPriceBusiness(),
                                     flightToEdit->getAirplane()};
        Flight updatedFlight(updatedFlightData);

        system->removeFlight(flightId);
        system->addFlight(updatedFlight);
        refreshTable();
        emit needsRefresh();
        QMessageBox::information(this, "Успех", "Рейс успешно обновлен!");
    }
}
