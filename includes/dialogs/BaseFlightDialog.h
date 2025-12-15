#ifndef BASEFLIGHTDIALOG_H
#define BASEFLIGHTDIALOG_H

#include <QDialog>
#include <QComboBox>
#include<QGroupBox>
#include <QDateTimeEdit>
#include <QDoubleSpinBox>
#include <QRadioButton>
#include <QButtonGroup>
#include "models/City.h"
#include "models/Airplane.h"
#include "models/CityManager.h"
#include <memory>

class BaseFlightDialog : public QDialog
{
    Q_OBJECT

protected:
    explicit BaseFlightDialog(CityManager& cityManager, QWidget *parent = nullptr);

    void setupCommonUI();
    QGroupBox* setupFlightTypeGroup();
    QGroupBox* setupFormFields();
    QPushButton* setupButtons(const QString& acceptButtonText);
    void updateCityComboBoxes();

    CityManager& getCityManager() { return cityManager; }
    QComboBox* getFlightNumberCombo() { return flightNumberCombo; }
    QComboBox* getDepartureCityCombo() { return departureCityCombo; }
    QComboBox* getArrivalCityCombo() { return arrivalCityCombo; }
    QDateTimeEdit* getDepartureTimeEdit() { return departureTimeEdit; }
    QDateTimeEdit* getArrivalTimeEdit() { return arrivalTimeEdit; }
    QDoubleSpinBox* getPriceEconomySpin() { return priceEconomySpin; }
    QDoubleSpinBox* getPriceBusinessSpin() { return priceBusinessSpin; }
    QComboBox* getAirplaneCombo() { return airplaneCombo; }
    QRadioButton* getFromOurAirportRadio() { return fromOurAirportRadio; }
    QRadioButton* getToOurAirportRadio() { return toOurAirportRadio; }

protected slots:
    void onFlightTypeChanged();

private:
    CityManager& cityManager;

    QRadioButton *fromOurAirportRadio;
    QRadioButton *toOurAirportRadio;
    QButtonGroup *flightTypeGroup;

    QComboBox *flightNumberCombo;
    QComboBox *departureCityCombo;
    QComboBox *arrivalCityCombo;
    QDateTimeEdit *departureTimeEdit;
    QDateTimeEdit *arrivalTimeEdit;
    QDoubleSpinBox *priceEconomySpin;
    QDoubleSpinBox *priceBusinessSpin;
    QComboBox *airplaneCombo;

public:
    QString getFlightNumber() const;
    City getDepartureCity() const;
    City getArrivalCity() const;
    QDateTime getDepartureTime() const;
    QDateTime getArrivalTime() const;
    double getPriceEconomy() const;
    double getPriceBusiness() const;
    std::shared_ptr<Airplane> getAirplane() const;
};

#endif

