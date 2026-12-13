// notification.cpp
#include "notification.h"
#include <QGraphicsOpacityEffect>
#include <QSequentialAnimationGroup>
#include <QPauseAnimation>
#include <QTimer>

NotificationWidget::NotificationWidget(const QString& text, QWidget* parent)
    : QLabel(text, parent)
{
    setStyleSheet("background:#2c3e50; color:white; padding:10px; border-radius:6px;");
    setAlignment(Qt::AlignCenter);
    auto* effect = new QGraphicsOpacityEffect(this);
    effect->setOpacity(0.0);
    setGraphicsEffect(effect);
    resize(sizeHint());
}

void NotificationWidget::popup() {
    auto* effect = qobject_cast<QGraphicsOpacityEffect*>(graphicsEffect());
    auto* fadeIn = new QPropertyAnimation(effect, "opacity");
    fadeIn->setDuration(250);
    fadeIn->setStartValue(0.0);
    fadeIn->setEndValue(1.0);

    auto* pause = new QPauseAnimation(2000);

    auto* fadeOut = new QPropertyAnimation(effect, "opacity");
    fadeOut->setDuration(400);
    fadeOut->setStartValue(1.0);
    fadeOut->setEndValue(0.0);

    auto* group = new QSequentialAnimationGroup(this);
    group->addAnimation(fadeIn);
    group->addAnimation(pause);
    group->addAnimation(fadeOut);
    connect(group, &QAbstractAnimation::finished, this, &QObject::deleteLater);
    group->start();
}