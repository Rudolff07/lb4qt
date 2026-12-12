#include "formwindow.h"
#include <QDebug>
#include <QIntValidator>
#include <QLabel>
#include <QPushButton>
#include <QResizeEvent>

FormWindow::FormWindow()
{
    setWindowTitle("Адаптивная анкета");
    resize(700, 540);
    setStyleSheet(R"(
        QWidget {background:#f3f6fa;color:#172e47;font-size:14px;}
        QLineEdit,QPlainTextEdit,QComboBox {background:white;padding:6px;border:1px solid #becddd;border-radius:4px;}
        QPushButton {padding:8px;background:#dce7f1;border-radius:5px;}
        QPushButton:hover {background:#cadbe9;}
        QPushButton:checked,QPushButton#ok {background:#076c65;color:white;}
    )");
    auto heading = new QLabel("Анкета участника");
    heading->setStyleSheet("font-size:22px;font-weight:bold");
    root->addWidget(heading);
    root->addLayout(form);
    form->setContentsMargins(0,0,0,0);
    form->setFieldGrowthPolicy(QFormLayout::ExpandingFieldsGrow);
    form->setFormAlignment(Qt::AlignTop);
    name->setPlaceholderText("Иван Иванов");
    email->setPlaceholderText("ivan@example.com");
    age->setValidator(new QIntValidator(0,130,age));
    age->setPlaceholderText("лет");
    age->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    ageRow->setContentsMargins(0,0,0,0);
    ageRow->addWidget(age);
    ageRow->addStretch(1);
    country->setObjectName("Страна");
    country->addItems({"Россия","Беларусь","Казахстан","Другая"});
    country->setSizePolicy(QSizePolicy::Expanding,QSizePolicy::Fixed);
    description->setPlaceholderText("Расскажите о себе…");
    agree->setObjectName("Согласие");
    agree->setSizePolicy(QSizePolicy::Fixed,QSizePolicy::Fixed);
    qDebug() << "[CREATE] Страна, Согласие";
    form->addRow("&Имя",name);
    form->addRow("&Email",email);
    form->addRow("Возраст",ageRow);
    form->addRow("&Страна",country);
    form->addRow("&Описание",description);
    form->addRow("",agree);

    // Два ряда оставляют кнопки доступными в узком окне.
    auto modes = new QGridLayout;
    root->addLayout(modes);
    modes->setColumnStretch(3,1);
    auto button = [this,modes](int i, const QString &text, auto callback) {
        auto b = new QPushButton(text);
        if (i==2 || i==3) b->setCheckable(true);
        modes->addWidget(b,i/3,i%3);
        connect(b,&QPushButton::clicked,this,callback);
    };
    button(0,"Компактный",[this]{ density(8,4); });
    button(1,"Развёрнутый",[this]{ density(24,12); });
    button(2,"Описание: фиксировать",&FormWindow::toggleDescription);
    button(3,"Возраст: растянуть",&FormWindow::toggleAge);
    button(4,"Дамп политик",[this]{ dump(false); });
    button(5,"Дамп размеров",[this]{ dump(true); });
    auto actions = new QHBoxLayout;
    actions->addStretch();
    auto ok = new QPushButton("ОК");
    ok->setObjectName("ok");
    ok->setDefault(true);
    auto cancel = new QPushButton("Отмена");
    actions->addWidget(ok);
    actions->addSpacing(6);
    actions->addWidget(cancel);
    root->addLayout(actions);
    connect(ok,&QPushButton::clicked,this,[this] {
        if (!age->text().isEmpty() && !age->hasAcceptableInput()) {
            age->setFocus();
            age->selectAll();
            qDebug() << "[ACTION] Допустимый возраст 0–130";
            return;
        }
        qDebug() << "[ACTION] ОК" << name->text() << email->text()
                 << age->text() << country->currentText() << agree->isChecked();
        close();
    });
    connect(cancel,&QPushButton::clicked,this,[this]{ qDebug()<<"[ACTION] Отмена"; close(); });
    density(16,8);
    qDebug() << "[INIT] Анкета";
}

void FormWindow::density(int margin,int gap)
{
    root->setContentsMargins(margin,margin,margin,margin);
    root->setSpacing(gap);
    form->setSpacing(gap);
    qDebug() << "[MARGIN]" << margin << "spacing" << gap;
}

void FormWindow::toggleAge()
{
    bool grow = age->sizePolicy().horizontalPolicy()==QSizePolicy::Fixed;
    age->setSizePolicy(grow ? QSizePolicy::Expanding : QSizePolicy::Fixed,QSizePolicy::Fixed);
    // В свободном режиме вес передаётся от пружины полю.
    ageRow->setStretch(0,grow ? 1 : 0);
    ageRow->setStretch(1,grow ? 0 : 1);
    age->updateGeometry();
    qDebug() << "[TOGGLE] Возраст" << age->sizePolicy().horizontalPolicy();
}

void FormWindow::toggleDescription()
{
    bool fixed = description->sizePolicy().verticalPolicy()==QSizePolicy::Expanding;
    description->setSizePolicy(QSizePolicy::Expanding,fixed ? QSizePolicy::Fixed : QSizePolicy::Expanding);
    description->updateGeometry();
    qDebug() << "[TOGGLE] Описание" << description->sizePolicy().verticalPolicy();
}

void FormWindow::dump(bool sizes)
{
    const QList<QWidget*> fields{name,email,age,country,description,agree};
    for (auto w : fields) {
        if (sizes)
            qDebug().noquote() << "[SIZE]" << w->objectName() << "cur" << w->size()
                               << "hint" << w->sizeHint() << "minHint" << w->minimumSizeHint();
        else
            qDebug().noquote() << "[POLICY]" << w->objectName()
                               << w->sizePolicy().horizontalPolicy() << w->sizePolicy().verticalPolicy();
    }
}

void FormWindow::resizeEvent(QResizeEvent *e)
{
    QWidget::resizeEvent(e);
    qDebug()<<"[RESIZE] окно" << e->size();
}
