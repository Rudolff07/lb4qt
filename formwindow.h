#pragma once
#include "adaptivefield.h"
#include <QCheckBox>
#include <QComboBox>
#include <QFormLayout>
#include <QBoxLayout>

class FormWindow : public QWidget {
    Q_OBJECT
public:
    FormWindow();
private slots:
    void density(int margin, int gap);
    void toggleAge();
    void toggleDescription();
    void dump(bool sizes);
private:
    void resizeEvent(QResizeEvent *) override;
    QVBoxLayout *root = new QVBoxLayout(this);
    QFormLayout *form = new QFormLayout;
    QHBoxLayout *ageRow = new QHBoxLayout;
    AdaptiveLineEdit *name = new AdaptiveLineEdit("Имя");
    AdaptiveLineEdit *email = new AdaptiveLineEdit("Email");
    AdaptiveLineEdit *age = new AdaptiveLineEdit("Возраст");
    AdaptiveTextEdit *description = new AdaptiveTextEdit;
    QComboBox *country = new QComboBox;
    QCheckBox *agree = new QCheckBox("Я согласен с условиями");
};
