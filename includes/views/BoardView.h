#ifndef BOARDVIEW_H
#define BOARDVIEW_H

#include <QWidget>
#include <QTableWidget>
#include <QComboBox>
#include <QDateEdit>
#include <QGroupBox>
#include <QLabel>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QHeaderView>
#include <algorithm>
#include <ranges>
#include <vector>
#include "models/AirportSystem.h"

class BoardView : public QWidget
{
    Q_OBJECT

public:
    explicit BoardView(AirportSystem* system, QWidget *parent = nullptr);
    void refresh();

private slots:
    void onFiltersChanged();

private:
    void setupUI();
    void refreshBoard();

    AirportSystem* system;

    QComboBox* boardTypeCombo;
    QDateEdit* startDateEdit;
    QDateEdit* endDateEdit;
    QTableWidget* boardTable;
};

#endif
