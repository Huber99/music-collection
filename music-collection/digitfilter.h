// digitfilter.h
#pragma once
#include <QObject>

class DigitFilter : public QObject {
    Q_OBJECT
public:
    explicit DigitFilter(QObject* parent = nullptr);
protected:
    bool eventFilter(QObject* obj, QEvent* ev) override;
};