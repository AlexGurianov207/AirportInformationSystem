#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QTabWidget>
#include "models/AirportSystem.h"
#include "views/FlightManagementView.h"
#include "views/BookingView.h"
#include "views/SearchView.h"
#include "views/BoardView.h"

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow() override;

private slots:
    void refreshAllViews();

private:
    void setupUI();

    AirportSystem *system = nullptr;
    QTabWidget *tabWidget = nullptr;

    FlightManagementView *flightManagementView = nullptr;
    BookingView *bookingView = nullptr;
    SearchView *searchView = nullptr;
    BoardView *boardView = nullptr;
};

#endif

