// platform.h
#pragma once
#include <QString>
class QWidget;

class Platform {
public:
    static void initTray(QWidget* parent);
    static void notify(const QString& title, const QString& text);
    static QString platformName();
    static void cleanup();
};