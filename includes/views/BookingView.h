#ifndef BOOKINGVIEW_H
#define BOOKINGVIEW_H

#include <QWidget>
#include <QTableWidget>
#include <QComboBox>
#include <QLineEdit>
#include <QPushButton>
#include <QFormLayout>
#include <QGroupBox>
#include <QLabel>
#include <QMessageBox>
#include <QHeaderView>
#include "models/AirportSystem.h"

class BookingView : public QWidget
{
    Q_OBJECT

public:
    explicit BookingView(AirportSystem* system, QWidget *parent = nullptr);
    void refresh();

signals:
    void bookingChanged();

private slots:
    void onBookSeat();
    void onCancelBooking();
    void onCancelBookingFromTable();

private:
    void setupUI();
    void updateFlightComboBox();
    void updateBookingTable();

    AirportSystem* system;

    QComboBox* flightComboBox;
    QLineEdit* seatNumberEdit;
    QLineEdit* passengerNameEdit;
    QTableWidget* bookingTable;
    QPushButton* bookBtn;
    QPushButton* cancelBtn;
};

#endif
