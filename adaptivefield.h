#pragma once
#include <QLineEdit>
#include <QPlainTextEdit>

class AdaptiveLineEdit : public QLineEdit {
public:
    explicit AdaptiveLineEdit(const QString &name);
protected:
    void resizeEvent(QResizeEvent *event) override;
};

class AdaptiveTextEdit : public QPlainTextEdit {
public:
    AdaptiveTextEdit();
    QSize sizeHint() const override { return {300, 112}; }
protected:
    void resizeEvent(QResizeEvent *event) override;
};
