// importworker.cpp
#include "importworker.h"
#include <QSqlTableModel>
#include <QJsonDocument>
#include <QJsonArray>
#include <QJsonObject>
#include <QFile>
#include <QThread>

ImportWorker::ImportWorker(QSqlTableModel* model, const QString& path, QObject* parent)
    : QObject(parent), m_model(model), m_path(path) {
}

void ImportWorker::process() {
    QFile f(m_path);
    if (!f.open(QIODevice::ReadOnly)) {
        emit errorOccurred("Не удалось открыть файл");
        emit finished(0);
        return;
    }
    const auto doc = QJsonDocument::fromJson(f.readAll());
    if (!doc.isArray()) {
        emit errorOccurred("Неверный формат JSON");
        emit finished(0);
        return;
    }
    const auto arr = doc.array();
    const int total = arr.size();
    int imported = 0;

    for (int i = 0; i < total; ++i) {
        const auto o = arr[i].toObject();
        const int row = m_model->rowCount();
        m_model->insertRow(row);
        m_model->setData(m_model->index(row, 1), o["title"].toString());
        m_model->setData(m_model->index(row, 2), o["artist"].toString());
        m_model->setData(m_model->index(row, 3), o["album"].toString());
        m_model->setData(m_model->index(row, 4), o["genre"].toString());
        m_model->setData(m_model->index(row, 5), o["year"].toInt());
        m_model->setData(m_model->index(row, 6), o["rating"].toInt());
        ++imported;
        emit progress(int(100.0 * imported / total));
        QThread::msleep(20);   // имитация работы
    }
    m_model->submitAll();
    emit finished(imported);
}