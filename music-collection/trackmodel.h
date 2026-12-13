#pragma once
#include <QSqlTableModel>

class TrackModel : public QSqlTableModel {
    Q_OBJECT
public:
    explicit TrackModel(QObject* parent = nullptr);
};