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
    return dir + "/music.db";
}

bool Database::init() {
    QSqlDatabase db = QSqlDatabase::addDatabase("QSQLITE");
    db.setDatabaseName(dbPath());
    if (!db.open()) {
        qCritical() << "DB open failed:" << db.lastError().text();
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
        "rating INTEGER DEFAULT 0"
        ")")) {
        qCritical() << "Table creation failed:" << q.lastError().text();
        return false;
    }
    qDebug() << "[DB] Инициализирована:" << dbPath();
    return true;
}

void Database::close() {
    QSqlDatabase::database().close();
}