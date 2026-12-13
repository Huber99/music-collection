#include "mainwindow.h"
#include "trackmodel.h"
#include "trackdelegate.h"
#include "trackdialog.h"
#include "exporter.h"
#include "importworker.h"
#include "statswidget.h"
#include "udpsync.h"
#include "apiclient.h"
#include "platform.h"
#include "notification.h"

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
#include <QSettings>
#include <QTimer>
#include <QProgressBar>
#include <QThread>
#include <QDebug>
#include <QStandardPaths>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent), m_model(nullptr), m_view(nullptr),
    m_search(nullptr), m_genreFilter(nullptr), m_statusLabel(nullptr),
    m_progress(nullptr), m_stats(nullptr), m_autoSaveTimer(nullptr),
    m_udp(nullptr), m_api(nullptr), m_importThread(nullptr)
{
    setupUi();
    setupMenus();
    setupToolbar();
    setupTray();
    loadSettings();

    // ЛР3: таймер автосохранения
    m_autoSaveTimer = new QTimer(this);
    m_autoSaveTimer->setInterval(60'000);
    connect(m_autoSaveTimer, &QTimer::timeout, this, &MainWindow::onAutoSave);
    m_autoSaveTimer->start();

    // ЛР12: UDP-синхронизация
    m_udp = new UdpSync(this);
    m_udp->start(45454);
    connect(m_udp, &UdpSync::messageReceived, this,
        [this](const QString& text, const QHostAddress& from) {
            qInfo() << "[UDP] от" << from.toString() << ":" << text;
            auto* n = new NotificationWidget("Получено: " + text, this);
            n->move(width() - 280, 20);
            n->show();
            n->popup();
        });

    // ЛР13: HTTP-клиент
    m_api = new ApiClient(this);
    connect(m_api, &ApiClient::dataReady, this,
        [this](const QString& info) {
            statusBar()->showMessage("API: " + info, 5000);
        });
    connect(m_api, &ApiClient::errorOccurred, this,
        [this](const QString& e) {
            statusBar()->showMessage("API ошибка: " + e, 5000);
        });

    // ЛР3: лямбда-слоты для обновления статуса
    connect(m_model, &TrackModel::dataChanged, this, [this] { refreshStatus(); });
    connect(m_model, &TrackModel::rowsInserted, this, [this] { refreshStatus(); });
    connect(m_model, &TrackModel::rowsRemoved, this, [this] { refreshStatus(); });

    refreshStatus();
    refreshStats();
    qInfo() << "[INIT] MainWindow создан на платформе" << Platform::platformName();
}

MainWindow::~MainWindow() {
    Platform::cleanup();
    qInfo() << "[DESTROY] MainWindow";
}

void MainWindow::setupUi()
{
    setWindowTitle(QStringLiteral("Музыкальная коллекция — v1.0 (%1)").arg(Platform::platformName()));
    resize(1000, 650);

    auto* central = new QWidget(this);
    auto* root = new QVBoxLayout(central);
    root->setContentsMargins(12, 12, 12, 12);
    root->setSpacing(8);

    // Панель поиска и фильтра
    auto* searchRow = new QHBoxLayout();

    m_search = new QLineEdit(central);
    m_search->setPlaceholderText("Поиск по названию или исполнителю (Ctrl+F)…");
    m_search->setClearButtonEnabled(true);

    m_genreFilter = new QComboBox(central);
    m_genreFilter->addItem("Все жанры", QString());
    m_genreFilter->addItems({
        "Rock", "Pop", "Jazz", "Classical", "Electronic",
        "Hip-Hop", "Metal", "Folk", "Other"
        });

    searchRow->addWidget(m_search, 1);
    searchRow->addWidget(m_genreFilter);
    root->addLayout(searchRow);

    // Модель и таблица
    m_model = new TrackModel(this);

    m_view = new QTableView(central);
    m_view->setModel(m_model);
    m_view->setItemDelegate(new TrackDelegate(m_view));   // ЛР5: делегат
    m_view->setSelectionBehavior(QAbstractItemView::SelectRows);
    m_view->setSelectionMode(QAbstractItemView::SingleSelection);
    m_view->setEditTriggers(QAbstractItemView::DoubleClicked | QAbstractItemView::EditKeyPressed);
    m_view->setSortingEnabled(true);
    m_view->horizontalHeader()->setStretchLastSection(true);
    m_view->verticalHeader()->setVisible(false);
    m_view->setAlternatingRowColors(true);
    m_view->setColumnHidden(0, true);   // скрыть ID
    root->addWidget(m_view, 1);

    // Прогресс-бар для фонового импорта (ЛР15)
    m_progress = new QProgressBar(central);
    m_progress->setVisible(false);
    root->addWidget(m_progress);

    // Статистика (ЛР6: QPainter)
    m_stats = new StatsWidget(central);
    m_stats->setMaximumHeight(180);
    root->addWidget(m_stats);

    // Статус-бар
    m_statusLabel = new QLabel(this);
    statusBar()->addPermanentWidget(m_statusLabel);

    setCentralWidget(central);

    // Сигналы фильтрации
    connect(m_search, &QLineEdit::textChanged, this, &MainWindow::onApplyFilter);
    connect(m_genreFilter, QOverload<int>::of(&QComboBox::currentIndexChanged),
        this, &MainWindow::onApplyFilter);
}

void MainWindow::setupMenus()
{
    // Файл
    auto* fileMenu = menuBar()->addMenu("&Файл");
    m_actExportJson = fileMenu->addAction("Экспорт в JSON…", this, &MainWindow::onExportJson);
    m_actExportJson->setShortcut(QKeySequence::Save);
    m_actImportJson = fileMenu->addAction("Импорт из JSON…", this, &MainWindow::onImportJson);
    m_actExportXml = fileMenu->addAction("Экспорт в XML…", this, &MainWindow::onExportXml);
    m_actImportAsync = fileMenu->addAction("Фоновый импорт JSON…", this, &MainWindow::onImportAsync);
    fileMenu->addSeparator();
    fileMenu->addAction("Выход", QKeySequence::Quit, this, &QWidget::close);

    // Правка
    auto* editMenu = menuBar()->addMenu("&Правка");
    m_actAdd = editMenu->addAction("Добавить трек…", this, &MainWindow::onAdd);
    m_actAdd->setShortcut(QKeySequence::New);
    m_actEdit = editMenu->addAction("Редактировать…", this, &MainWindow::onEdit);
    m_actDelete = editMenu->addAction("Удалить", this, &MainWindow::onDelete);
    m_actDelete->setShortcut(QKeySequence::Delete);
    editMenu->addSeparator();
    auto* actSearch = editMenu->addAction("Поиск (Ctrl+F)", QKeySequence::Find, this, &MainWindow::onFocusSearch);

    // Вид
    auto* viewMenu = menuBar()->addMenu("&Вид");
    m_actTheme = viewMenu->addAction("Тёмная тема", this, &MainWindow::onToggleTheme);

    // Сеть
    auto* netMenu = menuBar()->addMenu("&Сеть");
    m_actFetchArtist = netMenu->addAction("Запросить инфо об исполнителе (API)…", this, &MainWindow::onFetchArtist);
    m_actSendUdp = netMenu->addAction("Отправить трек по UDP…", this, &MainWindow::onSendUdp);

    // Справка
    auto* helpMenu = menuBar()->addMenu("&Справка");
    m_actAbout = helpMenu->addAction("О программе…", this, &MainWindow::onAbout);
}

void MainWindow::setupToolbar()
{
    auto* tb = addToolBar("Основная");
    tb->setMovable(false);
    tb->addAction(m_actAdd);
    tb->addAction(m_actEdit);
    tb->addAction(m_actDelete);
    tb->addSeparator();
    tb->addAction(m_actExportJson);
    tb->addAction(m_actImportJson);
    tb->addSeparator();
    tb->addAction(m_actTheme);
    tb->addSeparator();
    tb->addAction(m_actFetchArtist);
    tb->addAction(m_actSendUdp);
}

void MainWindow::setupTray()
{
    Platform::initTray(this);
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
    m_model->setData(m_model->index(row, 6), dlg.rating());

    if (!m_model->submitAll()) {
        QMessageBox::warning(this, "Ошибка БД", m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    qInfo() << "[CRUD] добавлен трек:" << dlg.title() << "—" << dlg.artist();
    refreshStatus();
    refreshStats();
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
        rec.value("year").toInt(), rec.value("rating").toInt());

    if (dlg.exec() != QDialog::Accepted) return;

    m_model->setData(m_model->index(row, 1), dlg.title());
    m_model->setData(m_model->index(row, 2), dlg.artist());
    m_model->setData(m_model->index(row, 3), dlg.album());
    m_model->setData(m_model->index(row, 4), dlg.genre());
    m_model->setData(m_model->index(row, 5), dlg.year());
    m_model->setData(m_model->index(row, 6), dlg.rating());

    if (!m_model->submitAll()) {
        QMessageBox::warning(this, "Ошибка БД", m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    qInfo() << "[CRUD] отредактирован:" << dlg.title();
    refreshStatus();
    refreshStats();
}

void MainWindow::onDelete()
{
    const QModelIndex idx = m_view->currentIndex();
    if (!idx.isValid()) return;

    const QString name = m_model->record(idx.row()).value("title").toString();
    if (QMessageBox::question(this, "Удаление",
        "Удалить трек «" + name + "»?") != QMessageBox::Yes) return;

    m_model->removeRow(idx.row());
    if (!m_model->submitAll()) {
        QMessageBox::warning(this, "Ошибка БД", m_model->lastError().text());
        m_model->revertAll();
        return;
    }
    qInfo() << "[CRUD] удален:" << name;
    refreshStatus();
    refreshStats();
}

void MainWindow::onExportJson()
{
    const QString path = QFileDialog::getSaveFileName(
        this, "Экспорт в JSON", "music-collection.json", "JSON (*.json)");
    if (path.isEmpty()) return;

    if (Exporter::toJson(m_model, path)) {
        statusBar()->showMessage("Экспортировано: " + path, 3000);
        qInfo() << "[EXPORT] JSON:" << path;
    }
    else {
        QMessageBox::warning(this, "Ошибка", "Не удалось записать файл.");
    }
}

void MainWindow::onImportJson()
{
    const QString path = QFileDialog::getOpenFileName(
        this, "Импорт из JSON", "", "JSON (*.json)");
    if (path.isEmpty()) return;

    if (Exporter::fromJson(path, m_model)) {
        statusBar()->showMessage("Импортировано: " + path, 3000);
        qInfo() << "[IMPORT] JSON:" << path;
        refreshStatus();
        refreshStats();
    }
    else {
        QMessageBox::warning(this, "Ошибка", "Не удалось прочитать файл.");
    }
}

void MainWindow::onExportXml()
{
    const QString path = QFileDialog::getSaveFileName(
        this, "Экспорт в XML", "music-collection.xml", "XML (*.xml)");
    if (path.isEmpty()) return;

    if (Exporter::toXml(m_model, path)) {
        statusBar()->showMessage("Экспортировано в XML: " + path, 3000);
        qInfo() << "[EXPORT] XML:" << path;
    }
    else {
        QMessageBox::warning(this, "Ошибка", "Не удалось записать XML.");
    }
}

void MainWindow::onImportAsync()
{
    const QString path = QFileDialog::getOpenFileName(
        this, "Фоновый импорт JSON", "", "JSON (*.json)");
    if (path.isEmpty()) return;

    // ЛР15: QThread + moveToThread
    m_progress->setVisible(true);
    m_progress->setValue(0);

    m_importThread = new QThread(this);
    auto* worker = new ImportWorker(m_model, path);
    worker->moveToThread(m_importThread);

    connect(m_importThread, &QThread::started, worker, &ImportWorker::process);
    connect(worker, &ImportWorker::progress, m_progress, &QProgressBar::setValue);
    connect(worker, &ImportWorker::finished, this, [this](int count) {
        m_progress->setVisible(false);
        refreshStatus();
        refreshStats();
        statusBar()->showMessage(QString("Импортировано: %1").arg(count), 3000);
        qInfo() << "[IMPORT-ASYNC] импортировано:" << count;
        });
    connect(worker, &ImportWorker::errorOccurred, this, [this](const QString& e) {
        QMessageBox::warning(this, "Ошибка импорта", e);
        });
    connect(worker, &ImportWorker::finished, m_importThread, &QThread::quit);
    connect(worker, &ImportWorker::finished, worker, &QObject::deleteLater);
    connect(m_importThread, &QThread::finished, m_importThread, &QObject::deleteLater);

    m_importThread->start();
}

void MainWindow::onApplyFilter()
{
    QStringList conditions;

    const QString search = m_search->text().trimmed();
    if (!search.isEmpty()) {
        QString esc = search;
        esc.replace("'", "''");
        conditions << QString("(title LIKE '%%1%' OR artist LIKE '%%1%')").arg(esc);
    }

    const QString genre = m_genreFilter->currentData().toString();
    if (!genre.isEmpty()) {
        QString esc = genre;
        esc.replace("'", "''");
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
    saveSettings();
}

void MainWindow::applyTheme(bool dark)
{
    if (dark) {
        qApp->setStyleSheet(
            "QMainWindow, QWidget { background:#1e1e1e; color:#e0e0e0; }"
            "QTableView { background:#252526; alternate-background-color:#2d2d30;"
            " gridline-color:#3e3e42; selection-background-color:#094771; }"
            "QLineEdit, QComboBox, QSpinBox { background:#2d2d30;"
            " border:1px solid #3e3e42; padding:3px; color:#e0e0e0; }"
            "QToolBar { background:#2d2d30; }"
            "QStatusBar { background:#007acc; color:white; }"
            "QMenuBar { background:#2d2d30; color:#e0e0e0; }"
            "QMenu { background:#2d2d30; color:#e0e0e0; }"
            "QPushButton { background:#3e3e42; color:#e0e0e0; padding:5px; }"
        );
    }
    else {
        qApp->setStyleSheet(QString());
    }
}

void MainWindow::onAutoSave()
{
    // ЛР3: автосохранение по таймеру
    if (m_model && m_model->rowCount() > 0) {
        const QString path = QStandardPaths::writableLocation(
            QStandardPaths::AppDataLocation) + "/autosave.json";
        if (Exporter::toJson(m_model, path)) {
            qDebug() << "[AUTOSAVE] сохранено:" << path;
        }
    }
}

void MainWindow::onFetchArtist()
{
    const QModelIndex idx = m_view->currentIndex();
    if (!idx.isValid()) {
        QMessageBox::information(this, "API", "Выберите трек.");
        return;
    }
    const QString artist = m_model->record(idx.row()).value("artist").toString();
    if (artist.isEmpty()) {
        QMessageBox::information(this, "API", "У трека не указан исполнитель.");
        return;
    }
    statusBar()->showMessage("Запрос к API: " + artist + "…");
    m_api->fetchArtistInfo(artist);
}

void MainWindow::onSendUdp()
{
    const QModelIndex idx = m_view->currentIndex();
    if (!idx.isValid()) {
        QMessageBox::information(this, "UDP", "Выберите трек.");
        return;
    }
    const QSqlRecord rec = m_model->record(idx.row());
    const QString msg = QString("%1 — %2").arg(
        rec.value("artist").toString(), rec.value("title").toString());
    m_udp->sendBroadcast(msg);
    statusBar()->showMessage("Отправлено по UDP: " + msg, 3000);
    qInfo() << "[UDP] broadcast:" << msg;
}

void MainWindow::refreshStats()
{
    // ЛР6: подсчёт по жанрам для круговой диаграммы
    QMap<QString, int> byGenre;
    for (int r = 0; r < m_model->rowCount(); ++r) {
        const QString genre = m_model->record(r).value("genre").toString();
        if (!genre.isEmpty()) byGenre[genre]++;
    }
    if (m_stats) m_stats->setData(byGenre);
}

void MainWindow::refreshStatus()
{
    const int n = m_model->rowCount();
    m_statusLabel->setText(QString("Треков: %1").arg(n));
}

void MainWindow::loadSettings()
{
    // ЛР14: QSettings
    QSettings s;
    m_darkTheme = s.value("theme/dark", false).toBool();
    applyTheme(m_darkTheme);
    m_actTheme->setText(m_darkTheme ? "Светлая тема" : "Тёмная тема");
    const QByteArray geo = s.value("window/geometry").toByteArray();
    if (!geo.isEmpty()) restoreGeometry(geo);
}

void MainWindow::saveSettings()
{
    QSettings s;
    s.setValue("theme/dark", m_darkTheme);
    s.setValue("window/geometry", saveGeometry());
}

void MainWindow::onFocusSearch()
{
    m_search->setFocus();
    m_search->selectAll();
}

void MainWindow::onAbout()
{
    QMessageBox::about(this, "О программе",
        QString("<b>Музыкальная коллекция</b> v1.0<br>"
            "Сквозной проект. Вариант 13.<br>"
            "Платформа: %1<br>"
            "Технологии: Qt Widgets, SQLite, JSON/XML, QThread, UDP, HTTP.")
        .arg(Platform::platformName()));
}