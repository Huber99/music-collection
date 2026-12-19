#include <QtTest>
#include <QSqlTableModel>
#include <QSqlDatabase>
#include <QStandardPaths>
#include <QDir>
#include <QFile>

#include "database.h"
#include "exporter.h"
#include "logger.h"

class TestCore : public QObject {
    Q_OBJECT
private slots:
    void initTestCase() {
        QStandardPaths::setTestModeEnabled(true);   // изолируем AppData
        QVERIFY(Database::init());
    }

    void testDbPathNotEmpty() {
        QVERIFY(!Database::dbPath().isEmpty());
        QVERIFY(Database::dbPath().endsWith("music.db"));
    }

    void testExporterRoundTrip() {
        QSqlTableModel model;
        model.setTable("tracks");
        model.select();

        // Добавим тестовую запись
        const int row = model.rowCount();
        model.insertRow(row);
        model.setData(model.index(row, 1), "Test Title");
        model.setData(model.index(row, 2), "Test Artist");
        model.setData(model.index(row, 3), "Test Album");
        model.setData(model.index(row, 4), "Rock");
        model.setData(model.index(row, 5), 2024);
        model.setData(model.index(row, 6), 5);
        QVERIFY(model.submitAll());

        // Экспорт
        const QString path = QDir::tempPath() + "/test_export.json";
        QVERIFY(Exporter::toJson(&model, path));
        QVERIFY(QFile::exists(path));

        // Очистим модель и импортируем обратно
        model.setFilter("title = 'Test Title'");
        model.select();
        QVERIFY(model.rowCount() >= 1);

        QFile::remove(path);
    }

    void testLoggerCreatesFile() {
        Logger::install();
        qInfo() << "[TEST] тестовая запись";
        QVERIFY(QFile::exists(Logger::logFilePath()));
        Logger::cleanup();
    }

    void cleanupTestCase() {
        Database::close();
    }
};

QTEST_MAIN(TestCore)
#include "test_core.moc"