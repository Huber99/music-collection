// database.cpp
#include "database.h"
#include <QStandardPaths>
#include <QDir>
#include <QSqlDatabase>
#include <QSqlQuery>
#include <QSqlError>
#include <QDebug>

QString Database::dbPath() {
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    return dir + QDir::separator() + "music.db";
}

bool Database::init() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbPath());
    if (!db.open()) {
        qCritical() << "[DB] не открыта:" << db.lastError().text();
        return false;
    }
    QSqlQuery q;
    if (!q.exec("CREATE TABLE IF NOT EXISTS tracks ("
        "id INTEGER PRIMARY KEY AUTOINCREMENT,"
        "title TEXT NOT NULL,"
        "artist TEXT NOT NULL,"
        "album TEXT,"
        "genre TEXT,"
        "year INTEGER,"
        "rating INTEGER DEFAULT 0)")) {
        qCritical() << "[DB] таблица не создана:" << q.lastError().text();
        return false;
    }
    qInfo() << "[DB] инициализирована:" << dbPath();
    return true;
}

void Database::close() {
    QSqlDatabase::database().close();
}