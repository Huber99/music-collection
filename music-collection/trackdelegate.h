// trackdelegate.h
#pragma once
#include <QStyledItemDelegate>

class TrackDelegate : public QStyledItemDelegate {
public:
    explicit TrackDelegate(QObject* parent = nullptr);
    void paint(QPainter* p, const QStyleOptionViewItem& o, const QModelIndex& i) const override;
};