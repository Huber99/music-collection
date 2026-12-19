#pragma once
#include <QString>

/**
 * @brief Логирование в файл через qInstallMessageHandler (ЛР16).
 * Файл: QStandardPaths::AppDataLocation/log.txt
 */
class Logger {
public:
    static void install();
    static QString logFilePath();
    static void cleanup();
};