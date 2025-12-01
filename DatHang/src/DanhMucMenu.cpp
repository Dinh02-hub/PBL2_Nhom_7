#include "DanhMucMenu.h"

DanhMucMenu::DanhMucMenu(QWidget *parent)
    : QWidget(parent)
{
    auto *layout = new QHBoxLayout(this);
    layout->setSpacing(10);
    layout->setContentsMargins(10, 5, 10, 5);
    setStyleSheet(R"(
        QPushButton {
            background-color: #ffffff;
            color: #BBBBBB;
            border: none;
            padding: 6px 14px;
            font-weight: 600;
            font-size: 20px;
        }
        QPushButton:hover {
            background-color: #f0f0f0;
            text-decoration-color: #DD0000;
            text-decoration: underline;
        }
        QPushButton:checked {
            color: #000000;
            border: none;
            text-decoration-color: #DD0000;
            text-decoration: underline;
        }
    )");
}

void DanhMucMenu::setDanhMucList(const QStringList &danhMuc)
{
    QLayout *layout = this->layout();
    qDeleteAll(buttons);
    buttons.clear();

    int index = 0;
    for (const QString &ten : danhMuc) {
        QPushButton *btn = new QPushButton(ten);
        btn->setCheckable(true);
        connect(btn, &QPushButton::clicked, this, &DanhMucMenu::onButtonClicked);
        layout->addWidget(btn);
        buttons.append(btn);
        index++;
    }

    if (!buttons.isEmpty())
        buttons[0]->setChecked(true); // Trang đầu tiên
}

void DanhMucMenu::onButtonClicked()
{
    for (int i = 0; i < buttons.size(); ++i) {
        bool checked = (buttons[i] == sender());
        buttons[i]->setChecked(checked);
        if (checked)
            emit danhMucDuocChon(i);
    }
}
