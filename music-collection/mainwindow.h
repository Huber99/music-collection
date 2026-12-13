#pragma once
#include <QMainWindow>
#include <QModelIndex>

class QTableView;
class QLineEdit;
class QComboBox;
class QLabel;
class QAction;
class TrackModel;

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
    void onFocusSearch();
    void onApplyFilter();
    void onToggleTheme();
    void onAbout();
    void refreshStatus();

private:
    void setupUi();
    void setupMenus();
    void setupToolbar();
    void applyTheme(bool dark);

    TrackModel* m_model;
    QTableView* m_view;
    QLineEdit* m_search;
    QComboBox* m_genreFilter;
    QLabel* m_statusLabel;

    QAction* m_actAdd;
    QAction* m_actEdit;
    QAction* m_actDelete;
    QAction* m_actExport;
    QAction* m_actImport;
    QAction* m_actTheme;
    QAction* m_actAbout;

    bool m_darkTheme = false;
};