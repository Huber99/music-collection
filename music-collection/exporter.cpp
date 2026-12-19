#include "exporter.h"
#include <QSqlTableModel>
#include <QSqlRecord>
#include <QJsonArray>
#include <QJsonObject>
#include <QJsonDocument>
#include <QXmlStreamReader>
#include <QXmlStreamWriter>
#include <QFile>

bool Exporter::toJson(QSqlTableModel* model, const QString& path) {
    QJsonArray arr;
    for (int r = 0; r < model->rowCount(); ++r) {
        QSqlRecord rec = model->record(r);
        QJsonObject o;
        o["title"] = rec.value("title").toString();
        o["artist"] = rec.value("artist").toString();
        o["album"] = rec.value("album").toString();
        o["genre"] = rec.value("genre").toString();
        o["year"] = rec.value("year").toInt();
        o["rating"] = rec.value("rating").toInt();
        arr.append(o);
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

    model->database().transaction();
    for (const auto& v : arr) {
        const auto o = v.toObject();
        const int row = model->rowCount();
        model->insertRow(row);
        model->setData(model->index(row, 1), o["title"].toString());
        model->setData(model->index(row, 2), o["artist"].toString());
        model->setData(model->index(row, 3), o["album"].toString());
        model->setData(model->index(row, 4), o["genre"].toString());
        model->setData(model->index(row, 5), o["year"].toInt());
        model->setData(model->index(row, 6), o["rating"].toInt());
    }
    if (!model->submitAll()) { model->database().rollback(); return false; }
    model->database().commit();
    return true;
}

bool Exporter::toXml(QSqlTableModel* model, const QString& path) {
    QFile f(path);
    if (!f.open(QIODevice::WriteOnly)) return false;
    QXmlStreamWriter w(&f);
    w.setAutoFormatting(true);
    w.writeStartDocument();
    w.writeStartElement("collection");
    for (int r = 0; r < model->rowCount(); ++r) {
        QSqlRecord rec = model->record(r);
        w.writeStartElement("track");
        w.writeAttribute("title", rec.value("title").toString());
        w.writeAttribute("artist", rec.value("artist").toString());
        w.writeAttribute("album", rec.value("album").toString());
        w.writeAttribute("genre", rec.value("genre").toString());
        w.writeAttribute("year", QString::number(rec.value("year").toInt()));
        w.writeAttribute("rating", QString::number(rec.value("rating").toInt()));
        w.writeEndElement();
    }
    w.writeEndElement();
    w.writeEndDocument();
    return true;
}

bool Exporter::fromXml(const QString& path, QSqlTableModel* model) {
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly)) return false;

    QXmlStreamReader xml(&f);
    model->database().transaction();
    while (!xml.atEnd() && !xml.hasError()) {
        const auto token = xml.readNext();
        if (token == QXmlStreamReader::StartElement && xml.name() == "track") {
            const auto attrs = xml.attributes();
            const int row = model->rowCount();
            model->insertRow(row);
            model->setData(model->index(row, 1), attrs.value("title").toString());
            model->setData(model->index(row, 2), attrs.value("artist").toString());
            model->setData(model->index(row, 3), attrs.value("album").toString());
            model->setData(model->index(row, 4), attrs.value("genre").toString());
            model->setData(model->index(row, 5), attrs.value("year").toInt());
            model->setData(model->index(row, 6), attrs.value("rating").toInt());
        }
    }
    if (xml.hasError()) { model->database().rollback(); return false; }
    if (!model->submitAll()) { model->database().rollback(); return false; }
    model->database().commit();
    return true;
}