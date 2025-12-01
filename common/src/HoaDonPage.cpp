#include <QLineEdit>
#include <QHeaderView>
#include <QDebug>
#include <QFrame>
#include <QFile>
#include <QCoreApplication>
#include <QBrush>
#include <QScrollBar>
#include <QPushButton>
#include <QMessageBox>

#include "HoaDonPage.h"

using namespace std;

HoaDonPage::HoaDonPage(QL_DSHoaDon* qlHoaDon, QWidget *parent)
    : QWidget(parent), qlHoaDon(qlHoaDon) {
    setupUI();
    loadHoaDonData();
}

void HoaDonPage::setupUI()
{
    // ĐỔI HEADER: bỏ "Tổng tiền" thay bằng "Mã NV"
    QStringList headers = {"STT", "Mã HĐ", "Thời Gian", "Giảm Giá %", "Tiền Giảm Giá", "Thanh Toán", "Mã NV", "Thao Tác"};

    hoaDonTable = new QTableWidget(this);
    hoaDonTable->setColumnCount(8);
    hoaDonTable->setHorizontalHeaderLabels(headers);
    hoaDonTable->verticalHeader()->setVisible(false);

    customizeScrollBar(hoaDonTable);

    // Cấu hình cột
    hoaDonTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed);
    hoaDonTable->setColumnWidth(0, 50);

    hoaDonTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed);
    hoaDonTable->setColumnWidth(1, 120);

    hoaDonTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch);

    hoaDonTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed);
    hoaDonTable->setColumnWidth(3, 120);

    hoaDonTable->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Fixed);
    hoaDonTable->setColumnWidth(4, 120);

    hoaDonTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed);
    hoaDonTable->setColumnWidth(5, 120);

    hoaDonTable->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Fixed); // Mã NV
    hoaDonTable->setColumnWidth(6, 90);

    hoaDonTable->horizontalHeader()->setSectionResizeMode(6, QHeaderView::Fixed); // Thao tác
    hoaDonTable->setColumnWidth(7, 140);

    // Cấu hình bảng
    hoaDonTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    hoaDonTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    hoaDonTable->setAlternatingRowColors(false);
    hoaDonTable->setShowGrid(false);

    hoaDonTable->setMinimumHeight(400);
    hoaDonTable->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    hoaDonTable->setStyleSheet(R"(
        QTableWidget {
            background-color: white;
            color: black;
            border: none;
        }
        QTableWidget::item {
            border-bottom: 1px solid #dcdcdc;
            padding: 4px;
        }
        QTableWidget::item:selected {
            background-color: #7eb4ff;
            color: black;
        }
        QTableWidget::item:selected:!active {
                background-color: white;
                color: black;
        }
    )");

    hoaDonTable->verticalHeader()->setDefaultSectionSize(50);
    // Style cho header
    hoaDonTable->horizontalHeader()->setStyleSheet(R"(
        QHeaderView::section {
            background-color: rgba(245, 198, 0, 0.5);
            padding: 10px;
            border: none;
            font-size: 15px;
            font-weight: bold;
            color: black;
        }
    )");

    // ====== THÊM NÚT HÓA ĐƠN =======
    QPushButton *backButton = new QPushButton("Quay về");
    backButton->setCursor(Qt::PointingHandCursor);
    backButton->setFixedHeight(60);
    backButton->setFixedWidth(140);
    backButton->setStyleSheet(R"(
        QPushButton {
            background-color: white; color: black; font-size: 18px;
            border: 1px solid #DDDDDD; border-radius: 30px; padding: 8px 16px;
        }
        QPushButton:hover { background-color: #CCCCCC; }
    )");

    connect(backButton, &QPushButton::clicked, this, &HoaDonPage::onBackToMenuClicked);

    // Layout chính
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(4, 4, 6, 4);
    mainLayout->setSpacing(8);

    mainLayout->addWidget(backButton);
    mainLayout->addSpacing(10);
    mainLayout->addWidget(createSearchBar());
    mainLayout->addSpacing(10);
    mainLayout->addWidget(createHeaderWithButtons());
    mainLayout->addSpacing(10);
    mainLayout->addWidget(hoaDonTable, 1);

    setLayout(mainLayout);
}

void HoaDonPage::loadHoaDonData() {
    try {
        // Reset bảng
        hoaDonTable->setRowCount(0);

        // Kiểm tra con trỏ
        if (!qlHoaDon) {
            qDebug() << "Loi: qlHoaDon la nullptr";
            return;
        }

        MyHashTable<string, HoaDon>& dsHoaDon = qlHoaDon->getDSHoaDon();

        int rowIndex = 0;
        for (auto it = dsHoaDon.begin(); it != dsHoaDon.end(); ++it) {
            try {
                const HoaDon& hd = it->second;
                insertHoaDonRow(rowIndex, hd);
                ++rowIndex;
            } catch (const exception& e) {
                qDebug() << "Loi khi them hoa don vao bang (MaHD:" << QString::fromStdString(it->first) << "):" << e.what();
                continue;
            }
        }

        qDebug() << "Load danh sach hoa don thanh cong. Tong so HD:" << rowIndex;

    } catch (const bad_alloc& e) {
        QMessageBox::critical(this, "Lỗi bộ nhớ", "Không đủ bộ nhớ để tải dữ liệu hóa đơn!");
        qDebug() << "bad_alloc trong loadHoaDonData:" << e.what();
    } catch (const exception& e) {
        QMessageBox::critical(this, "Lỗi", QString("Lỗi khi tải dữ liệu: %1").arg(e.what()));
        qDebug() << "Exception trong loadHoaDonData:" << e.what();
    }
}

void HoaDonPage::timKiemHoaDon(const QString &keyword) {
    if (!qlHoaDon) return;

    hoaDonTable->setRowCount(0);
    QString key = keyword.trimmed();
    if (key.isEmpty()) {
        loadHoaDonData();
        qDebug() << "[HoaDonPage] Tu khoa trong -> hien tat ca hoa don";
        return;
    }

    int count = 0;
    HoaDon* hd = qlHoaDon->timHoaDon(key.toStdString());
    if (hd) {
        insertHoaDonRow(0, *hd);
        qDebug() << "[HoaDonPage] Tim thay hoa don ma:" << key;
        return;
    }

    // === 2. TÌM THEO THỜI GIAN TẠO HÓA ĐƠN ===
    auto &ds = qlHoaDon->getDSHoaDon();

    for (auto &it : ds) {
        const HoaDon &hoaDon = it.second;

        QString thoiGian = QString::fromStdString(hoaDon.get_thoiGianTao());

        QString thoiGianRaw = thoiGian;
        thoiGianRaw.remove(':').remove('-').remove(' ');

        QString keyRaw = key;
        keyRaw.remove(':').remove('-').remove(' ');

        bool match = false;

        // 2.1 Kiểm tra theo chuỗi gốc (vd: "11:00" hoặc "11-11")
        if (thoiGian.contains(key, Qt::CaseInsensitive)) {
            match = true;
        }
        // 2.2 Kiểm tra theo dạng raw (vd: "11004611112025")
        else if (thoiGianRaw.contains(keyRaw, Qt::CaseInsensitive)) {
            match = true;
        }

        if (match) {
            insertHoaDonRow(count++, hoaDon);
        }
    }

    if (count == 0)
        qDebug() << "[HoaDonPage] Khong tim thay hoa don voi tu khoa:" << key;
    else
        qDebug() << "[HoaDonPage] Tim thay" << count << "hoa don voi tu khoa:" << key;
}


void HoaDonPage::insertHoaDonRow(int row, const HoaDon& hoaDon)
{
    hoaDonTable->insertRow(row);

    // STT
    QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(row + 1));
    sttItem->setTextAlignment(Qt::AlignCenter);
    hoaDonTable->setItem(row, 0, sttItem);

    // Mã HĐ
    hoaDonTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(hoaDon.get_MaHD())));

    // Thời gian
    hoaDonTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(hoaDon.get_thoiGianTao())));

    // Giảm giá %
    double phanTramGiam = hoaDon.get_PhanTramGiamGia();
    QString phanTramStr;

    if (phanTramGiam > 0) {
        // Hiển thị phần trăm (15%, 99%, v.v.)
        phanTramStr = QString("%1%").arg(phanTramGiam * 100, 0, 'f', 1);

        // Nếu là số nguyên (15.0%) thì hiển thị không có .0
        if (phanTramStr.endsWith(".0%")) {
            phanTramStr = QString("%1%").arg((int)(phanTramGiam * 100));
        }
    } else {
        phanTramStr = "0%";
    }

    QTableWidgetItem *giamGiaItem = new QTableWidgetItem(phanTramStr);
    giamGiaItem->setTextAlignment(Qt::AlignCenter);
    hoaDonTable->setItem(row, 3, giamGiaItem);

    // TIỀN GIẢM GIÁ
    long long tienGiam = hoaDon.tinhTienGiam();
    QLocale locale(QLocale::Vietnamese);
    QString tienGiamStr = locale.toString(tienGiam) + " đ";
    QTableWidgetItem *tienGiamItem = new QTableWidgetItem(tienGiamStr);
    tienGiamItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);

    // Tô màu cho tiền giảm giá (màu xanh lá cho số tiền được giảm)
    if (tienGiam > 0) {
        tienGiamItem->setForeground(QBrush(QColor(0, 128, 0))); // Màu xanh lá đậm
    }

    hoaDonTable->setItem(row, 4, tienGiamItem);

    // Phương thức thanh toán
    QString ptThanhToan;
    switch(hoaDon.get_PhuongThucThanhToan()) {
    case 0: ptThanhToan = "Tiền mặt"; break;
    case 1: ptThanhToan = "Chuyển khoản"; break;
    default: ptThanhToan = "Khác";
    }
    QTableWidgetItem *ptItem = new QTableWidgetItem(ptThanhToan);
    ptItem->setTextAlignment(Qt::AlignCenter);
    hoaDonTable->setItem(row, 5, ptItem);

    QString maNV = "N/A";
    if (qlHoaDon) {
        maNV =  QString::fromStdString(qlHoaDon->getMaNhanVienHienTai());
    }
    QTableWidgetItem *maNVItem = new QTableWidgetItem(maNV);
    maNVItem->setTextAlignment(Qt::AlignCenter);
    hoaDonTable->setItem(row, 6, maNVItem);

    hoaDonTable->setCellWidget(row, 7, createActionCell(row));
}

QWidget* HoaDonPage::createActionCell(int row)
{
    QWidget *actionWidget = new QWidget(this);
    QHBoxLayout *layout = new QHBoxLayout(actionWidget);
    layout->setAlignment(Qt::AlignCenter);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);

    // ====== NÚT XEM ======
    QPushButton *viewBtn = new QPushButton();
    viewBtn->setFixedSize(45, 32);
    viewBtn->setStyleSheet(R"(
        QPushButton { border: none;}

        QPushButton:hover {
            background-color: #FFFF66;
        }
    )");
    viewBtn->setCursor(Qt::PointingHandCursor);
    viewBtn->setIcon(QIcon(":/icons/galery/24x24@2/detail.png"));
    viewBtn->setToolTip("Xem hóa đơn");
    viewBtn->setIconSize(QSize(24, 24));

    // ====== NÚT IN ======
    QPushButton *printBtn = new QPushButton();
    printBtn->setFixedSize(45, 32);
    printBtn->setStyleSheet(R"(
        QPushButton { border: none;}

        QPushButton:hover {
            background-color: #87CEFF;
        }
    )");
    printBtn->setCursor(Qt::PointingHandCursor);
    printBtn->setIcon(QIcon(":/icons/galery/24x24@2/print.png"));
    printBtn->setToolTip("In hóa đơn ra");
    printBtn->setIconSize(QSize(24, 24));

    // ====== NÚT XÓA ======
    QPushButton *deleteBtn = new QPushButton();
    deleteBtn->setFixedSize(45, 32);
    deleteBtn->setStyleSheet(R"(
        QPushButton { border: none; }

        QPushButton:hover {
            background-color: #FF8C69;
        }
    )");
    deleteBtn->setCursor(Qt::PointingHandCursor);
    deleteBtn->setIcon(QIcon(":/icons/galery/24x24@2/delete.png"));
    deleteBtn->setIconSize(QSize(24, 24));
    deleteBtn->setToolTip("Xóa hóa đơn");

    if (isReadOnlyMode) {
        deleteBtn->setVisible(false);
    }

    connect(deleteBtn, &QPushButton::clicked, this, [=]() {
        QTableWidgetItem *maHDItem = hoaDonTable->item(row, 1);
        if (maHDItem) {
            string maHD = maHDItem->text().toStdString();
            QMessageBox::StandardButton reply;
            reply = QMessageBox::question(this,
                                          "Xác nhận xóa",
                                          QString("Bạn có chắc chắn muốn xóa hóa đơn\n%1?").arg(QString::fromStdString(maHD)),
                                          QMessageBox::Yes | QMessageBox::No);

            if (reply == QMessageBox::Yes) {
                qDebug() << "Xoa hoa don:" << QString::fromStdString(maHD);
                qlHoaDon->xoaHoaDon(maHD);
                loadHoaDonData();
            } else {
                qDebug() << "Da huy xoa hoa don:" << QString::fromStdString(maHD);
            }
        }
    });

    layout->addWidget(viewBtn);
    layout->addWidget(printBtn);
    layout->addWidget(deleteBtn);

    // Gắn sự kiện
    connect(viewBtn, &QPushButton::clicked, this, [=]() {
        QString maHD = hoaDonTable->item(row, 1)->text();
        openHoaDonDetail(maHD);
    });

    connect(printBtn, &QPushButton::clicked, this, [=]() {
        QString maHD = hoaDonTable->item(row, 1)->text();
        HoaDon* hd = qlHoaDon->timHoaDon(maHD.toStdString());
        if (hd) {
            hd->inHoaDonRaFileTXT("hoadon_" + maHD.toStdString() + ".txt", qlHoaDon->getMaNhanVienHienTai());
            QMessageBox::information(this, "Thành công",
                                     QString("Đã in hóa đơn %1 ra file").arg(maHD));
        }
    });

    return actionWidget;
}

QWidget* HoaDonPage::createSearchBar()
{
    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchLayout->setContentsMargins(8, 8, 8, 8);
    searchLayout->setSpacing(3);

    QLabel *iconLabel = new QLabel(this);
    iconLabel->setPixmap(QPixmap(":/icons/galery/24x24@2/search.png")
                             .scaled(16, 16, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    searchLayout->addWidget(iconLabel);

    QLineEdit *searchBar = new QLineEdit(this);
    searchBar->setPlaceholderText("Tìm kiếm hóa đơn theo mã hoặc thời gian...");

    searchBar->setStyleSheet(R"(
        QLineEdit {
            border: 1px solid #ccc;
            border-radius: 16px;
            padding: 6px 12px;
            font-size: 14px;
            background-color: white;
            color: black;
        }
        QLineEdit:focus {
            border: 1px solid #1778ff;
        }
    )");

    searchLayout->addWidget(searchBar);
    searchLayout->setStretch(1, 1);

    QWidget *searchWidget = new QWidget(this);
    searchWidget->setLayout(searchLayout);

    connect(searchBar, &QLineEdit::returnPressed, this, [=]() {
        timKiemHoaDon(searchBar->text().trimmed());
    });

    return searchWidget;
}

QWidget* HoaDonPage::createHeaderWithButtons()
{
    QWidget *headerWidget = new QWidget(this);
    QHBoxLayout *headerLayout = new QHBoxLayout(headerWidget);
    headerLayout->setContentsMargins(6, 2, 6, 2);
    headerLayout->setSpacing(6);

    QLabel *titleLabel = new QLabel("DANH SÁCH HÓA ĐƠN");
    titleLabel->setStyleSheet("font-size: 18px; font-weight: bold; color: #333; text-decoration: underline;");

    QPushButton *refreshButton = new QPushButton("Làm mới");
    refreshButton->setCursor(Qt::PointingHandCursor);
    refreshButton->setFixedHeight(28);
    refreshButton->setFixedWidth(80);
    refreshButton->setStyleSheet(R"(
        QPushButton {
            background-color: #2196F3;
            color: white;
            border-radius: 6px;
            padding: 4px 10px;
            font-size: 13px;
            font-weight: 500;
        }
        QPushButton:hover {
            background-color: #1976D2;
        }
    )");

    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(refreshButton);
    connect(refreshButton, &QPushButton::clicked, this, [=]() {
        loadHoaDonData();
    });

    return headerWidget;
}

void HoaDonPage::onBackToMenuClicked()
{
    emit quayVeThucDon();
}

void HoaDonPage::customizeScrollBar(QTableWidget* table)
{
    const QString style = R"(
        QScrollBar:vertical {
            background: #f0f0f0;
            width: 12px;
            margin: 0px;
            border-radius: 6px;
            border: none;
        }
        QScrollBar::handle:vertical {
            background: #c0c0c0;
            min-height: 30px;
            border-radius: 6px;
        }
        QScrollBar::handle:vertical:hover { background: #ff9500; }

        QScrollBar:horizontal {
            background: #f0f0f0;
            height: 12px;
            margin: 0px;
            border-radius: 6px;
            border: none;
        }
        QScrollBar::handle:horizontal {
            background: #c0c0c0;
            min-width: 30px;
            border-radius: 6px;
        }
        QScrollBar::handle:horizontal:hover { background: #ff9500; }

        QScrollBar::add-line, QScrollBar::sub-line,
        QScrollBar::add-page, QScrollBar::sub-page {
            background: none;
            border: none;
        }
    )";
    table->horizontalScrollBar()->setStyleSheet(style);
    table->verticalScrollBar()->setStyleSheet(style);
}

void HoaDonPage::openHoaDonDetail(const QString& maHD)
{
    try {
        if (!qlHoaDon) {
            QMessageBox::warning(this, "Lỗi", "Không tìm thấy quản lý hóa đơn!");
            return;
        }

        HoaDon* hd = qlHoaDon->timHoaDon(maHD.toStdString());
        if (hd) {
            HoaDonDialog *dialog = new HoaDonDialog(*hd, this);
            dialog->exec();
            dialog->deleteLater();
        } else {
            QMessageBox::warning(this, "Lỗi", "Không tìm thấy hóa đơn!");
        }
    } catch (const bad_alloc& e) {
        qDebug() << "Lỗi bad_alloc trong openHoaDonDetail:" << e.what();
        QMessageBox::critical(this, "Lỗi", "Lỗi bộ nhớ khi mở hóa đơn!");
    } catch (const exception& e) {
        qDebug() << "Lỗi exception trong openHoaDonDetail:" << e.what();
        QMessageBox::critical(this, "Lỗi", QString("Lỗi khi mở hóa đơn: %1").arg(e.what()));
    }
}

void HoaDonPage::setReadOnlyMode(bool readOnly) {
    if (isReadOnlyMode != readOnly) {
        isReadOnlyMode = readOnly;
        loadHoaDonData();
        qDebug() << "[HoaDonPage] Da set ReadOnlyMode:" << readOnly;
    }
}
