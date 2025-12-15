#include "views/BookingView.h"

BookingView::BookingView(AirportSystem* system, QWidget *parent)
    : QWidget(parent), system(system)
{
    setupUI();
    refresh();
}

void BookingView::setupUI()
{
    auto* layout = new QVBoxLayout(this);

    auto* bookingGroup = new QGroupBox("Бронирование места");
    auto* formLayout = new QFormLayout(bookingGroup);

    flightComboBox = new QComboBox();
    seatNumberEdit = new QLineEdit();
    passengerNameEdit = new QLineEdit();

    formLayout->addRow("Рейс:", flightComboBox);
    formLayout->addRow("Номер места:", seatNumberEdit);
    formLayout->addRow("Имя пассажира:", passengerNameEdit);

    auto* bookingButtons = new QHBoxLayout();
    bookBtn = new QPushButton("Забронировать");
    cancelBtn = new QPushButton("Отменить бронь");

    bookingButtons->addWidget(bookBtn);
    bookingButtons->addWidget(cancelBtn);
    bookingButtons->addStretch();

    formLayout->addRow(bookingButtons);

    bookingTable = new QTableWidget();
    bookingTable->setColumnCount(6);
    bookingTable->setHorizontalHeaderLabels({
        "Рейс", "Место", "Класс", "Пассажир", "Статус", "Действия"
    });
    bookingTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    layout->addWidget(bookingGroup);
    layout->addWidget(new QLabel("Забронированные места:"));
    layout->addWidget(bookingTable);

    auto* hintLabel = new QLabel(
        "Подсказка: Номера мест выглядят как A1, B2, C3 и т.д. "
        "Бизнес-класс: ряды 1-4, Премиум: 5-10, Эконом: 11-30"
        );
    hintLabel->setWordWrap(true);
    hintLabel->setStyleSheet("color: gray; font-size: 10px;");
    layout->addWidget(hintLabel);

    connect(bookBtn, &QPushButton::clicked, this, &BookingView::onBookSeat);
    connect(cancelBtn, &QPushButton::clicked, this, &BookingView::onCancelBooking);
}

void BookingView::refresh()
{
    updateFlightComboBox();
    updateBookingTable();
}

void BookingView::updateFlightComboBox()
{
    flightComboBox->clear();
    auto allFlights = system->getAllFlights();

    for (const Flight& flight : allFlights) {
        if (flight.getFlightNumber().isEmpty() || !flight.getAirplane()) {
            continue;
        }

        QString displayText = QString("%1: %2 → %3")
                                  .arg(flight.getFlightNumber())
                                  .arg(flight.getDepartureCity().getName())
                                  .arg(flight.getArrivalCity().getName());

        flightComboBox->addItem(displayText, flight.getId());
    }
}

void BookingView::updateBookingTable()
{
    bookingTable->setRowCount(0);

    auto allBookings = system->getAllBookings();

    int row = 0;
    for (const auto& [flight, seat] : allBookings) {

        bookingTable->insertRow(row);
        bookingTable->setItem(row, 0, new QTableWidgetItem(flight.getFlightNumber()));
        bookingTable->setItem(row, 1, new QTableWidgetItem(seat.getNumber()));
        bookingTable->setItem(row, 2, new QTableWidgetItem(seat.getSeatClass()));
        bookingTable->setItem(row, 3, new QTableWidgetItem(seat.getPassengerName()));

        QString status = system->getBookingStatus(flight.getId());
        bookingTable->setItem(row, 4, new QTableWidgetItem(status));

        if (!flight.hasDeparted()) {
            auto* cancelButton = new QPushButton("Отменить");
            cancelButton->setProperty("flightId", flight.getId());
            cancelButton->setProperty("seatNumber", seat.getNumber());
            connect(cancelButton, &QPushButton::clicked, this, &BookingView::onCancelBookingFromTable);
            bookingTable->setCellWidget(row, 5, cancelButton);
        } else {
            auto* statusLabel = new QLabel("Недоступно");
            statusLabel->setStyleSheet("color: gray;");
            bookingTable->setCellWidget(row, 5, statusLabel);
        }

        row++;
    }
}

void BookingView::onBookSeat()
{
    if (flightComboBox->currentIndex() == -1) {
        QMessageBox::warning(this, "Ошибка", "Выберите рейс");
        return;
    }

    int flightId = flightComboBox->currentData().toInt();
    QString seatNumber = seatNumberEdit->text().toUpper();
    QString passengerName = passengerNameEdit->text();

    if (!system->validateBooking(flightId, seatNumber, passengerName)) {
        QMessageBox::warning(this, "Ошибка", "Некорректные данные для бронирования");
        return;
    }

    if (system->bookSeat(flightId, seatNumber, passengerName)) {
        QMessageBox::information(this, "Успех",
                                 QString("Место %1 успешно забронировано для %2").arg(seatNumber).arg(passengerName));
        refresh();
        emit bookingChanged();
    } else {
        QMessageBox::warning(this, "Ошибка", "Не удалось забронировать место");
    }
}

void BookingView::onCancelBooking()
{
    if (flightComboBox->currentIndex() == -1) {
        QMessageBox::warning(this, "Ошибка", "Выберите рейс");
        return;
    }

    if (seatNumberEdit->text().isEmpty()) {
        QMessageBox::warning(this, "Ошибка", "Введите номер места");
        return;
    }

    int flightId = flightComboBox->currentData().toInt();
    QString seatNumber = seatNumberEdit->text().toUpper();

    if (system->cancelBooking(flightId, seatNumber)) {
        QMessageBox::information(this, "Успех", QString("Бронь места %1 отменена").arg(seatNumber));
        seatNumberEdit->clear();
        refresh();
        emit bookingChanged();
    } else {
        QMessageBox::warning(this, "Ошибка", "Не удалось отменить бронь. Возможно, место не было забронировано.");
    }
}

void BookingView::onCancelBookingFromTable()
{
    const QPushButton* button = qobject_cast<QPushButton*>(sender());
    if (!button) return;

    int flightId = button->property("flightId").toInt();
    QString seatNumber = button->property("seatNumber").toString();

    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Подтверждение отмены",
        QString("Вы уверены, что хотите отменить бронь места %1?").arg(seatNumber),
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply == QMessageBox::Yes) {
        if (system->cancelBooking(flightId, seatNumber)) {
            QMessageBox::information(this, "Успех", "Бронь отменена");
            refresh();
            emit bookingChanged();
        } else {
            QMessageBox::warning(this, "Ошибка", "Не удалось отменить бронь");
        }
    }
}
