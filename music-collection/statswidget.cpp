// statswidget.cpp
#include "statswidget.h"
#include <QPainter>
#include <QColor>

StatsWidget::StatsWidget(QWidget* parent) : QWidget(parent) {
    setMinimumSize(200, 200);
}

void StatsWidget::setData(const QMap<QString, int>& byGenre) {
    m_data = byGenre;
    update();               // ЛР6: перерисовка через update(), не paintEvent()
}

void StatsWidget::paintEvent(QPaintEvent*) {
    QPainter p(this);
    p.setRenderHint(QPainter::Antialiasing);

    int total = 0;
    for (int v : m_data) total += v;
    if (total == 0) { p.drawText(rect(), Qt::AlignCenter, "Нет данных"); return; }

    const int size = qMin(width(), height()) - 40;
    const QRect pieRect((width() - size) / 2, (height() - size) / 2, size, size);

    int startAngle = 0;
    const QList<QColor> palette = {
        QColor("#e74c3c"), QColor("#3498db"), QColor("#2ecc71"),
        QColor("#f1c40f"), QColor("#9b59b6"), QColor("#1abc9c"),
        QColor("#e67e22"), QColor("#34495e")
    };
    int i = 0;
    for (auto it = m_data.begin(); it != m_data.end(); ++it, ++i) {
        const int span = int(360.0 * it.value() / total * 16);
        p.setBrush(palette[i % palette.size()]);
        p.setPen(Qt::white);
        p.drawPie(pieRect, startAngle, span);
        startAngle += span;
    }
}