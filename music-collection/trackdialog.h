#pragma once
#include <QDialog>

class QLineEdit;
class QComboBox;
class QSpinBox;

class TrackDialog : public QDialog {
    Q_OBJECT
public:
    explicit TrackDialog(QWidget* parent = nullptr);

    void setEditData(const QString& title, const QString& artist,
        const QString& album, const QString& genre, int year);

    QString title()  const;
    QString artist() const;
    QString album()  const;
    QString genre()  const;
    int     year()   const;

private slots:
    void validateAndAccept();

private:
    QLineEdit* m_title;
    QLineEdit* m_artist;
    QLineEdit* m_album;
    QComboBox* m_genre;
    QSpinBox* m_year;
};