// platform.cpp
#include "platform.h"
#include <QDebug>
#include <QDir>
#include <QApplication>
#include <QKeySequence>

#ifdef Q_OS_WIN
#include <QSystemTrayIcon>
#include <QMenu>
static QSystemTrayIcon* g_tray = nullptr;
#endif

void Platform::initTray(QWidget* parent) {
#ifdef Q_OS_WIN
    if (!QSystemTrayIcon::isSystemTrayAvailable()) {
        qWarning() << "[PLATFORM] трей недоступен";
        return;
    }
    g_tray = new QSystemTrayIcon(parent);
    g_tray->setIcon(QIcon(":/icons/app.png"));
    auto* menu = new QMenu(parent);
    menu->addAction("Показать", parent, &QWidget::show);
    menu->addAction("Выход", qApp, &QApplication::quit);
    g_tray->setContextMenu(menu);
    g_tray->show();
    qInfo() << "[PLATFORM] системный трей инициализирован (Windows)";
#elif defined(Q_OS_LINUX)
    qInfo() << "[PLATFORM] Linux: трей не используется, уведомления — в лог";
#else
    qInfo() << "[PLATFORM] платформа не поддерживает трей";
#endif
}

void Platform::notify(const QString& title, const QString& text) {
#ifdef Q_OS_WIN
    if (g_tray) g_tray->showMessage(title, text, QSystemTrayIcon::Information, 3000);
#else
    qInfo() << "[NOTIFY]" << title << ":" << text;
#endif
}

QString Platform::platformName() {
#if defined(Q_OS_WIN)
    return "Windows";
#elif defined(Q_OS_LINUX)
    return "Linux";
#elif defined(Q_OS_MAC)
    return "macOS";
#else
    return "Unknown";
#endif
}

void Platform::cleanup() {
#ifdef Q_OS_WIN
    if (g_tray) { g_tray->hide(); delete g_tray; g_tray = nullptr; }
#endif
}