#include "views/SearchView.h"

SearchView::SearchView(AirportSystem* system, QWidget *parent)
    : QWidget(parent), system(system)
{
    setupUI();
}

void SearchView::setupUI()
{
    auto* layout = new QVBoxLayout(this);

    auto* searchGroup = new QGroupBox("Поиск рейсов");
    auto* searchLayout = new QVBoxLayout(searchGroup);

    auto* typeLayout = new QHBoxLayout();
    typeLayout->addWidget(new QLabel("Тип поиска:"));
    searchTypeCombo = new QComboBox();
    searchTypeCombo->addItems({
        "По номеру рейса",
        "По городу вылета",
        "По городу назначения",
        "По маршруту"
    });
    typeLayout->addWidget(searchTypeCombo);
    typeLayout->addStretch();
    searchLayout->addLayout(typeLayout);

    auto* searchEditLayout = new QHBoxLayout();
    searchEditLayout->addWidget(new QLabel("Номер рейса:"));
    searchEdit = new QLineEdit();
    searchEdit->setPlaceholderText("SU-100, S7-200 и т.д.");
    searchEditLayout->addWidget(searchEdit);
    searchLayout->addLayout(searchEditLayout);

    auto* departureLayout = new QHBoxLayout();
    departureLayout->addWidget(new QLabel("Город вылета:"));
    departureCityCombo = new QComboBox();

    auto* arrivalLayout = new QHBoxLayout();
    arrivalLayout->addWidget(new QLabel("Город назначения:"));
    arrivalCityCombo = new QComboBox();

    QStringList cities;
    auto allCities = system->getCityManager().getAllCities();
    for (const auto& city : allCities) {
        cities.append(city.getName());
    }

    departureCityCombo->addItems(cities);
    arrivalCityCombo->addItems(cities);

    departureLayout->addWidget(departureCityCombo);
    departureLayout->addStretch();
    searchLayout->addLayout(departureLayout);

    arrivalLayout->addWidget(arrivalCityCombo);
    arrivalLayout->addStretch();
    searchLayout->addLayout(arrivalLayout);

    searchBtn = new QPushButton("Найти");
    searchLayout->addWidget(searchBtn);

    searchResultsTable = new QTableWidget();
    searchResultsTable->setColumnCount(8);
    searchResultsTable->setHorizontalHeaderLabels({
        "ID", "Рейс", "Откуда", "Куда", "Вылет", "Прилет", "Самолет", "Свободно"
    });
    searchResultsTable->setEditTriggers(QAbstractItemView::NoEditTriggers);

    layout->addWidget(searchGroup);
    layout->addWidget(new QLabel("Результаты поиска:"));
    layout->addWidget(searchResultsTable);

    connect(searchBtn, &QPushButton::clicked, this, &SearchView::onSearch);
    connect(searchTypeCombo, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &SearchView::onSearchTypeChanged);

    onSearchTypeChanged(0);
}

void SearchView::onSearchTypeChanged(int index)
{
    searchEdit->setVisible(false);
    departureCityCombo->setVisible(false);
    arrivalCityCombo->setVisible(false);

    searchEdit->clear();
    departureCityCombo->setCurrentIndex(-1);
    arrivalCityCombo->setCurrentIndex(-1);

    switch (index) {
    case 0:
        searchEdit->setVisible(true);
        searchEdit->setPlaceholderText("Введите номер рейса");
        break;
    case 1:
        departureCityCombo->setVisible(true);
        break;
    case 2:
        arrivalCityCombo->setVisible(true);
        break;
    case 3:
        departureCityCombo->setVisible(true);
        arrivalCityCombo->setVisible(true);
        break;
    default:
        qDebug() << "Unknown search type:" << index;
        searchEdit->setVisible(true);
        searchEdit->setPlaceholderText("Введите номер рейса");
        break;
    }
}

void SearchView::onSearch()
{
    performSearch();
}

void SearchView::performSearch()
{
    int searchType = searchTypeCombo->currentIndex();
    QString searchText = searchEdit->text().trimmed();
    QString departureCity = departureCityCombo->currentText();
    QString arrivalCity = arrivalCityCombo->currentText();

    std::vector<Flight> results = system->performSearch(searchType, searchText, departureCity, arrivalCity);

    searchResultsTable->setRowCount(0);

    if (results.empty()) {
        QMessageBox::information(this, "Результаты поиска", "Рейсы не найдены");
        return;
    }

    int row = 0;
    for (const Flight& flight : results) {

        searchResultsTable->insertRow(row);
        searchResultsTable->setItem(row, 0, new QTableWidgetItem(QString::number(flight.getId())));
        searchResultsTable->setItem(row, 1, new QTableWidgetItem(flight.getFlightNumber()));
        searchResultsTable->setItem(row, 2, new QTableWidgetItem(flight.getDepartureCity().getName()));
        searchResultsTable->setItem(row, 3, new QTableWidgetItem(flight.getArrivalCity().getName()));
        searchResultsTable->setItem(row, 4, new QTableWidgetItem(flight.getDepartureTime().toString("dd.MM.yyyy HH:mm")));
        searchResultsTable->setItem(row, 5, new QTableWidgetItem(flight.getArrivalTime().toString("dd.MM.yyyy HH:mm")));
        searchResultsTable->setItem(row, 6, new QTableWidgetItem(flight.getAirplane()->getModel()));

        int availableSeats = flight.getAvailableSeatsCount();
        int totalSeats = flight.getAirplane()->getTotalSeats();
        searchResultsTable->setItem(row, 7, new QTableWidgetItem(QString("%1/%2").arg(availableSeats).arg(totalSeats)));
        row++;
    }

    QMessageBox::information(this, "Результаты поиска",
                             QString("Найдено рейсов: %1").arg(results.size()));
}
