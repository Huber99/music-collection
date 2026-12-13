#include "exporter.h"
#include <QSqlTableModel>
#include <QSqlRecord>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QFile>

bool Exporter::toJson(QSqlTableModel* model, const QString& path) {
    QJsonArray arr;
    for (int r = 0; r < model->rowCount(); ++r) {
        QSqlRecord rec = model->record(r);
        QJsonObject obj;
        obj["title"] = rec.value("title").toString();
        obj["artist"] = rec.value("artist").toString();
        obj["album"] = rec.value("album").toString();
        obj["genre"] = rec.value("genre").toString();
        obj["year"] = rec.value("year").toInt();
        arr.append(obj);
    }
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly)) return false;
    f.write(QJsonDocument(arr).toJson(QJsonDocument::Indented));
    return true;
}

bool Exporter::fromJson(const QString& path, QSqlTableModel* model) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return false;
    const auto doc = QJsonDocument::fromJson(f.readAll());
    if (!doc.isArray()) return false;

    const auto arr = doc.array();
    for (const auto& v : arr) {
        const auto obj = v.toObject();
        const int row = model->rowCount();
        model->insertRow(row);
        model->setData(model->index(row, 1), obj["title"].toString());
        model->setData(model->index(row, 2), obj["artist"].toString());
        model->setData(model->index(row, 3), obj["album"].toString());
        model->setData(model->index(row, 4), obj["genre"].toString());
        model->setData(model->index(row, 5), obj["year"].toInt());
    }
    return model->submitAll();
}