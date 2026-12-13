#include <QApplication>
#include <QDebug>
#include "database.h"
#include "mainwindow.h"

int main(int argc, char* argv[])
{
    QApplication app(argc, argv);

    // Настройки для QStandardPaths (где будет храниться БД)
    app.setApplicationName("MusicCollection");
    app.setOrganizationName("PIJ-b-o-24-1");

    // Инициализация базы данных
    if (!Database::init()) {
        qCritical() << "Критическая ошибка: не удалось открыть базу данных!";
        return 1;
    }

    MainWindow w;
    w.show();

    int result = app.exec();

    Database::close();
    return result;
}