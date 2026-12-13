#pragma once
#include <QMainWindow>
#include <QModelIndex>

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

class MainWindow : public QMainWindow {
    Q_OBJECT
public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow() override;

private slots:
    void onAdd();
    void onEdit();
    void onDelete();
    void onExportJson();
    void onImportJson();
    void onExportXml();
    void onImportAsync();
    void onApplyFilter();
    void onToggleTheme();
    void onAutoSave();
    void onFetchArtist();
    void onSendUdp();
    void onFocusSearch();
    void onAbout();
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

    TrackModel* m_model;
    QTableView* m_view;
    QLineEdit* m_search;
    QComboBox* m_genreFilter;
    QLabel* m_statusLabel;
    QProgressBar* m_progress;
    StatsWidget* m_stats;
    QTimer* m_autoSaveTimer;
    UdpSync* m_udp;
    ApiClient* m_api;
    QThread* m_importThread;

    QAction* m_actAdd;
    QAction* m_actEdit;
    QAction* m_actDelete;
    QAction* m_actExportJson;
    QAction* m_actImportJson;
    QAction* m_actExportXml;
    QAction* m_actImportAsync;
    QAction* m_actTheme;
    QAction* m_actAbout;
    QAction* m_actFetchArtist;
    QAction* m_actSendUdp;

    bool m_darkTheme = false;
};