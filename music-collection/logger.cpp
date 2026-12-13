// logger.cpp
#include "logger.h"
#include <QStandardPaths>
#include <QDir>
#include <QDateTime>
#include <QFile>
#include <QMutex>
#include <QTextStream>
#include <QDebug>

static QFile* g_logFile = nullptr;
static QMutex  g_logMutex;

static void messageHandler(QtMsgType type, const QMessageLogContext& ctx, const QString& msg)
{
    QMutexLocker lock(&g_logMutex);
    const char* lvl = "INFO";
    switch (type) {
    case QtDebugMsg:    lvl = "DEBUG"; break;
    case QtInfoMsg:     lvl = "INFO";  break;
    case QtWarningMsg:  lvl = "WARN";  break;
    case QtCriticalMsg: lvl = "CRIT";  break;
    case QtFatalMsg:    lvl = "FATAL"; break;
    }
    const QString line = QString("[%1] [%2] %3\n")
        .arg(QDateTime::currentDateTime().toString("yyyy-MM-dd HH:mm:ss"), lvl, msg);

    if (g_logFile && g_logFile->isOpen()) {
        QTextStream out(g_logFile);
        out << line;
        out.flush();
    }
    // Дублируем в консоль
    fprintf(stderr, "%s", line.toLocal8Bit().constData());
}

void Logger::install()
{
    const QString dir = QStandardPaths::writableLocation(QStandardPaths::AppDataLocation);
    QDir().mkpath(dir);
    g_logFile = new QFile(dir + QDir::separator() + "log.txt");
    g_logFile->open(QIODevice::Append | QIODevice::Text);
    qInstallMessageHandler(messageHandler);
    qInfo() << "[LOGGER] установлен, файл:" << g_logFile->fileName();
}

QString Logger::logFilePath()
{
    return g_logFile ? g_logFile->fileName() : QString();
}

void Logger::cleanup()
{
    qInstallMessageHandler(nullptr);
    if (g_logFile) { g_logFile->close(); delete g_logFile; g_logFile = nullptr; }
}
