#pragma once
#include <QString>
class QSqlTableModel;

/**
 * @brief Экспорт/импорт коллекции в JSON и XML (ЛР10).
 */
class Exporter {
public:
    static bool toJson(QSqlTableModel* model, const QString& path);
    static bool fromJson(const QString& path, QSqlTableModel* model);
    static bool toXml(QSqlTableModel* model, const QString& path);
    static bool fromXml(const QString& path, QSqlTableModel* model);
};