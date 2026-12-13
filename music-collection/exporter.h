// exporter.h
#pragma once
#include <QString>
class QSqlTableModel;

class Exporter {
public:
    static bool toJson(QSqlTableModel* model, const QString& path);
    static bool fromJson(const QString& path, QSqlTableModel* model);
    static bool toXml(QSqlTableModel* model, const QString& path);
};