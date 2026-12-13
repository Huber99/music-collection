// digitfilter.cpp
#include "digitfilter.h"
#include <QKeyEvent>
#include <QLineEdit>

DigitFilter::DigitFilter(QObject* parent) : QObject(parent) {}

bool DigitFilter::eventFilter(QObject* obj, QEvent* ev) {
    if (ev->type() == QEvent::KeyPress) {
        auto* ke = static_cast<QKeyEvent*>(ev);
        const int key = ke->key();
        // Пропускаем служебные клавиши
        if (key == Qt::Key_Backspace || key == Qt::Key_Delete ||
            key == Qt::Key_Left || key == Qt::Key_Right ||
            key == Qt::Key_Tab || key == Qt::Key_Home || key == Qt::Key_End)
            return false;
        // Блокируем всё, кроме цифр
        const QString text = ke->text();
        if (!text.isEmpty() && !text.at(0).isDigit())
            return true;
    }
    return QObject::eventFilter(obj, ev);
}