// trackmodel.cpp
#include "trackmodel.h"
#include <QSqlQuery>

TrackModel::TrackModel(QObject* parent) : QSqlTableModel(parent) {
    setTable("tracks");
    setEditStrategy(QSqlTableModel::OnManualSubmit);
    setHeaderData(1, Qt::Horizontal, "Название");
    setHeaderData(2, Qt::Horizontal, "Исполнитель");
    setHeaderData(3, Qt::Horizontal, "Альбом");
    setHeaderData(4, Qt::Horizontal, "Жанр");
    setHeaderData(5, Qt::Horizontal, "Год");
    setHeaderData(6, Qt::Horizontal, "Рейтинг");
    select();
}

QStringList TrackModel::genres() const {
    QStringList result;
    QSqlQuery q("SELECT DISTINCT genre FROM tracks WHERE genre IS NOT NULL ORDER BY genre");
    while (q.next()) result << q.value(0).toString();
    return result;
}

void TrackModel::refresh() { select(); }