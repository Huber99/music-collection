#include "mainwindow.h"
#include "trackmodel.h"
#include "trackdialog.h"
#include "exporter.h"

#include <QTableView>
#include <QLineEdit>
#include <QComboBox>
#include <QLabel>
#include <QAction>
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QWidget>
#include <QShortcut>
#include <QFileDialog>
#include <QMessageBox>
#include <QHeaderView>
#include <QSqlRecord>
#include <QSqlError>
#include <QApplication>
#include <QDebug>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), m_model(nullptr), m_view(nullptr), m_search(nullptr),
    m_genreFilter(nullptr), m_statusLabel(nullptr)
{
    setupUi();
    setupMenus();
    setupToolbar();

    new QShortcut(QKeySequence::New, this, SLOT(onAdd()));
    new QShortcut(QKeySequence::Delete, this, SLOT(onDelete()));
    new QShortcut(QKeySequence::Find, this, SLOT(onFocusSearch()));
    new QShortcut(QKeySequence::Save, this, SLOT(onExportJson()));

    refreshStatus();
    qDebug() << "[INIT] MainWindow создан";
}

MainWindow::~MainWindow()
{
    qDebug() << "[DESTROY] MainWindow";
}

void MainWindow::setupUi()
{
    setWindowTitle(QStringLiteral("Музыкальная коллекция — v1.0"));
    resize(900, 600);

    auto* central = new QWidget(this);
    auto* root = new QVBoxLayout(central);
    root->setContentsMargins(12, 12, 12, 12);
    root->setSpacing(8);

    auto* searchRow = new QHBoxLayout();

    m_search = new QLineEdit(central);
    m_search->setPlaceholderText(QStringLiteral("Поиск по названию или исполнителю (Ctrl+F)…"));
    m_search->setClearButtonEnabled(true);

    m_genreFilter = new QComboBox(central);
    m_genreFilter->addItem(QStringLiteral("Все жанры"), QString());
    m_genreFilter->addItems({
        "Rock", "Pop", "Jazz", "Classical", "Electronic",
        "Hip-Hop", "Metal", "Folk", "Other"
        });

    searchRow->addWidget(m_search, 1);
    searchRow->addWidget(m_genreFilter);
    root->addLayout(searchRow);

    m_model = new TrackModel(this);

    m_view = new QTableView(central);
    m_view->setModel(m_model);
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    m_view->setSortingEnabled(true);
    m_view->horizontalHeader()->setStretchLastSection(true);
    m_view->verticalHeader()->setVisible(false);
    m_view->setAlternatingRowColors(true);
    m_view->setColumnHidden(0, true); // Скрываем ID

    root->addWidget(m_view, 1);

    m_statusLabel = new QLabel(this);
    statusBar()->addPermanentWidget(m_statusLabel);

    setCentralWidget(central);

    connect(m_search, &QLineEdit::textChanged, this, &MainWindow::onApplyFilter);
    connect(m_genreFilter, QOverload<int>::of(&QComboBox::currentIndexChanged), this, &MainWindow::onApplyFilter);
    connect(m_model, &TrackModel::dataChanged, this, &MainWindow::refreshStatus);
    connect(m_model, &TrackModel::rowsInserted, this, &MainWindow::refreshStatus);
    connect(m_model, &TrackModel::rowsRemoved, this, &MainWindow::refreshStatus);
}

void MainWindow::setupMenus()
{
    auto* fileMenu = menuBar()->addMenu(QStringLiteral("&Файл"));
    m_actExport = fileMenu->addAction(QStringLiteral("Экспорт в JSON…"), this, &MainWindow::onExportJson);
    m_actExport->setShortcut(QKeySequence::Save);
    m_actImport = fileMenu->addAction(QStringLiteral("Импорт из JSON…"), this, &MainWindow::onImportJson);
    fileMenu->addSeparator();
    QAction* actQuit = fileMenu->addAction(QStringLiteral("Выход"), QKeySequence::Quit, this, &QWidget::close);

    auto* editMenu = menuBar()->addMenu(QStringLiteral("&Правка"));
    m_actAdd = editMenu->addAction(QStringLiteral("Добавить трек…"), this, &MainWindow::onAdd);
    m_actAdd->setShortcut(QKeySequence::New);
    m_actEdit = editMenu->addAction(QStringLiteral("Редактировать…"), this, &MainWindow::onEdit);
    m_actDelete = editMenu->addAction(QStringLiteral("Удалить"), this, &MainWindow::onDelete);
    m_actDelete->setShortcut(QKeySequence::Delete);
    editMenu->addSeparator();
    editMenu->addAction(QStringLiteral("Поиск (Ctrl+F)"), QKeySequence(), this, &MainWindow::onFocusSearch);

    auto* viewMenu = menuBar()->addMenu(QStringLiteral("&Вид"));
    m_actTheme = viewMenu->addAction(QStringLiteral("Тёмная тема"), this, &MainWindow::onToggleTheme);

    auto* helpMenu = menuBar()->addMenu(QStringLiteral("&Справка"));
    m_actAbout = helpMenu->addAction(QStringLiteral("О программе…"), this, &MainWindow::onAbout);
}

void MainWindow::setupToolbar()
{
    auto* tb = addToolBar(QStringLiteral("Основная"));
    tb->setMovable(false);
    tb->addAction(m_actAdd);
    tb->addAction(m_actEdit);
    tb->addAction(m_actDelete);
    tb->addSeparator();
    tb->addAction(m_actExport);
    tb->addAction(m_actImport);
    tb->addSeparator();
    tb->addAction(m_actTheme);
}

void MainWindow::onAdd()
{
    TrackDialog dlg(this);
    if (dlg.exec() != QDialog::Accepted) return;

    const int row = m_model->rowCount();
    m_model->insertRow(row);
    m_model->setData(m_model->index(row, 1), dlg.title());
    m_model->setData(m_model->index(row, 2), dlg.artist());
    m_model->setData(m_model->index(row, 3), dlg.album());
    m_model->setData(m_model->index(row, 4), dlg.genre());
    m_model->setData(m_model->index(row, 5), dlg.year());

    if (!m_model->submitAll()) {
        QMessageBox::warning(this, "Ошибка БД", m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    qDebug() << "[CRUD] добавлен трек:" << dlg.title();
}

void MainWindow::onEdit()
{
    const QModelIndex idx = m_view->currentIndex();
    if (!idx.isValid()) {
        QMessageBox::information(this, "Правка", "Выберите трек.");
        return;
    }

    const int row = idx.row();
    const QSqlRecord rec = m_model->record(row);

    TrackDialog dlg(this);
    dlg.setEditData(rec.value("title").toString(), rec.value("artist").toString(),
        rec.value("album").toString(), rec.value("genre").toString(),
        rec.value("year").toInt());

    if (dlg.exec() != QDialog::Accepted) return;

    m_model->setData(m_model->index(row, 1), dlg.title());
    m_model->setData(m_model->index(row, 2), dlg.artist());
    m_model->setData(m_model->index(row, 3), dlg.album());
    m_model->setData(m_model->index(row, 4), dlg.genre());
    m_model->setData(m_model->index(row, 5), dlg.year());

    if (!m_model->submitAll()) {
        QMessageBox::warning(this, "Ошибка БД", m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    qDebug() << "[CRUD] отредактирован:" << dlg.title();
}

void MainWindow::onDelete()
{
    const QModelIndex idx = m_view->currentIndex();
    if (!idx.isValid()) return;

    const QString name = m_model->record(idx.row()).value("title").toString();
    if (QMessageBox::question(this, "Удаление", "Удалить трек «" + name + "»?") != QMessageBox::Yes) return;

    m_model->removeRow(idx.row());
    if (!m_model->submitAll()) {
        QMessageBox::warning(this, "Ошибка БД", m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    qDebug() << "[CRUD] удален:" << name;
}

void MainWindow::onExportJson()
{
    const QString path = QFileDialog::getSaveFileName(this, "Экспорт в JSON", "music.json", "JSON (*.json)");
    if (path.isEmpty()) return;

    if (Exporter::toJson(m_model, path)) {
        statusBar()->showMessage("Экспортировано: " + path, 3000);
    }
    else {
        QMessageBox::warning(this, "Ошибка", "Не удалось записать файл.");
    }
}

void MainWindow::onImportJson()
{
    const QString path = QFileDialog::getOpenFileName(this, "Импорт из JSON", "", "JSON (*.json)");
    if (path.isEmpty()) return;

    if (Exporter::fromJson(path, m_model)) {
        statusBar()->showMessage("Импортировано: " + path, 3000);
    }
    else {
        QMessageBox::warning(this, "Ошибка", "Не удалось прочитать файл.");
    }
}

void MainWindow::onFocusSearch()
{
    m_search->setFocus();
    m_search->selectAll();
}

void MainWindow::onApplyFilter()
{
    QStringList conditions;
    const QString search = m_search->text().trimmed();
    if (!search.isEmpty()) {
        QString esc = search; esc.replace("'", "''");
        conditions << QString("(title LIKE '%%1%' OR artist LIKE '%%1%')").arg(esc);
    }

    const QString genre = m_genreFilter->currentData().toString();
    if (!genre.isEmpty()) {
        QString esc = genre; esc.replace("'", "''");
        conditions << QString("genre = '%1'").arg(esc);
    }

    m_model->setFilter(conditions.isEmpty() ? QString() : conditions.join(" AND "));
    m_model->select();
    refreshStatus();
}

void MainWindow::onToggleTheme()
{
    m_darkTheme = !m_darkTheme;
    applyTheme(m_darkTheme);
    m_actTheme->setText(m_darkTheme ? "Светлая тема" : "Тёмная тема");
}

void MainWindow::applyTheme(bool dark)
{
    if (dark) {
        qApp->setStyleSheet(
            "QMainWindow, QWidget { background:#1e1e1e; color:#e0e0e0; }"
            "QTableView { background:#252526; alternate-background-color:#2d2d30; gridline-color:#3e3e42; selection-background-color:#094771; }"
            "QLineEdit, QComboBox { background:#2d2d30; border:1px solid #3e3e42; padding:3px; }"
            "QToolBar { background:#2d2d30; }"
            "QStatusBar { background:#007acc; color:white; }"
            "QMenuBar { background:#2d2d30; } QMenu { background:#2d2d30; }"
        );
    }
    else {
        qApp->setStyleSheet("");
    }
}

void MainWindow::onAbout()
{
    QMessageBox::about(this, "О программе",
        "<b>Музыкальная коллекция</b> v1.0<br>Сквозной проект.<br>Вариант 13.");
}

void MainWindow::refreshStatus()
{
    m_statusLabel->setText(QString("Треков: %1").arg(m_model->rowCount()));
}