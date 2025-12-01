#include "HoaDonDialog.h"
#include <QMessageBox>
#include <QDebug>
#include <QLocale>
#include <QHeaderView>
#include <QTableWidgetItem>
#include <QBrush>
#include <QFont>

HoaDonDialog::HoaDonDialog(const HoaDon& hoaDon, QWidget *parent)
    : QDialog(parent)
{
    setWindowTitle("Chi tiết hóa đơn");
    setMinimumSize(640, 480);
    setupUI(hoaDon);
}

void HoaDonDialog::setupUI(const HoaDon& hoaDon)
{
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    QLocale locale(QLocale::Vietnamese);

    // ===== MÃ HÓA ĐƠN  =====
    QLabel *maHDLabel = new QLabel(QString("Mã hóa đơn: %1")
                                       .arg(QString::fromStdString(hoaDon.get_MaHD())));
    maHDLabel->setStyleSheet("font-weight: bold; font-size: 18px; color: #000080; text-decoration: underline;");
    mainLayout->addWidget(maHDLabel, 0, Qt::AlignLeft);

    // ===== BẢNG CHI TIẾT MÓN =====
    QTableWidget *table = new QTableWidget(this);
    table->setStyleSheet(R"(
        QTableWidget {
            background-color: #ffffff;
            gridline-color: transparent;
        }
        QHeaderView::section {
            background-color: #f2f2f2;
            font-weight: bold;
            border: none;
            border-bottom: 1px solid #d0d0d0;
            padding: 6px;
        }
        QTableWidget::item {
            border-bottom: 1px solid #eeeeee;
            padding: 4px;
        }
    )");
    table->setColumnCount(4);
    QStringList headers = {"Mã món", "Tên món", "Số lượng", "Thành tiền"};
    table->setHorizontalHeaderLabels(headers);
    table->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    table->setEditTriggers(QAbstractItemView::NoEditTriggers);
    table->setSelectionBehavior(QAbstractItemView::SelectRows);
    table->setAlternatingRowColors(false);
    table->setAlternatingRowColors(true);
    table->verticalHeader()->setVisible(false);

    // Lấy dữ liệu từ HashTable<string, ChiTietHoaDon>
    const auto &ds = hoaDon.get_DSMonDaChon();

    long long tong = 0;
    int row = 0;

    // Duyệt tất cả phần tử trong HashTable
    for (auto it = ds.begin(); it != ds.end(); ++it) {
        const string &maMon = it->first;
        const ChiTietHoaDon &ct = it->second;

        // Lấy thông tin món ăn
        const MonAn &mon = ct.monAn;
        int soLuong = ct.soLuong;

        QString tenMonStr = QString::fromStdString(mon.get_TenMon());
        long long donGia = static_cast<long long>(mon.get_GiaMon());
        long long thanhTien = donGia * soLuong;
        tong += thanhTien;

        table->insertRow(row);
        table->setItem(row, 0, new QTableWidgetItem(QString::fromStdString(maMon)));
        table->setItem(row, 1, new QTableWidgetItem(tenMonStr));
        table->setItem(row, 2, new QTableWidgetItem(QString::number(soLuong)));
        table->setItem(row, 3, new QTableWidgetItem(locale.toString(thanhTien) + " đ"));
        row++;
    }

    // ===== DÒNG TỔNG TIỀN =====
    table->insertRow(row);
    QTableWidgetItem *labelItem = new QTableWidgetItem("TỔNG TIỀN:");
    labelItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    labelItem->setFlags(Qt::ItemIsEnabled);
    table->setItem(row, 2, labelItem);

    QTableWidgetItem *totalItem = new QTableWidgetItem(locale.toString(hoaDon.tinhTongTienSauGiam()) + " Đ");
    totalItem->setTextAlignment(Qt::AlignCenter);
    totalItem->setFlags(Qt::ItemIsEnabled);
    totalItem->setForeground(QBrush(QColor(0, 127, 0)));
    totalItem->setFont(QFont("", 10, QFont::Bold));
    table->setItem(row, 3, totalItem);

    // Làm nổi bật dòng tổng
    for (int c = 0; c < table->columnCount(); ++c) {
        if (!table->item(row, c)) {
            table->setItem(row, c, new QTableWidgetItem(""));
            table->item(row, c)->setFlags(Qt::ItemIsEnabled);
        }
        table->item(row, c)->setBackground(QColor(QColor(245, 245, 245)));
    }

    // ===== NÚT ĐÓNG =====
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    QPushButton *closeBtn = new QPushButton("Đóng");
    closeBtn->setStyleSheet(R"(
        QPushButton {
            background-color: white;
            color: black;
            border: 1px solid #CCCCCC;
            border-radius: 25px;
            padding: 6px 12px;
            font-weight: bold;
            text-size: 20px;
        }
        QPushButton:hover {
            background-color: #DDDDDD;
        }
        QPushButton:pressed {
            background-color: #DDDDDD;
        }
    )");
    closeBtn->setFixedSize(140, 50);
    connect(closeBtn, &QPushButton::clicked, this, &HoaDonDialog::accept);
    buttonLayout->addStretch();
    buttonLayout->addWidget(closeBtn);

    mainLayout->addWidget(table);
    mainLayout->addLayout(buttonLayout);
}
