// apiclient.h
#pragma once
#include <QObject>
#include <QNetworkAccessManager>

class ApiClient : public QObject {
    Q_OBJECT
public:
    explicit ApiClient(QObject* parent = nullptr);
    void fetchArtistInfo(const QString& artist);   // MusicBrainz
signals:
    void dataReady(const QString& info);
    void errorOccurred(const QString& msg);
private slots:
    void onFinished();
private:
    QNetworkAccessManager* m_nam;
};