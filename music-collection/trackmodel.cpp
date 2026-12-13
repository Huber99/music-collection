#include "trackmodel.h"

TrackModel::TrackModel(QObject* parent) : QSqlTableModel(parent) {
    setTable("tracks");
    setEditStrategy(QSqlTableModel::OnManualSubmit);
    setHeaderData(1, Qt::Horizontal, "Название");
    setHeaderData(2, Qt::Horizontal, "Исполнитель");
    setHeaderData(3, Qt::Horizontal, "Альбом");
    setHeaderData(4, Qt::Horizontal, "Жанр");
    setHeaderData(5, Qt::Horizontal, "Год");
    select();
}