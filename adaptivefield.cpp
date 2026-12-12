#include "adaptivefield.h"
#include <QDebug>
#include <QResizeEvent>

AdaptiveLineEdit::AdaptiveLineEdit(const QString &name)
{
    setObjectName(name);
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Fixed);
    qDebug().noquote() << "[CREATE]" << name;
}

void AdaptiveLineEdit::resizeEvent(QResizeEvent *event)
{
    QLineEdit::resizeEvent(event);
    qDebug().noquote() << "[RESIZE]" << objectName() << event->size();
}

AdaptiveTextEdit::AdaptiveTextEdit()
{
    setObjectName("Описание");
    setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    qDebug() << "[CREATE] Описание";
}

void AdaptiveTextEdit::resizeEvent(QResizeEvent *event)
{
    QPlainTextEdit::resizeEvent(event);
    qDebug().noquote() << "[RESIZE]" << objectName() << size();
}
