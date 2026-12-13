// importworker.h
#pragma once
#include <QObject>
#include <QString>
class QSqlTableModel;

class ImportWorker : public QObject {
    Q_OBJECT
public:
    ImportWorker(QSqlTableModel* model, const QString& path, QObject* parent = nullptr);
public slots:
    void process();
signals:
    void progress(int percent);
    void finished(int imported);
    void errorOccurred(const QString& msg);
private:
    QSqlTableModel* m_model;
    QString m_path;
};