#pragma once
#include <QObject>
#include <QString>
class TrackModel;

/**
 * @brief Сервис CRUD над TrackModel. Отделяет бизнес-логику от UI.
 */
class TrackService : public QObject {
    Q_OBJECT
public:
    explicit TrackService(TrackModel* model, QObject* parent = nullptr);

    bool addTrack(const QString& title, const QString& artist,
        const QString& album, const QString& genre,
        int year, int rating);
    bool updateTrack(int row, const QString& title, const QString& artist,
        const QString& album, const QString& genre,
        int year, int rating);
    bool deleteTrack(int row);
    void filter(const QString& search, const QString& genre);

private:
    TrackModel* m_model;
};