#include <QMessageBox>
#include <QLocale>
#include <QHBoxLayout>
#include <QDebug>
#include <QTimer>
#include <QSpinBox>

#include "mainwindow.h"
#include "GioHangPage.h"
#include "DanhMucWidget.h"
#include "ThucDonPage.h"
#include "ImageLoader.h"

GioHangPage::GioHangPage(QWidget *parent)
    : QWidget(parent) {
    setupUI();
}

GioHangPage::~GioHangPage() {}

void GioHangPage::setupUI() {
    QVBoxLayout *outerLayout = new QVBoxLayout(this);
    outerLayout->setContentsMargins(20, 20, 20, 20);
    outerLayout->setSpacing(15);

    // Nút quay về thực đơn
    QPushButton *btnQuayVe = new QPushButton("️Quay về thực đơn", this);
    btnQuayVe->setStyleSheet(R"(
        QPushButton {
            background-color: white; color: black; font-size: 18px;
            border: 1px solid black; border-radius: 20px; padding: 8px 16px;
        }
        QPushButton:hover { background-color: #CCCCCC; }
    )");
    btnQuayVe->setCursor(Qt::PointingHandCursor);
    btnQuayVe->setFixedWidth(220);
    connect(btnQuayVe, &QPushButton::clicked, this, &GioHangPage::quayVeThucDon);
    outerLayout->addWidget(btnQuayVe, 0, Qt::AlignLeft);

    mainLayout = new QHBoxLayout();
    mainLayout->setSpacing(20);
    outerLayout->addLayout(mainLayout, 1);

    setupColTrai();
    setupColPhai();
}

void GioHangPage::setupColTrai()
{
    QWidget *colTrai = new QWidget(this);
    QVBoxLayout *layoutTrai = new QVBoxLayout(colTrai);
    layoutTrai->setSpacing(10);
    layoutTrai->setContentsMargins(0, 0, 0, 0);

    QLabel *title = new QLabel("GIỎ HÀNG CỦA KHÁCH HÀNG", colTrai);
    title->setStyleSheet("font-size: 24px; font-weight: bold; margin: 10px 0;");
    layoutTrai->addWidget(title);

    setupDanhSachMon();
    layoutTrai->addWidget(scrollArea, 1);

    mainLayout->addWidget(colTrai);
}

void GioHangPage::setupColPhai() {
    QWidget *colPhai = new QWidget(this);
    colPhai->setFixedWidth(400);
    QVBoxLayout *layoutPhai = new QVBoxLayout(colPhai);

    QWidget *thanhToanWidget = new QWidget(this);
    thanhToanWidget->setStyleSheet("background-color: #ffffff; border-radius: 12px; padding: 20px;");

    QVBoxLayout *thanhToanLayout = new QVBoxLayout(thanhToanWidget);
    thanhToanLayout->setContentsMargins(0,0,0,0);

    // Tổng số món
    tongMonLabel = new QLabel("0 MÓN", thanhToanWidget);
    tongMonLabel->setStyleSheet(R"(font-size: 26px; font-weight: bold; color: #DF0029;)");
    thanhToanLayout->addWidget(tongMonLabel);

    // Mã giảm giá
    QLabel *lblMaGiamGia = new QLabel("Bạn có Mã giảm giá?", thanhToanWidget);
    lblMaGiamGia->setStyleSheet(R"(font-size: 16px; color: #666; margin-top: 15px;)");
    thanhToanLayout->addWidget(lblMaGiamGia);

    QHBoxLayout *giamGiaLayout = new QHBoxLayout();
    leMaGiamGia = new QLineEdit(thanhToanWidget);
    leMaGiamGia->setPlaceholderText("Nhập số giảm giá (VD: 10 cho 10%)");
    leMaGiamGia->setStyleSheet(R"(
        padding: 8px;
        border: 1px solid #ccc;
        border-radius: 4px;
        font-size: 16px;
        color: #333;
    )");

    QPushButton *btnApDung = new QPushButton("Áp dụng", thanhToanWidget);
    btnApDung->setStyleSheet(R"(padding: 8px 16px; background-color: #f0f0f0; border-radius: 4px; font-size: 16px;)");
    btnApDung->setCursor(Qt::PointingHandCursor);
    connect(btnApDung, &QPushButton::clicked, this, &GioHangPage::apDungMaGiamGia);

    giamGiaLayout->addWidget(leMaGiamGia);
    giamGiaLayout->addWidget(btnApDung);
    thanhToanLayout->addLayout(giamGiaLayout);

    // Tổng tiền
    thanhToanLayout->addSpacing(20);

    tongTienTruocGiamLabel = new QLabel("Tổng đơn hàng: 0 đ", thanhToanWidget);
    tongTienTruocGiamLabel->setStyleSheet(R"(font-size: 16px; color: #666;)");
    thanhToanLayout->addWidget(tongTienTruocGiamLabel);

    tongTienLabel = new QLabel("Tổng thanh toán: 0 đ", thanhToanWidget);
    tongTienLabel->setStyleSheet(R"(font-size: 16px; font-weight: bold; color: #e4002b; margin: 10px 0;)");
    thanhToanLayout->addWidget(tongTienLabel);

    // === PHẦN CHỌN PHƯƠNG THỨC THANH TOÁN ===
    QLabel *lblPTTT = new QLabel("Phương thức thanh toán:", thanhToanWidget);
    lblPTTT->setStyleSheet(R"(font-size: 16px; font-weight: bold; color: #333; margin-top: 15px;)");
    thanhToanLayout->addWidget(lblPTTT);

    QHBoxLayout *ptttLayout = new QHBoxLayout();

    rdbTienMat = new QRadioButton("Tiền mặt", thanhToanWidget);
    rdbChuyenKhoan = new QRadioButton("Chuyển khoản", thanhToanWidget);

    QString radioStyle = R"(
        QRadioButton {
            font-size: 14px;
            color: #333;
            spacing: 5px;
        }
        QRadioButton::indicator {
            width: 16px;
            height: 16px;
        }
        QRadioButton::indicator:unchecked {
            border: 2px solid #ccc;
            border-radius: 8px;
            background-color: white;
        }
        QRadioButton::indicator:checked {
            border: 2px solid #e4002b;
            border-radius: 8px;
            background-color: #e4002b;
        }
    )";

    rdbTienMat->setStyleSheet(radioStyle);
    rdbChuyenKhoan->setStyleSheet(radioStyle);

    rdbTienMat->setChecked(true);

    ptttLayout->addWidget(rdbTienMat);
    ptttLayout->addWidget(rdbChuyenKhoan);
    ptttLayout->addStretch();

    thanhToanLayout->addLayout(ptttLayout);
    thanhToanLayout->addSpacing(10);

    // === PHẦN CHỌN "IN HÓA ĐƠN" ===
    QCheckBox *chkInHoaDon = new QCheckBox("In hóa đơn sau khi thanh toán", thanhToanWidget);
    chkInHoaDon->setStyleSheet(R"(
        QCheckBox {
            font-size: 14px;
            color: #333;
        }
        QCheckBox::indicator {
            width: 18px;
            height: 18px;
        }
        QCheckBox::indicator:checked {
            background-color: #e4002b;
            border: 1px solid #e4002b;
        }
    )");
    thanhToanLayout->addWidget(chkInHoaDon);
    chkInHoaDon->setChecked(true);
    thanhToanLayout->addSpacing(10);

    // ====== Nút thanh toán ======
    btnThanhToan = new QPushButton("Thanh toán\n0 đ", thanhToanWidget);
    btnThanhToan->setStyleSheet(R"(
        QPushButton {
            background-color: #e4002b; color: white; font-size: 18px;
            font-weight: bold; padding: 12px; border-radius: 8px; border: none;
        }
        QPushButton:hover { background-color: #c40024; }
        QPushButton:disabled { background-color: #cccccc; }
    )");
    btnThanhToan->setCursor(Qt::PointingHandCursor);
    btnThanhToan->setFixedHeight(80);
    connect(btnThanhToan, &QPushButton::clicked, this, [this, chkInHoaDon]() {
        thanhToan(chkInHoaDon->isChecked());
    });

    thanhToanLayout->addWidget(btnThanhToan);
    layoutPhai->addWidget(thanhToanWidget);
    layoutPhai->addStretch();
    mainLayout->addWidget(colPhai);
}

void GioHangPage::setupDanhSachMon()
{
    dsWidget = new QWidget();
    dsLayout = new QVBoxLayout(dsWidget);
    dsLayout->setSpacing(10);
    dsLayout->setContentsMargins(5, 5, 5, 5);
    dsWidget->setStyleSheet("background-color: #ffffff; border-radius: 14px; padding: 15px; border: none;");

    scrollArea = new QScrollArea(this);
    scrollArea->setWidgetResizable(true);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setStyleSheet(R"(
        QScrollArea { border: none; background: transparent; }
    )");
    scrollArea->setWidget(dsWidget);
    scrollArea->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    scrollArea->setMinimumHeight(200);

    // Giữ lại custom scrollbar nếu nó được định nghĩa trong DanhMucWidget
    DanhMucWidget::customizeScrollBar(scrollArea);
}

void GioHangPage::capNhatHienThi() {
    if (!mainWindow) {
        qDebug() << "GioHangPage: MainWindow is null!";
        return;
    }

    HoaDon* hoaDon = mainWindow->getHoaDonHienTai();
    if (!hoaDon) {
        qDebug() << "GioHangPage: LOI - HoaDon is null!";
        return;
    }

    const auto &ds = hoaDon->get_DSMonDaChon();
    QLocale locale(QLocale::Vietnamese);

    // === Xóa danh sách cũ ===
    QLayoutItem *item;
    while ((item = dsLayout->takeAt(0)) != nullptr) {
        delete item->widget();
        delete item;
    }

    long long tongTienTruocGiam = 0;
    int tongSoMon = 0;

    // === Hiển thị từng món ===
    for (auto it = ds.begin(); it != ds.end(); ++it) {
        const ChiTietHoaDon &item = it->second;
        std::string maMon = it->first;

        // Tính toán lại tổng tiền
        tongTienTruocGiam += 1LL * item.soLuong * item.monAn.get_GiaMon();
        tongSoMon += item.soLuong;

        // Widget món
        QWidget *monWidget = new QWidget();
        monWidget->setFixedHeight(220);
        monWidget->setStyleSheet(R"(
            background-color: transparent; border-radius: 0px; padding: 10px; border: 1px solid #CCCCCC; border: none;
        )");
        QHBoxLayout *monLayout = new QHBoxLayout(monWidget);
        monLayout->setContentsMargins(8, 8, 8, 8);
        monLayout->setSpacing(15);

        // Ảnh món (Giữ nguyên logic Ảnh)
        QLabel *imgLabel = new QLabel();
        imgLabel->setFixedSize(200, 200);
        imgLabel->setAlignment(Qt::AlignCenter);
        imgLabel->setObjectName("imgLabel");

        QPixmap pix = ImageLoader::getInstance().getPixmap(QString::fromStdString(item.monAn.get_MaMon()));
        if (!pix.isNull()) {
            imgLabel->setPixmap(pix.scaled(200, 200, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation));
        } else {
            imgLabel->setText("No Img");
            imgLabel->setStyleSheet(R"( border: 1px; background-color: #CCCCCC; color: gray; border: none;)");
        }
        monLayout->addWidget(imgLabel);

        // Thông tin món
        QVBoxLayout *infoLayout = new QVBoxLayout();
        infoLayout->setSpacing(4);

        QLabel *lblTen = new QLabel(QString::fromStdString(item.monAn.get_TenMon()));
        lblTen->setStyleSheet(R"( font-weight: bold; font-size: 18px; border: none; )");
        QLabel *lblGia = new QLabel(QString("Giá: %1 đ").arg(locale.toString(item.monAn.get_GiaMon())));
        lblGia->setStyleSheet(R"( font-size: 15px; color: #666; )");

        infoLayout->addWidget(lblTen);
        infoLayout->addWidget(lblGia);
        infoLayout->addStretch();
        monLayout->addLayout(infoLayout, 1);

        // --- CỘT BÊN PHẢI: Nút + Số lượng + Xóa ---
        QVBoxLayout *actionLayout = new QVBoxLayout();
        actionLayout->setAlignment(Qt::AlignRight);

        // --- Hàng số lượng ---
        QHBoxLayout *qtyLayout = new QHBoxLayout();
        qtyLayout->setSpacing(6);

        QPushButton *btnGiam = new QPushButton("-");
        QPushButton *btnTang = new QPushButton("+");
        QSpinBox *spinSoLuong = new QSpinBox();

        // === Cấu hình spinbox ===
        spinSoLuong->setRange(1, 100);
        spinSoLuong->setValue(item.soLuong);
        spinSoLuong->setAlignment(Qt::AlignCenter);
        spinSoLuong->setButtonSymbols(QAbstractSpinBox::NoButtons);
        spinSoLuong->setFixedWidth(55);
        spinSoLuong->setStyleSheet(R"(
            QSpinBox {
                font-weight: bold;
                font-size: 16px;
                background-color: white;
                border: 1px solid #DDDDDD;
                border-radius: 6px;
            }
            QSpinBox:focus {
                border: 1px solid #333333;
            }
        )");

        // === Style cho nút + và - ===
        QString btnQtyStyle = R"(
            QPushButton {
                background-color: white;
                border-radius: 28px;
                border: 1px solid #BBBBBB;
                font-size: 18px;
                font-weight: bold;
                color: black;
                min-width: 36px;
                min-height: 36px;
            }
            QPushButton:hover {
                background-color: #DDDDDD;
            }
        )";

        btnGiam->setStyleSheet(btnQtyStyle);
        btnTang->setStyleSheet(btnQtyStyle);

        qtyLayout->addWidget(btnGiam);
        qtyLayout->addWidget(spinSoLuong);
        qtyLayout->addWidget(btnTang);

        // === Nút Xóa ===
        QPushButton *btnXoa = new QPushButton("Xóa");
        btnXoa->setStyleSheet(R"(
            QPushButton {
                color: #e53935;
                background: transparent;
                border: none;
                font-size: 18px;
            }
            QPushButton:hover { text-decoration: underline; }
        )");

        actionLayout->addLayout(qtyLayout);
        actionLayout->addWidget(btnXoa, 0, Qt::AlignCenter);
        monLayout->addLayout(actionLayout);
        dsLayout->addWidget(monWidget);

        // === KẾT NỐI TƯƠNG TÁC ===

        // Nút giảm
        connect(btnGiam, &QPushButton::clicked, this, [this, maMon, hoaDon, spinSoLuong]() {
            int soLuongMoi = spinSoLuong->value() - 1;
            if (soLuongMoi < 1) soLuongMoi = 1;
            spinSoLuong->setValue(soLuongMoi);
            hoaDon->thayDoiSoLuong(maMon, soLuongMoi);
            capNhatHienThi();
        });

        // Nút tăng
        connect(btnTang, &QPushButton::clicked, this, [this, maMon, hoaDon, spinSoLuong]() {
            int soLuongMoi = spinSoLuong->value() + 1;
            spinSoLuong->setValue(soLuongMoi);
            hoaDon->thayDoiSoLuong(maMon, soLuongMoi);
            capNhatHienThi();
        });

        // Nhập trực tiếp số lượng
        connect(spinSoLuong, QOverload<int>::of(&QSpinBox::valueChanged), this,
                [this, maMon, hoaDon](int soLuongMoi) {
                    hoaDon->thayDoiSoLuong(maMon, soLuongMoi);
                QTimer::singleShot(800, this, [this]() {
                    capNhatHienThi();
                });
            });

        // Nút xóa
        connect(btnXoa, &QPushButton::clicked, this, [this, maMon, hoaDon]() {
            hoaDon->xoaMon(maMon);
            if (mainWindow && mainWindow->getThucDonPage())
                mainWindow->getThucDonPage()->capNhatIconGioHang();
            capNhatHienThi();
        });
    }


    // Thêm khoảng trống cuối danh sách
    dsLayout->addStretch();

    // === Cập nhật tổng tiền ===
    long long tienGiam = hoaDon->tinhTienGiam();
    long long tongSauGiam = hoaDon->tinhTongTienSauGiam();

    tongMonLabel->setText(QString("%1 MÓN").arg(tongSoMon));
    tongTienTruocGiamLabel->setText(QString("Tổng đơn hàng: %1 đ")
                                        .arg(locale.toString(tongTienTruocGiam)));

    double phanTram = hoaDon->get_PhanTramGiamGia();
    if (phanTram > 0) {
        int pt = static_cast<int>(phanTram * 100);
        leMaGiamGia->setText(QString("%1%").arg(pt));
    } else {
        // Nếu chưa có, giữ nguyên hoặc xóa %
        QString text = leMaGiamGia->text().trimmed();
        if (text.endsWith("%")) leMaGiamGia->setText("");
    }

    if (tienGiam > 0) {
        QString text = QString("Tổng thanh toán: %1 đ\n(Đã giảm: %2 đ)")
                           .arg(locale.toString(tongSauGiam), locale.toString(tienGiam));
        tongTienLabel->setText(text);

        tongTienLabel->setStyleSheet(R"(
        font-size: 16px;
        font-weight: bold;
        color: #2E7D32; /* xanh lá đậm */
        margin: 10px 0;
    )");
    } else {
        tongTienLabel->setText(QString("Tổng thanh toán: %1 đ")
                                   .arg(locale.toString(tongSauGiam)));

        tongTienLabel->setStyleSheet(R"(
        font-size: 16px;
        font-weight: bold;
        color: #e4002b;
        margin: 10px 0;
    )");
    }

    btnThanhToan->setText(QString("Thanh toán\n%1 đ")
                              .arg(locale.toString(tongSauGiam)));
    btnThanhToan->setEnabled(tongSoMon > 0);
}

void GioHangPage::themMon(const MonAn &mon) {
    if (mainWindow && mainWindow->getHoaDonHienTai()) {
        mainWindow->getHoaDonHienTai()->themMonVoiSoLuong(mon, 1);

        if (mainWindow && mainWindow->getThucDonPage())
            mainWindow->getThucDonPage()->capNhatIconGioHang();

        capNhatHienThi();
    }
}

void GioHangPage::xoaMon(const std::string &maMon) {
    if (mainWindow && mainWindow->getHoaDonHienTai()) {
        mainWindow->getHoaDonHienTai()->xoaMon(maMon);
        capNhatHienThi();
    }
}

void GioHangPage::thayDoiSoLuong(const std::string &maMon, int soLuongMoi) {
    if (mainWindow && mainWindow->getHoaDonHienTai()) {
        mainWindow->getHoaDonHienTai()->thayDoiSoLuong(maMon, soLuongMoi);
        capNhatHienThi();
    }
}

void GioHangPage::thanhToan(bool coInHoaDon) {
    if (!mainWindow) return;

    HoaDon* hd = mainWindow->getHoaDonHienTai();
    if (!hd || hd->get_DSMonDaChon().empty()) {
        QMessageBox::warning(this, "Giỏ hàng trống", "Vui lòng chọn ít nhất một món!");
        return;
    }

    int pttt = rdbTienMat->isChecked() ? 0 : (rdbChuyenKhoan->isChecked() ? 1 : -1);
    if (pttt == -1) {
        QMessageBox::warning(this, "Lỗi", "Vui lòng chọn phương thức thanh toán!");
        return;
    }

    hd->set_PhuongThucThanhToan(pttt);

    long long tongTien = hd->tinhTongTienSauGiam();
    QString tongTienStr = QLocale(QLocale::Vietnamese).toString(tongTien) + " đ";
    QString ptttText = pttt == 0 ? "Tiền mặt" : "Chuyển khoản";
    QString inHoaDonText = coInHoaDon ? "CÓ" : "KHÔNG";

    QString questionText = QString("Tổng thanh toán: **%1**\nPhương thức: %2\nIn hóa đơn: %3\n\nXác nhận thanh toán?")
                               .arg(tongTienStr, ptttText, inHoaDonText);

    if (QMessageBox::question(this, "Xác nhận thanh toán", questionText, QMessageBox::Yes | QMessageBox::No) == QMessageBox::No) {
        hd->set_PhuongThucThanhToan(-1);
        return;
    }

    if (coInHoaDon) {
        hd->inHoaDonRaFileTXT(hd->get_MaHD(), qlHoaDon_ptr->getMaNhanVienHienTai());
    }

    emit hoaDonDaThanhToan(hd);
    capNhatHienThi();

    emit thanhToanThanhCong();
    if (mainWindow && mainWindow->getThucDonPage())
        mainWindow->getThucDonPage()->capNhatIconGioHang();
}

void GioHangPage::apDungMaGiamGia() {
    if (!mainWindow) return;
    HoaDon* hd = mainWindow->getHoaDonHienTai();
    if (!hd) return;

    QString input = leMaGiamGia->text().trimmed();

    if (input.isEmpty()) {
        hd->set_PhanTramGiamGia(0.0);
        capNhatHienThi();
        return;
    }

    bool ok = false;
    double giamPhanTram = input.toDouble(&ok);

    if (!ok || giamPhanTram <= 0) {
        hd->set_PhanTramGiamGia(0.0);
        leMaGiamGia->clear();
        capNhatHienThi();
        return;
    }

    if (giamPhanTram > 100) {
        QMessageBox::warning(this, "Lỗi", "Giá trị không hợp lệ! (0 - 100)");
        return;
    }

    hd->set_PhanTramGiamGia(giamPhanTram / 100.0);

    if (!input.endsWith("%"))
        leMaGiamGia->setText(QString("%1%").arg((int)giamPhanTram));
    capNhatHienThi();
}

void GioHangPage::setHoaDon(HoaDon* newHoaDon) {
    this->hoaDonHienTai = newHoaDon;
    qDebug() << "GioHangPage da nhan Hoa Don moi:"
             << (newHoaDon ? QString::fromStdString(newHoaDon->get_MaHD()) : "nullptr");
}

void GioHangPage::setQL_DSHoaDon(QL_DSHoaDon* qlHoaDonPtr) {
    qlHoaDon_ptr = qlHoaDonPtr;
}
