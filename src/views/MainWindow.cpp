#include "views/MainWindow.h"
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent),
    system(new AirportSystem())
{
    qDebug() << "=== MainWindow Constructor ===";
    setupUI();
    qDebug() << "=== MainWindow Constructor Complete ===";
}

MainWindow::~MainWindow()
{
    delete system;
}

void MainWindow::setupUI()
{
    setWindowTitle("Информационная система аэропорта");
    setMinimumSize(1200, 800);

    tabWidget = new QTabWidget(this);
    setCentralWidget(tabWidget);

    flightManagementView = new FlightManagementView(system, this);
    bookingView = new BookingView(system, this);
    searchView = new SearchView(system, this);
    boardView = new BoardView(system, this);

    connect(flightManagementView, &FlightManagementView::needsRefresh,
            this, &MainWindow::refreshAllViews);

    tabWidget->addTab(flightManagementView, "Управление рейсами");
    tabWidget->addTab(bookingView, "Бронирование");
    tabWidget->addTab(searchView, "Поиск");
    tabWidget->addTab(boardView, "Табло рейсов");

    connect(bookingView, &BookingView::bookingChanged,
            this, &MainWindow::refreshAllViews);
}

void MainWindow::refreshAllViews()
{
    flightManagementView->refreshTable();
    bookingView->refresh();
    boardView->refresh();
}

