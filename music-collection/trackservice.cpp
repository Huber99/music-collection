#include "trackservice.h"
#include "trackmodel.h"

TrackService::TrackService(TrackModel* model, QObject* parent)
    : QObject(parent), m_model(model) {
}

bool TrackService::addTrack(const QString& title, const QString& artist,
    const QString& album, const QString& genre,
    int year, int rating)
{
    const int row = m_model->rowCount();
    m_model->insertRow(row);
    m_model->setData(m_model->index(row, 1), title);
    m_model->setData(m_model->index(row, 2), artist);
    m_model->setData(m_model->index(row, 3), album);
    m_model->setData(m_model->index(row, 4), genre);
    m_model->setData(m_model->index(row, 5), year);
    m_model->setData(m_model->index(row, 6), rating);
    return m_model->submitAll();
}

bool TrackService::updateTrack(int row, const QString& title, const QString& artist,
    const QString& album, const QString& genre,
    int year, int rating)
{
    m_model->setData(m_model->index(row, 1), title);
    m_model->setData(m_model->index(row, 2), artist);
    m_model->setData(m_model->index(row, 3), album);
    m_model->setData(m_model->index(row, 4), genre);
    m_model->setData(m_model->index(row, 5), year);
    m_model->setData(m_model->index(row, 6), rating);
    return m_model->submitAll();
}

bool TrackService::deleteTrack(int row)
{
    m_model->removeRow(row);
    return m_model->submitAll();
}

void TrackService::filter(const QString& search, const QString& genre)
{
    QStringList conditions;
    if (!search.isEmpty()) {
        QString esc = search; esc.replace("'", "''");
        conditions << QString("(title LIKE '%%1%' OR artist LIKE '%%1%')").arg(esc);
    }
    if (!genre.isEmpty()) {
        QString esc = genre; esc.replace("'", "''");
        conditions << QString("genre = '%1'").arg(esc);
    }
    m_model->setFilter(conditions.isEmpty() ? QString() : conditions.join(" AND "));
    m_model->select();
}