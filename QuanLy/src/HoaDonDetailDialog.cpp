#include <QVBoxLayout>

#include "HoaDonDetailDialog.h"

HoaDonDetailDialog::HoaDonDetailDialog(QL_DSHoaDon* qlHoaDon, const QString& title, QWidget *parent)
    : QDialog(parent), hoaDonPage(nullptr)
{
    setupUI(qlHoaDon, title);
}

void HoaDonDetailDialog::setupUI(QL_DSHoaDon* qlHoaDon, const QString& title)
{
    setWindowTitle(title);
    setMinimumSize(1100, 650);

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(10);

    // Tạo HoaDonPage
    hoaDonPage = new HoaDonPage(qlHoaDon, this);
    hoaDonPage->setReadOnlyMode(true);

    // Tìm và ẩn nút "Quay về" trong HoaDonPage
    QList<QPushButton*> buttons = hoaDonPage->findChildren<QPushButton*>();
    for (QPushButton* btn : buttons) {
        if (btn->text() == "Quay về") {
            btn->setVisible(false);
            break;
        }
    }

    mainLayout->addWidget(hoaDonPage);

    // Thêm nút đóng ở cuối
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    QPushButton *closeBtn = new QPushButton("Đóng");
    closeBtn->setFixedSize(120, 45);
    closeBtn->setStyleSheet(R"(
        QPushButton {
            background-color: #dc3545;
            color: white;
            border: none;
            border-radius: 22px;
            font-size: 15px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #c82333;
        }
        QPushButton:pressed {
            background-color: #bd2130;
        }
    )");
    closeBtn->setCursor(Qt::PointingHandCursor);

    connect(closeBtn, &QPushButton::clicked, this, &QDialog::accept);

    buttonLayout->addStretch();
    buttonLayout->addWidget(closeBtn);
    buttonLayout->addStretch();

    mainLayout->addLayout(buttonLayout);

    setLayout(mainLayout);
}
