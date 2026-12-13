// trackdialog.cpp
#include "trackdialog.h"
#include "digitfilter.h"
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QLabel>
#include <QRegularExpressionValidator>
#include <QMessageBox>

TrackDialog::TrackDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle("Трек");
    setModal(true);
    resize(420, 340);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(16, 16, 16, 16);
    root->setSpacing(10);
    root->addWidget(new QLabel("<b>Данные трека</b>", this));

    m_title = new QLineEdit(this);
    m_artist = new QLineEdit(this);
    m_album = new QLineEdit(this);
    m_genre = new QComboBox(this);
    m_genre->addItems({ "Rock","Pop","Jazz","Classical","Electronic","Hip-Hop","Metal","Folk","Other" });
    m_genre->setEditable(true);

    m_year = new QSpinBox(this);
    m_year->setRange(1900, 2100);
    m_year->setValue(2024);

    m_rating = new QSpinBox(this);
    m_rating->setRange(0, 5);
    m_rating->setValue(3);
    // ЛР7: только цифры (хотя QSpinBox и так ограничивает, оставляем для демонстрации)
    m_rating->installEventFilter(new DigitFilter(this));

    // ЛР17: валидация длины
    auto* re = new QRegularExpressionValidator(QRegularExpression("^.{1,200}$"), this);
    m_title->setValidator(re);
    m_artist->setValidator(re);
    m_album->setValidator(re);

    auto* form = new QFormLayout();
    form->setContentsMargins(0, 0, 0, 0);
    form->setSpacing(8);
    form->addRow("Название:", m_title);
    form->addRow("Исполнитель:", m_artist);
    form->addRow("Альбом:", m_album);
    form->addRow("Жанр:", m_genre);
    form->addRow("Год:", m_year);
    form->addRow("Рейтинг:", m_rating);
    root->addLayout(form);
    root->addStretch();

    auto* btns = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    btns->button(QDialogButtonBox::Ok)->setText("Сохранить");
    btns->button(QDialogButtonBox::Cancel)->setText("Отмена");
    root->addWidget(btns);
    connect(btns, &QDialogButtonBox::accepted, this, &TrackDialog::validateAndAccept);
    connect(btns, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void TrackDialog::setEditData(const QString& title, const QString& artist,
    const QString& album, const QString& genre, int year, int rating) {
    m_title->setText(title);
    m_artist->setText(artist);
    m_album->setText(album);
    if (!genre.isEmpty()) {
        int idx = m_genre->findText(genre);
        if (idx >= 0) m_genre->setCurrentIndex(idx);
        else m_genre->setCurrentText(genre);
    }
    m_year->setValue(year > 0 ? year : 2024);
    m_rating->setValue(rating);
    setWindowTitle("Редактирование трека");
}

QString TrackDialog::title()  const { return m_title->text().trimmed(); }
QString TrackDialog::artist() const { return m_artist->text().trimmed(); }
QString TrackDialog::album()  const { return m_album->text().trimmed(); }
QString TrackDialog::genre()  const { return m_genre->currentText().trimmed(); }
int TrackDialog::year()   const { return m_year->value(); }
int TrackDialog::rating() const { return m_rating->value(); }

void TrackDialog::validateAndAccept() {
    Q_ASSERT(m_title && m_artist);
    if (title().isEmpty()) {
        QMessageBox::warning(this, "Проверка", "Название трека не может быть пустым.");
        m_title->setFocus();
        return;
    }
    if (artist().isEmpty()) {
        QMessageBox::warning(this, "Проверка", "Исполнитель не может быть пустым.");
        m_artist->setFocus();
        return;
    }
    accept();
}