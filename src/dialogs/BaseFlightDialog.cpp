#include "dialogs/BaseFlightDialog.h"
#include "models/AirplaneFactory.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QPushButton>
#include <QLabel>
#include <QGroupBox>
#include <QDateTime>

BaseFlightDialog::BaseFlightDialog(CityManager& cityManager, QWidget *parent)
    : QDialog(parent), cityManager(cityManager)
{
}

void BaseFlightDialog::setupCommonUI()
{
    setMinimumSize(500, 500);
    auto *mainLayout = new QVBoxLayout(this);

    auto *typeGroup = setupFlightTypeGroup();
    mainLayout->addWidget(typeGroup);

    auto *formGroup = setupFormFields();
    mainLayout->addWidget(formGroup);

    connect(flightTypeGroup, QOverload<QAbstractButton *>::of(&QButtonGroup::buttonClicked),
            this, &BaseFlightDialog::onFlightTypeChanged);

    onFlightTypeChanged();
}

QGroupBox* BaseFlightDialog::setupFlightTypeGroup()
{
    auto *typeGroup = new QGroupBox("Тип рейса");
    auto *typeLayout = new QVBoxLayout(typeGroup);

    fromOurAirportRadio = new QRadioButton("Рейс ИЗ нашего аэропорта (Шереметьево)");
    toOurAirportRadio = new QRadioButton("Рейс В наш аэропорт (Шереметьево)");

    fromOurAirportRadio->setChecked(true);

    typeLayout->addWidget(fromOurAirportRadio);
    typeLayout->addWidget(toOurAirportRadio);

    flightTypeGroup = new QButtonGroup(this);
    flightTypeGroup->addButton(fromOurAirportRadio, 1);
    flightTypeGroup->addButton(toOurAirportRadio, 2);
    
    return typeGroup;
}

QGroupBox* BaseFlightDialog::setupFormFields()
{
    auto *formGroup = new QGroupBox("Данные рейса");
    auto *formLayout = new QFormLayout(formGroup);

    flightNumberCombo = new QComboBox();
    flightNumberCombo->setEditable(true);
    flightNumberCombo->addItems({"SU-100", "SU-200", "S7-300", "U6-400", "FV-500"});

    departureCityCombo = new QComboBox();
    arrivalCityCombo = new QComboBox();

    QStringList regularCities;
    auto allCities = cityManager.getAllCities();

    for (const auto &city : allCities) {
        if (!city.isOurAirport()) {
            regularCities.append(city.getFullName());
        }
    }

    departureCityCombo->addItems(regularCities);
    arrivalCityCombo->addItems(regularCities);

    departureTimeEdit = new QDateTimeEdit();
    departureTimeEdit->setDateTime(QDateTime::currentDateTime().addDays(1));
    departureTimeEdit->setDisplayFormat("dd.MM.yyyy HH:mm");
    departureTimeEdit->setCalendarPopup(true);

    arrivalTimeEdit = new QDateTimeEdit();
    arrivalTimeEdit->setDateTime(QDateTime::currentDateTime().addDays(1).addSecs(3 * 3600));
    arrivalTimeEdit->setDisplayFormat("dd.MM.yyyy HH:mm");
    arrivalTimeEdit->setCalendarPopup(true);

    priceEconomySpin = new QDoubleSpinBox();
    priceEconomySpin->setRange(1000, 100000);
    priceEconomySpin->setValue(5000);
    priceEconomySpin->setSuffix(" руб.");

    priceBusinessSpin = new QDoubleSpinBox();
    priceBusinessSpin->setRange(5000, 300000);
    priceBusinessSpin->setValue(15000);
    priceBusinessSpin->setSuffix(" руб.");

    airplaneCombo = new QComboBox();
    airplaneCombo->addItems({"Boeing 737-800", "Airbus A320", "Boeing 777", "Airbus A330"});

    formLayout->addRow("Номер рейса:", flightNumberCombo);
    formLayout->addRow("Откуда:", departureCityCombo);
    formLayout->addRow("Куда:", arrivalCityCombo);
    formLayout->addRow("Время вылета:", departureTimeEdit);
    formLayout->addRow("Время прилета:", arrivalTimeEdit);
    formLayout->addRow("Цена эконом:", priceEconomySpin);
    formLayout->addRow("Цена бизнес:", priceBusinessSpin);
    formLayout->addRow("Самолет:", airplaneCombo);
    
    return formGroup;
}

QPushButton* BaseFlightDialog::setupButtons(const QString& acceptButtonText)
{
    auto *mainLayout = qobject_cast<QVBoxLayout*>(layout());
    if (!mainLayout) return nullptr;

    auto *buttonLayout = new QHBoxLayout();
    auto *acceptButton = new QPushButton(acceptButtonText);
    auto *cancelButton = new QPushButton("Отмена");

    buttonLayout->addWidget(acceptButton);
    buttonLayout->addWidget(cancelButton);

    mainLayout->addLayout(buttonLayout);

    connect(cancelButton, &QPushButton::clicked, this, &QDialog::reject);
    return acceptButton;
}

void BaseFlightDialog::onFlightTypeChanged()
{
    QStringList regularCities;
    auto regularCitiesList = cityManager.getRegularCities();
    for (const auto &city : regularCitiesList) {
        regularCities.append(city.getFullName());
    }

    if (fromOurAirportRadio->isChecked()) {
        departureCityCombo->clear();
        departureCityCombo->addItems({cityManager.getCityFullName("Шереметьево")});
        departureCityCombo->setEnabled(false);
        arrivalCityCombo->clear();
        arrivalCityCombo->addItems(regularCities);
        arrivalCityCombo->setEnabled(true);
    } else if (toOurAirportRadio->isChecked()) {
        arrivalCityCombo->clear();
        arrivalCityCombo->addItems({cityManager.getCityFullName("Шереметьево")});
        arrivalCityCombo->setEnabled(false);
        departureCityCombo->clear();
        departureCityCombo->addItems(regularCities);
        departureCityCombo->setEnabled(true);
    }
}

void BaseFlightDialog::updateCityComboBoxes()
{
    QStringList regularCities;
    auto allCities = cityManager.getAllCities();

    for (const auto &city : allCities) {
        if (!city.isOurAirport()) {
            regularCities.append(city.getFullName());
        }
    }

    departureCityCombo->clear();
    arrivalCityCombo->clear();
    departureCityCombo->addItems(regularCities);
    arrivalCityCombo->addItems(regularCities);
}

QString BaseFlightDialog::getFlightNumber() const
{
    return flightNumberCombo->currentText();
}

QDateTime BaseFlightDialog::getDepartureTime() const
{
    return departureTimeEdit->dateTime();
}

QDateTime BaseFlightDialog::getArrivalTime() const
{
    return arrivalTimeEdit->dateTime();
}

double BaseFlightDialog::getPriceEconomy() const
{
    return priceEconomySpin->value();
}

double BaseFlightDialog::getPriceBusiness() const
{
    return priceBusinessSpin->value();
}

City BaseFlightDialog::getDepartureCity() const
{
    QString cityFullName = departureCityCombo->currentText();
    if (const City* city = cityManager.findCityByFullName(cityFullName)) {
        return *city;
    }
    return City(cityFullName, "");
}

City BaseFlightDialog::getArrivalCity() const
{
    QString cityFullName = arrivalCityCombo->currentText();
    if (const City* city = cityManager.findCityByFullName(cityFullName)) {
        return *city;
    }
    return City(cityFullName, "");
}

std::shared_ptr<Airplane> BaseFlightDialog::getAirplane() const
{
    QString model = airplaneCombo->currentText();
    return AirplaneFactory::createAirplane(model);
}

