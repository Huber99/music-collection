// apiclient.cpp
#include "apiclient.h"
#include <QNetworkRequest>
#include <QNetworkReply>
#include <QUrl>
#include <QUrlQuery>
#include <QJsonDocument>
#include <QJsonObject>
#include <QJsonArray>

ApiClient::ApiClient(QObject* parent) : QObject(parent),
m_nam(new QNetworkAccessManager(this)) {
}

void ApiClient::fetchArtistInfo(const QString& artist) {
    QUrl url("https://musicbrainz.org/ws/2/artist/");
    QUrlQuery q;
    q.addQueryItem("query", artist);
    q.addQueryItem("fmt", "json");
    url.setQuery(q);

    QNetworkRequest req(url);
    req.setHeader(QNetworkRequest::UserAgentHeader, "MusicCollection/1.0 (student@example.com)");
    QNetworkReply* reply = m_nam->get(req);
    connect(reply, &QNetworkReply::finished, this, &ApiClient::onFinished);
    connect(reply, &QNetworkReply::finished, reply, &QObject::deleteLater);
}

void ApiClient::onFinished() {
    auto* reply = qobject_cast<QNetworkReply*>(sender());
    if (!reply) return;
    if (reply->error() != QNetworkReply::NoError) {
        emit errorOccurred(reply->errorString());
        return;
    }
    const auto doc = QJsonDocument::fromJson(reply->readAll());
    const auto arr = doc.object()["artists"].toArray();
    if (arr.isEmpty()) { emit dataReady("Исполнитель не найден"); return; }
    const auto first = arr[0].toObject();
    emit dataReady(QString("%1 — страна: %2").arg(
        first["name"].toString(), first["country"].toString()));
}