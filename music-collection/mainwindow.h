#pragma once
#include <QMainWindow>
#include <QModelIndex>
#include "trackdialog.h"

class QTableView;
class QLineEdit;
class QComboBox;
class QLabel;
class QAction;
class QTimer;
class QProgressBar;
class QThread;
class TrackModel;
class StatsWidget;
class UdpSync;
class ApiClient;
class TrackService;

/**
 * @brief Главное окно приложения «Музыкальная коллекция».
 *
 * Объединяет CRUD-операции над треками, поиск и фильтрацию,
 * экспорт/импорт JSON и XML, фоновый импорт через QThread,
 * темы оформления (QSS + QSettings), UDP-синхронизацию и HTTP-клиент.
 */
class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    // CRUD
    void onAdd();
    void onEdit();
    void onDelete();

    // Экспорт / импорт
    void onExportJson();
    void onImportJson();
    void onExportXml();
    void onImportXml();
    void onImportAsync();

    // Поиск и фильтр
    void onApplyFilter();
    void onFocusSearch();

    // Тема
    void onToggleTheme();

    // Автосохранение
    void onAutoSave();

    // Сеть / API
    void onFetchArtist();
    void onSendUdp();

    // Справка
    void onAbout();

    // Статус и статистика
    void refreshStats();
    void refreshStatus();

private:
    void setupUi();
    void setupMenus();
    void setupToolbar();
    void setupTray();
    void applyTheme(bool dark);
    void loadSettings();
    void saveSettings();

    // Хелперы
    void writeDialogToModel(int row, const TrackDialog& dlg);
    QString chooseFile(bool save, const QString& filter);

    // Модель и сервис
    TrackModel* m_model;
    TrackService* m_service;

    // Виджеты
    QTableView* m_view;
    QLineEdit* m_search;
    QComboBox* m_genreFilter;
    QLabel* m_statusLabel;
    QProgressBar* m_progress;
    StatsWidget* m_stats;

    // Таймеры / потоки / сеть
    QTimer* m_autoSaveTimer;
    UdpSync* m_udp;
    ApiClient* m_api;
    QThread* m_importThread;

    // Действия меню и тулбара
    QAction* m_actAdd;
    QAction* m_actEdit;
    QAction* m_actDelete;
    QAction* m_actExportJson;
    QAction* m_actImportJson;
    QAction* m_actExportXml;
    QAction* m_actImportXml;
    QAction* m_actImportAsync;
    QAction* m_actTheme;
    QAction* m_actAbout;
    QAction* m_actFetchArtist;
    QAction* m_actSendUdp;

    bool m_darkTheme = false;
};