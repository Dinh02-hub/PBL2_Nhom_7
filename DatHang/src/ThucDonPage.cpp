#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QPushButton>
#include <QIcon>
#include <QSpacerItem>
#include <QLabel>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QAbstractAnimation>
#include <QMessageBox>
#include <QDebug>

#include "mainwindow.h"
#include "ThucDonPage.h"
#include "DanhMucWidget.h"
#include "DataLoader.h"

ThucDonPage::ThucDonPage(QWidget *parent) : QWidget(parent), mainWindow(nullptr) {
    this->setStyleSheet("ThucDonPage { background-color: white; }");
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(15);

    // --- Thanh menu trên cùng ---
    mainLayout->addWidget(createMenuBar());

    // --- Danh mục món ăn ---
    danhMucWidget = new DanhMucWidget(this);
    danhMucWidget->taiMonAnTuCSV(DataLoader::getCorrectDataPathQ(QString("monan.csv")));
    connect(danhMucWidget, &DanhMucWidget::themMonAn, this, &ThucDonPage::xuLyThemMonAn);

    mainLayout->addWidget(danhMucWidget, 1);
}

QWidget *ThucDonPage::createMenuBar() {
    QWidget *menuBar = new QWidget(this);
    QHBoxLayout *menuLayout = new QHBoxLayout(menuBar);
    menuLayout->setContentsMargins(10, 0, 10, 0);
    menuLayout->setSpacing(30);

    menuBar->setStyleSheet(R"(
        background-color: #009966;
        min-height: 60px;
    )");

    // --- Thêm icon bên trái (logo/menu icon) ---
    QLabel *menuIcon = new QLabel(this);
    QPixmap iconPixmap(":/icons/galery/24x24@2/i_rest.png");
    iconPixmap = iconPixmap.scaled(32, 32, Qt::KeepAspectRatio, Qt::SmoothTransformation);
    menuIcon->setPixmap(iconPixmap);
    menuIcon->setAlignment(Qt::AlignCenter);

    menuLayout->addWidget(menuIcon);

    auto makeButton = [&](const QString &text) {
        QPushButton *btn = new QPushButton(text, this);
        btn->setStyleSheet(R"(
            QPushButton {
                color: white;
                background: transparent;
                border: none;
                font-size: 20px;
                font-weight: bold;
            }
            QPushButton:hover { text-decoration: underline; }
        )");
        return btn;
    };

    QPushButton *btnThucDon = makeButton("THỰC ĐƠN");
    QPushButton *btnHoaDon = makeButton("HÓA ĐƠN");
    QPushButton *btnChotCa  = makeButton("CHỐT CA");
    btnGioHang = makeButton("GIỎ HÀNG");
    btnGioHang->setIcon(QIcon(":/icons/galery/24x24@2/shopping_cart_2.png"));
    btnGioHang->setIconSize(QSize(36, 36));
        btnGioHang->setCursor(Qt::PointingHandCursor);

    menuLayout->addWidget(btnThucDon);
    menuLayout->addWidget(btnHoaDon);
    menuLayout->addWidget(btnChotCa);
    menuLayout->addSpacerItem(new QSpacerItem(40, 20, QSizePolicy::Expanding, QSizePolicy::Minimum));
    menuLayout->addWidget(btnGioHang);

    connect(btnThucDon, &QPushButton::clicked, this, &ThucDonPage::quayVeThucDon);
    connect(btnHoaDon, &QPushButton::clicked, this, &ThucDonPage::chuyenTrangHoaDon);
    connect(btnChotCa,  &QPushButton::clicked, this, &ThucDonPage::chuyenTrangChotCa);
    connect(btnGioHang, &QPushButton::clicked, this, &ThucDonPage::chuyenTrangGioHang);

    return menuBar;
}

void ThucDonPage::xuLyThemMonAn(const MonAn& monAn)
{
    if (!mainWindow) {
        qDebug() << "ThucDonPage: LOI - MainWindow is null!";
        return;
    }

    HoaDon* hd = mainWindow->getHoaDonHienTai();

    if (!hd) {
        qDebug() << "ThucDonPage: LOI - HoaDon is null!";
        return;
    }

    hd->themMonVoiSoLuong(monAn, 1);
    capNhatIconGioHang();

    qDebug() << "Da them vao gio hang:" << QString::fromStdString(monAn.get_TenMon());
}

void ThucDonPage::capNhatIconGioHang() {
    HoaDon *p = mainWindow->getHoaDonHienTai();
    if (!p) return;
    auto ds = p->get_DSMonDaChon();

    int tongMon = 0;

    // Đếm tổng số món
    for (auto it = ds.begin(); it != ds.end(); ++it)
        tongMon += it->second.soLuong;

    if (tongMon > 0) {
        btnGioHang->setIcon(QIcon(":/icons/galery/24x24@2/shopping_cart_1.png"));
        btnGioHang->setText(QString("GIỎ HÀNG (%1)").arg(tongMon));

        btnGioHang->setStyleSheet(R"(
            QPushButton {
                color: #febebe;
                background: transparent;
                border: none;
                font-size: 20px;
                font-weight: bold;
                padding-left: 5px;
            }
            QPushButton:hover {
                text-decoration: underline;
                color: #fff694;
            }
        )");

    } else {
        btnGioHang->setIcon(QIcon(":/icons/galery/24x24@2/shopping_cart_2.png"));
        btnGioHang->setText("GIỎ HÀNG");
        btnGioHang->setStyleSheet(R"(
            QPushButton {
                color: white;
                background: transparent;
                border: none;
                font-size: 20px;
                font-weight: bold;
                padding-left: 5px;
            }
            QPushButton:hover {
                text-decoration: underline;
                color: #E0E0E0;
            }
        )");
    }

    btnGioHang->setIconSize(QSize(36, 36));
    btnGioHang->setCursor(Qt::PointingHandCursor);
}

