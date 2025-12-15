#ifndef SEARCHVIEW_H
#define SEARCHVIEW_H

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

class SearchView : public QWidget
{
    Q_OBJECT

public:
    explicit SearchView(AirportSystem* system, QWidget *parent = nullptr);

private slots:
    void onSearch();
    void onSearchTypeChanged(int index);

private:
    void setupUI();
    void performSearch();

    AirportSystem* system;

    QComboBox* searchTypeCombo;
    QLineEdit* searchEdit;
    QComboBox* departureCityCombo;
    QComboBox* arrivalCityCombo;
    QTableWidget* searchResultsTable;
    QPushButton* searchBtn;
};

#endif
