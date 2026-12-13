// statswidget.h
#pragma once
#include <QWidget>
#include <QMap>

class StatsWidget : public QWidget {
    Q_OBJECT
public:
    explicit StatsWidget(QWidget* parent = nullptr);
    void setData(const QMap<QString, int>& byGenre);
protected:
    void paintEvent(QPaintEvent*) override;
private:
    QMap<QString, int> m_data;
};