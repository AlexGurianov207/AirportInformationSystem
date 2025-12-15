#include "views/BoardView.h"
#include "utils/ContainerUtils.h"
#include "utils/IteratorRangeUtils.h"

BoardView::BoardView(AirportSystem* system, QWidget *parent)
    : QWidget(parent), system(system)
{
    setupUI();
    refresh();
}

void BoardView::setupUI()
{
    auto* layout = new QVBoxLayout(this);

    auto* filterGroup = new QGroupBox("Фильтры табло");
    auto* filterLayout = new QHBoxLayout(filterGroup);

    boardTypeCombo = new QComboBox();
    boardTypeCombo->addItems({
        "Все рейсы",
        "На сегодня",
        "По диапазону дат"
    });

    startDateEdit = new QDateEdit(QDate::currentDate());
    endDateEdit = new QDateEdit(QDate::currentDate().addDays(7));

    filterLayout->addWidget(new QLabel("Тип:"));
    filterLayout->addWidget(boardTypeCombo);
    filterLayout->addWidget(new QLabel("С:"));
    filterLayout->addWidget(startDateEdit);
    filterLayout->addWidget(new QLabel("По:"));
    filterLayout->addWidget(endDateEdit);
    filterLayout->addStretch();

    boardTable = new QTableWidget();
    boardTable->setColumnCount(9);
    boardTable->setHorizontalHeaderLabels({
        "ID", "Рейс", "Откуда", "Куда", "Вылет", "Прилет", "Самолет", "Свободно", "Статус"
    });
    boardTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    layout->addWidget(filterGroup);
    layout->addWidget(boardTable);

    connect(boardTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &BoardView::onFiltersChanged);
    connect(startDateEdit, &QDateEdit::dateChanged,
            this, &BoardView::onFiltersChanged);
    connect(endDateEdit, &QDateEdit::dateChanged,
            this, &BoardView::onFiltersChanged);
}

void BoardView::refresh()
{
    refreshBoard();
}

void BoardView::onFiltersChanged()
{
    refreshBoard();
}

void BoardView::refreshBoard()
{
    boardTable->setRowCount(0);

    std::vector<Flight> boardFlights;

    switch (int boardType = boardTypeCombo->currentIndex()) {
    case 0:
        boardFlights = system->getAllFlights();
        break;
    case 1:
        boardFlights = system->getTodayFlights();
        break;
    case 2:
        boardFlights = system->getFlightsByDateRange(
            startDateEdit->date(),
            endDateEdit->date()
            );
        break;
    default:
        boardFlights = system->getAllFlights();
        break;
    }

    sortContainer(boardFlights,
                  [](const Flight &a, const Flight &b) {
                      return a.getDepartureTime() < b.getDepartureTime();
                  });

    int row = 0;
    for (const Flight &flight : boardFlights) {
        boardTable->insertRow(row);
        boardTable->setItem(row, 0, new QTableWidgetItem(QString::number(flight.getId())));
        boardTable->setItem(row, 1, new QTableWidgetItem(flight.getFlightNumber()));
        boardTable->setItem(row, 2, new QTableWidgetItem(flight.getDepartureCity().getName()));
        boardTable->setItem(row, 3, new QTableWidgetItem(flight.getArrivalCity().getName()));
        boardTable->setItem(row, 4, new QTableWidgetItem(flight.getDepartureTime().toString("dd.MM.yyyy HH:mm")));
        boardTable->setItem(row, 5, new QTableWidgetItem(flight.getArrivalTime().toString("dd.MM.yyyy HH:mm")));
        boardTable->setItem(row, 6, new QTableWidgetItem(flight.getAirplane()->getModel()));

        int availableSeats = flight.getAvailableSeatsCount();
        int totalSeats = flight.getAirplane()->getTotalSeats();
        boardTable->setItem(row, 7, new QTableWidgetItem(QString("%1/%2").arg(availableSeats).arg(totalSeats)));

        QString status = system->getFlightStatus(flight.getId());
        boardTable->setItem(row, 8, new QTableWidgetItem(status));

        row++;
    }
}
