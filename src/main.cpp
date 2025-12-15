#include <QApplication>
#include <QFile>
#include <QDebug>
#include "views/MainWindow.h"
#include <QDir>
#include "exceptions/AirportException.h"

int main(int argc, char *argv[])
{
    QApplication app(argc, argv);

    qDebug() << "=== Program Starting ===";
    qDebug() << "=== Airport System Starting ===";

    try {
        MainWindow window;
        window.show();
        qDebug() << "=== MainWindow Created Successfully ===";
        qDebug() << "Airport System initialized successfully";

        return QApplication::exec();
    } catch (const AirportException& e) {
        qDebug() << "!!! AIRPORT ERROR:" << e.what();
        return -1;
    } catch (const std::exception &e) {
        qDebug() << "!!! CRITICAL ERROR:" << e.what();
        return -1;
    } catch (...) {
        qDebug() << "!!! UNKNOWN CRITICAL ERROR";
        return -1;
    }
}

