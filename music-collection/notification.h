// notification.h
#pragma once
#include <QLabel>
#include <QPropertyAnimation>

class NotificationWidget : public QLabel {
    Q_OBJECT
public:
    explicit NotificationWidget(const QString& text, QWidget* parent = nullptr);
    void popup();
};