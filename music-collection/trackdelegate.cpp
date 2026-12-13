#include "trackdelegate.h"
#include <QPainter>
#include <QColor>

TrackDelegate::TrackDelegate(QObject* parent) : QStyledItemDelegate(parent) {}

void TrackDelegate::paint(QPainter* painter, const QStyleOptionViewItem& option,
    const QModelIndex& index) const
{
    // Рисуем маркер ТОЛЬКО в колонке «Рейтинг» (индекс 6).
    // Во всех остальных колонках — стандартная отрисовка.
    if (index.column() != 6) {
        QStyledItemDelegate::paint(painter, option, index);
        return;
    }

    painter->save();

    // 1. Базовая отрисовка текста (цифра рейтинга)
    QStyledItemDelegate::paint(painter, option, index);

    // 2. Маркер у ПРАВОГО края ячейки, не наезжая на цифру
    const int rating = index.data(Qt::DisplayRole).toInt();
    QColor badge = (rating >= 5) ? QColor("#f1c40f")
        : (rating >= 3) ? QColor("#2ecc71")
        : QColor("#7f8c8d");

    const QRect r = option.rect;
    const int dot = 8;                 // диаметр точки
    const int margin = 8;              // отступ от правого края

    painter->setRenderHint(QPainter::Antialiasing, true);
    painter->setBrush(badge);
    painter->setPen(Qt::NoPen);
    painter->drawEllipse(QPoint(r.right() - margin - dot / 2,
        r.center().y()), dot / 2, dot / 2);

    painter->restore();
}