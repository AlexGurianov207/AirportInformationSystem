#include "dialogs/AddFlightDialog.h"
#include <QMessageBox>
#include <QPushButton>

AddFlightDialog::AddFlightDialog(CityManager& cityManager, QWidget *parent)
    : BaseFlightDialog(cityManager, parent)
{
    setWindowTitle("Добавление рейса");
    setupCommonUI();
    const auto *acceptButton = setupButtons("Добавить");
    if (acceptButton) {
        connect(acceptButton, &QPushButton::clicked, this, &AddFlightDialog::validateAndAccept);
    }
}

void AddFlightDialog::validateAndAccept()
{
    if (auto validationResult = FlightValidator::validateFlight(
            getFlightNumber(),
            getDepartureCity(),
            getArrivalCity(),
            getDepartureTime(),
            getArrivalTime(),
            getPriceEconomy(),
            getPriceBusiness()
            );
        !validationResult.isValid) {
        QMessageBox::warning(this, "Ошибка", validationResult.errorMessage);
        return;
    }

    accept();
}
