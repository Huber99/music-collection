#include <QApplication>
#include "logger.h"
#include "database.h"
#include "mainwindow.h"
#include "platform.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);
    app.setApplicationName("MusicCollection");
    app.setOrganizationName("PIJ-b-o-24-1");

    Logger::install();
    qInfo() << "[APP] старт на" << Platform::platformName();

    if (!Database::init()) {
        qCritical() << "[APP] БД не открыта";
        return 1;
    }

    MainWindow w;
    w.show();

    const int rc = app.exec();
    Database::close();
    Logger::cleanup();
    return rc;
}