// logger.h
#pragma once
#include <QString>

class Logger {
public:
    static void install();          // qInstallMessageHandler
    static QString logFilePath();
    static void cleanup();
};