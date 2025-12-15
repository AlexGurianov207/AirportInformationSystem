#include "dialogs/EditFlightDialog.h"
#include <QMessageBox>
#include <QPushButton>

EditFlightDialog::EditFlightDialog(const Flight &flight, CityManager& cityManager, QWidget *parent)
    : BaseFlightDialog(cityManager, parent), flightId(flight.getId())
{
    setWindowTitle("Редактирование рейса " + flight.getFlightNumber());
    setMinimumSize(500, 600);
    setupCommonUI();
    if (const auto *acceptButton = setupButtons("Сохранить")) {
        connect(acceptButton, &QPushButton::clicked, this, &EditFlightDialog::validateAndAccept);
    }
    loadFlightData(flight);
}

void EditFlightDialog::loadFlightData(const Flight &flight)
{
    getFlightNumberCombo()->setCurrentText(flight.getFlightNumber());

    bool isFromOurAirport = flight.getDepartureCity().isOurAirport();
    bool isToOurAirport = flight.getArrivalCity().isOurAirport();

    if (isFromOurAirport) {
        getFromOurAirportRadio()->setChecked(true);
    } else if (isToOurAirport) {
        getToOurAirportRadio()->setChecked(true);
    } else {
        getFromOurAirportRadio()->setChecked(true);
    }

    onFlightTypeChanged();

    QString departureFullName = flight.getDepartureCity().getFullName();
    QString arrivalFullName = flight.getArrivalCity().getFullName();

    getDepartureCityCombo()->setCurrentText(departureFullName);
    getArrivalCityCombo()->setCurrentText(arrivalFullName);

    getDepartureTimeEdit()->setDateTime(flight.getDepartureTime());
    getDepartureTimeEdit()->setEnabled(true);
    getArrivalTimeEdit()->setDateTime(flight.getArrivalTime());
    getArrivalTimeEdit()->setEnabled(true);
    getPriceEconomySpin()->setValue(flight.getPriceEconomy());
    getPriceBusinessSpin()->setValue(flight.getPriceBusiness());

    if (flight.getAirplane()) {
        getAirplaneCombo()->setCurrentText(flight.getAirplane()->getModel());
    }
}

void EditFlightDialog::validateAndAccept()
{
    if (auto validationResult = FlightValidator::validateFlightForEdit(
            getFlightNumber(),
            getDepartureCity(),
            getArrivalCity(),
            getDepartureTime(),
            getArrivalTime(),
            getPriceEconomy(),
            getPriceBusiness()
            ); !validationResult.isValid) {
        QMessageBox::warning(this, "Ошибка", validationResult.errorMessage);
        return;
    }

    accept();
}
