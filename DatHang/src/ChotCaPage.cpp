#include <QMessageBox>
#include <QGraphicsDropShadowEffect>
#include <QDateTime>
#include <QTimer>
#include <fstream>

#include "ChotCaPage.h"
#include "HamHoTro.h"
#include "TienTrongKet.h"

using namespace std;

ChotCaPage::ChotCaPage(QL_DSHoaDon* qlHD, QuanLyMonAn* qlMon, QWidget *parent)
    : QWidget(parent), qlHoaDon(qlHD), qlMonAn(qlMon), thoiGianMoCa(time(nullptr))
{
    setupUI();
    capNhatThongTin();
}

void ChotCaPage::setupUI()
{
    setStyleSheet("background-color: #f8f9fa;");
    mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(40, 30, 40, 30);

    // --- Nút quay về ---
    btnQuayVe = new QPushButton("Quay về menu", this);
    btnQuayVe->setFixedSize(140, 54);
    btnQuayVe->setStyleSheet(
        "QPushButton { background: white; color: black; border-radius: 24px; border: 1px solid #BBBBBB; font-size: 20px;}"
        "QPushButton:hover { background: #DDDDDD; }"
        );
    connect(btnQuayVe, &QPushButton::clicked, this, &ChotCaPage::onBtnQuayVeClicked);

    QHBoxLayout* topLayout = new QHBoxLayout();
    topLayout->addWidget(btnQuayVe);
    topLayout->addStretch();
    mainLayout->addLayout(topLayout);
    mainLayout->addSpacing(20);

    // --- Khung chính ---
    khungChinh = new QFrame(this);
    khungChinh->setStyleSheet(
        "QFrame { background: white; border-radius: 15px; border: 1.5px solid #d0d0d0; }"
        );

    // hiệu ứng nổi
    auto *shadow = new QGraphicsDropShadowEffect();
    shadow->setBlurRadius(25);
    shadow->setYOffset(6);
    shadow->setColor(QColor(0, 0, 0, 45));
    khungChinh->setGraphicsEffect(shadow);

    // Chiếm khoảng 3/5 màn hình
    khungChinh->setMinimumSize(1000, 550);
    khungChinh->setMaximumSize(1400, 650);

    QVBoxLayout *layoutKhung = new QVBoxLayout(khungChinh);
    layoutKhung->setContentsMargins(50, 40, 50, 40);
    layoutKhung->setSpacing(18);

    // --- Tiêu đề ---
    QLabel* lblTieuDe = new QLabel("CHI TIẾT CA LÀM VIỆC", khungChinh);
    lblTieuDe->setAlignment(Qt::AlignCenter);
    lblTieuDe->setStyleSheet("font-size: 22px; font-weight: bold; color: #b7ab2a; border: none; text-decoration: underline;");
    layoutKhung->addWidget(lblTieuDe);

    // --- Các nhãn thông tin ---
    lblMaNV          = new QLabel(khungChinh);
    lblNgay          = new QLabel(khungChinh);
    lblThoiGian      = new QLabel(khungChinh);
    lblDoanhThuGross = new QLabel(khungChinh);
    lblDoanhThuNet   = new QLabel(khungChinh);
    lblTongSoHD      = new QLabel(khungChinh);
    lblTienTrongKet  = new QLabel(khungChinh);

    QString labelStyle = "font-size: 18px; color: #000c3d; border: none;";
    QString boldStyle  = "font-size: 18px; font-weight: bold; color: #1a5276; border: none;";

    lblMaNV->setStyleSheet(boldStyle);
    lblNgay->setStyleSheet(labelStyle);
    lblThoiGian->setStyleSheet(labelStyle);
    lblDoanhThuGross->setStyleSheet("font-size: 18px; font-weight: bold; color: black; border: none;");
    lblDoanhThuNet->setStyleSheet("font-size: 18px; font-weight: bold; color: black; border: none;");
    lblTongSoHD->setStyleSheet(labelStyle);
    lblTienTrongKet->setStyleSheet("font-size: 20px; font-weight: bold; color: #1b6527; border: none;");

    layoutKhung->addWidget(lblMaNV);
    layoutKhung->addWidget(lblNgay);
    layoutKhung->addWidget(lblThoiGian);
    layoutKhung->addSpacing(10);
    layoutKhung->addWidget(lblDoanhThuGross);
    layoutKhung->addWidget(lblDoanhThuNet);
    layoutKhung->addWidget(lblTongSoHD);
    layoutKhung->addSpacing(30);
    layoutKhung->addWidget(lblTienTrongKet);
    layoutKhung->addStretch();

    // --- Nút chốt ca ---
    btnChotCa = new QPushButton("CHỐT CA", khungChinh);
    btnChotCa->setFixedWidth(280);
    btnChotCa->setFixedHeight(60);
    btnChotCa->setStyleSheet(
        "QPushButton { background: #363636; color: white; border: none; border-radius: 26px;"
        "font-size: 17px; font-weight: bold; }"
        "QPushButton:hover { background: #4d4d4d; }"
        );
    connect(btnChotCa, &QPushButton::clicked, this, &ChotCaPage::onBtnChotCaClicked);

    layoutKhung->addWidget(btnChotCa, 0, Qt::AlignCenter);
    mainLayout->addWidget(khungChinh, 0, Qt::AlignCenter);
}

void ChotCaPage::capNhatThongTin()
{
    if (!qlHoaDon) {
        qDebug() << "[Chot Ca] qlHoaDon = nullptr => Khong the cap nhat thong tin ca.";
        return;
    }

    string maNV_raw = qlHoaDon->getMaNhanVienHienTai();
    qDebug() << "[Chot Ca] Ma nhan vien hien tai:" << QString::fromStdString(maNV_raw);

    if (maNV_raw.empty()) {
        qDebug() << "[Chot Ca] -> Ma nhan vien trong (chua duoc set trong QL_DSHoaDon)";
    }

    QString maNV = QString::fromStdString(maNV_raw);
    time_t now = time(nullptr);

    long long doanhThuGross = qlHoaDon->tinhTongDoanhThuGrossTrongCa(thoiGianMoCa, now);
    long long giamGia       = qlHoaDon->tinhTongGiamGiaTrongCa(thoiGianMoCa, now);
    long long doanhThuNet   = doanhThuGross - giamGia;

    qDebug() << "[Chot Ca] Doanh thu Gross:" << doanhThuGross
             << " | Giam gia:" << giamGia
             << " | Net:" << doanhThuNet;

    long long tongTienMat = 0, tongCK = 0;
    int soHDTienMat = 0, soHDCK = 0;
    qlHoaDon->tinhThongKeThanhToanTrongCa(thoiGianMoCa, now, tongTienMat, soHDTienMat, tongCK, soHDCK);

    qDebug() << "[Chot Ca] So hoa don TM:" << soHDTienMat << " CK:" << soHDCK;

    int tongHD = soHDTienMat + soHDCK;
    long long tienTrongKet = TienTrongKet::docTienMoiNhat();
    tienTrongKet += tongTienMat;

    qDebug() << "[ChotCaPage] Tien trong ket sau khi cong tien mat: " << tienTrongKet;

    TienTrongKet::ghiTien(tienTrongKet);

    char dateBuf[20];
    strftime(dateBuf, sizeof(dateBuf), "%d/%m/%Y", localtime(&thoiGianMoCa));

    lblMaNV->setText("Nhân viên: " + maNV);
    lblNgay->setText("Ngày: " + QString(dateBuf));
    lblThoiGian->setText("Từ: " +
                         QString::fromStdString(HamHoTro::formatTime(thoiGianMoCa)) +
                         "  đến  " +
                         QString::fromStdString(HamHoTro::formatTime(now))
                         );

    lblDoanhThuGross->setText("Tổng doanh thu (chưa giảm): " + formatTien(doanhThuGross));
    lblDoanhThuNet->setText("Doanh thu sau giảm: " + formatTien(doanhThuNet));
    lblTongSoHD->setText(QString("Số hóa đơn: %1  (Tiền mặt: %2, Chuyển khoản: %3)\n"
                                 "Doanh thu tiền mặt: %4\nDoanh thu tiền chuyển khoản:%5")
                             .arg(tongHD).arg(soHDTienMat).arg(soHDCK)
                             .arg(formatTien(tongTienMat)).arg(formatTien(tongCK)));
    lblTienTrongKet->setText("Tiền trong két: " + formatTien(tienTrongKet));
}

QString ChotCaPage::formatTien(long long tien)
{
    return QString::fromStdString(HamHoTro::formatCurrency(tien)) + " đ";
}

void ChotCaPage::onBtnQuayVeClicked()
{
    emit quayVeThucDon();
}

void ChotCaPage::onBtnChotCaClicked()
{
    QMessageBox::StandardButton reply = QMessageBox::question(
        this,
        "Xác nhận chốt ca",
        "Bạn có chắc muốn chốt ca và lưu báo cáo?",
        QMessageBox::Yes | QMessageBox::No
        );

    if (reply != QMessageBox::Yes) {
        qDebug() << "[INFO] Nguoi dung da huy thao tac chot ca.";
        return;
    }

    // --- Lưu lịch sử ---
    luuLichSuCa();
    qDebug() << "[SUCCESS] Da chot ca va luu lich su thanh cong.";

    // --- Chuyển về màn hình đăng nhập ---
    QTimer::singleShot(100, this, [this]() {
        emit quayVeDangNhap();
    });
}

void ChotCaPage::luuLichSuCa() {
    const string filePath = "C:/Users/Dinh Phuc/CODE-EXERCISE/PBL2/common/Data/LichSuCaLam.csv";
    const string bakfilePath = "C:/Users/Dinh Phuc/CODE-EXERCISE/PBL2/common/Data/LichSuCaLam.bak";

    ofstream file(filePath, ios::app);
    if (!file.is_open()) {
        qDebug() << "[ERROR] Khong the mo file luu lich su ca:" << QString::fromStdString(filePath);
        return;
    }

    ofstream filebak(bakfilePath, ios::app);
    if (!file.is_open()) {
        qDebug() << "[ERROR] Khong the mo file luu lich su ca:" << QString::fromStdString(filePath);
        return;
    }

    if (!qlHoaDon) {
        qDebug() << "[ERROR] qlHoaDon null khi luu lich su ca.";
        return;
    }

    string maNV = qlHoaDon->getMaNhanVienHienTai();
    time_t now = time(nullptr);
    long long doanhThu = qlHoaDon->tinhTongDoanhThuGrossTrongCa(thoiGianMoCa, now);

    char startBuf[32], endBuf[32];
    strftime(startBuf, sizeof(startBuf), "%H:%M:%S %d-%m-%Y", localtime(&thoiGianMoCa));
    strftime(endBuf, sizeof(endBuf), "%H:%M:%S %d-%m-%Y", localtime(&now));

    file << startBuf << ";" << endBuf << ";" << maNV << ";" << doanhThu << "\n";
    file.close();

    filebak << startBuf << ";" << endBuf << ";" << maNV << ";" << doanhThu << "\n";
    filebak.close();

    qDebug() << "[SUCCESS] Da luu lich su ca vao:" << QString::fromStdString(filePath);
}

void ChotCaPage::resetCaLam() {
    thoiGianMoCa = time(nullptr);
    qDebug() << "[INFO] Thoi gian mo ca da duoc reset.";
}

