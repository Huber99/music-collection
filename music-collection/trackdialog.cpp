#include "trackdialog.h"
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QFormLayout>
#include <QVBoxLayout>
#include <QDialogButtonBox>
#include <QPushButton>
#include <QLabel>
#include <QRegularExpression>
#include <QRegularExpressionValidator>
#include <QMessageBox>

TrackDialog::TrackDialog(QWidget* parent) : QDialog(parent) {
    setWindowTitle("Трек");
    setModal(true);
    resize(420, 300);

    auto* root = new QVBoxLayout(this);
    root->setContentsMargins(16, 16, 16, 16);
    root->setSpacing(10);

    root->addWidget(new QLabel("<b>Данные трека</b>", this));

    m_title = new QLineEdit(this);
    m_artist = new QLineEdit(this);
    m_album = new QLineEdit(this);
    m_genre = new QComboBox(this);
    m_genre->addItems({ "Rock", "Pop", "Jazz", "Classical", "Electronic", "Hip-Hop", "Metal", "Folk", "Other" });
    m_genre->setEditable(true);
    m_year = new QSpinBox(this);
    m_year->setRange(1900, 2100);
    m_year->setValue(2024);

    auto* nameRe = new QRegularExpressionValidator(QRegularExpression("^.{1,200}$"), this);
    m_title->setValidator(nameRe);
    m_artist->setValidator(nameRe);
    m_album->setValidator(nameRe);

    m_title->setPlaceholderText("Например: Bohemian Rhapsody");
    m_artist->setPlaceholderText("Например: Queen");
    m_album->setPlaceholderText("Например: A Night at the Opera");

    auto* form = new QFormLayout();
    form->setContentsMargins(0, 0, 0, 0);
    form->setSpacing(8);
    form->addRow("Название:", m_title);
    form->addRow("Исполнитель:", m_artist);
    form->addRow("Альбом:", m_album);
    form->addRow("Жанр:", m_genre);
    form->addRow("Год:", m_year);
    root->addLayout(form);
    root->addStretch();

    auto* buttons = new QDialogButtonBox(QDialogButtonBox::Ok | QDialogButtonBox::Cancel, this);
    buttons->button(QDialogButtonBox::Ok)->setText("Сохранить");
    buttons->button(QDialogButtonBox::Cancel)->setText("Отмена");
    root->addWidget(buttons);

    connect(buttons, &QDialogButtonBox::accepted, this, &TrackDialog::validateAndAccept);
    connect(buttons, &QDialogButtonBox::rejected, this, &QDialog::reject);
}

void TrackDialog::setEditData(const QString& title, const QString& artist, const QString& album, const QString& genre, int year) {
    m_title->setText(title);
    m_artist->setText(artist);
    m_album->setText(album);
    if (!genre.isEmpty()) {
        int idx = m_genre->findText(genre);
        if (idx >= 0) m_genre->setCurrentIndex(idx);
        else m_genre->setCurrentText(genre);
    }
    m_year->setValue(year > 0 ? year : 2024);
    setWindowTitle("Редактирование трека");
}

QString TrackDialog::title()  const { return m_title->text().trimmed(); }
QString TrackDialog::artist() const { return m_artist->text().trimmed(); }
QString TrackDialog::album()  const { return m_album->text().trimmed(); }
QString TrackDialog::genre()  const { return m_genre->currentText().trimmed(); }
int     TrackDialog::year()   const { return m_year->value(); }

void TrackDialog::validateAndAccept() {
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