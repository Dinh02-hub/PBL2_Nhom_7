#include <QDebug>
#include <QMessageBox>

#include "FileManagerHoaDon.h"
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "LoginPage.h"
#include "ThucDonPage.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), BaseMainWindow(),
    ui(new Ui::MainWindow)
{
    ui->setupUi(this);
    this->setStyleSheet("background-color: white;");

    try {
        loadSpecificData();
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Lỗi Tải Dữ Liệu",
                              QString("Không thể tải dữ liệu món ăn: %1").arg(e.what()));
    }

    // ====== Tạo các trang ======
    thucDonPage = new ThucDonPage(this);
    gioHangPage = new GioHangPage(this);
    hoaDonPage = new HoaDonPage(&this->qlHoaDon, this);
    chotCaPage = new ChotCaPage(&this->qlHoaDon, this->qlma, this);

    thucDonPage->setMainWindow(this);
    gioHangPage->setMainWindow(this);

    // ====== Thêm vào stackedWidget ======
    ui->stackedWidget->addWidget(thucDonPage);
    ui->stackedWidget->addWidget(gioHangPage);
    ui->stackedWidget->addWidget(hoaDonPage);
    ui->stackedWidget->addWidget(chotCaPage);

    // ====== Thêm trang đăng nhập ======
    LoginPage *loginPage = new LoginPage(this);
    loginPage->setObjectName("LoginPage");
    ui->stackedWidget->addWidget(loginPage);
    ui->stackedWidget->setCurrentWidget(loginPage);

    hoaDonHienTai = nullptr;

    // ====== Kết nối signal ======
    connect(loginPage, &LoginPage::loginSuccess, this, &MainWindow::on_loginSuccess);

    connect(thucDonPage, &ThucDonPage::chuyenTrangGioHang, this, &MainWindow::chuyenTrangGioHang);
    connect(thucDonPage, &ThucDonPage::chuyenTrangHoaDon, this, &MainWindow::chuyenTrangHoaDon);
    connect(thucDonPage, &ThucDonPage::chuyenTrangChotCa, this, &MainWindow::chuyenTrangChotCa);

    connect(gioHangPage, &GioHangPage::quayVeThucDon, this, &MainWindow::quayVeThucDon);
    connect(hoaDonPage, &HoaDonPage::quayVeThucDon, this, &MainWindow::quayVeThucDon);
    connect(chotCaPage, &ChotCaPage::quayVeThucDon, this, &MainWindow::quayVeThucDon);

    // Kết nối signal khi thanh toán xong
    connect(gioHangPage, &GioHangPage::thanhToanThanhCong, this, &MainWindow::taoHoaDonMoi);
    connect(gioHangPage, &GioHangPage::hoaDonDaThanhToan, this, &MainWindow::luuHoaDon);
    connect(chotCaPage, &ChotCaPage::quayVeDangNhap, this, [=]() {
        qDebug() << "[INFO] Ket thuc ca lam - Reset he thong.";

        maNhanVienHienTai.clear();

        delete hoaDonHienTai;
        hoaDonHienTai = nullptr;

        qlHoaDon.clearCa();

        chotCaPage->resetCaLam();

        auto loginPage = ui->stackedWidget->findChild<QWidget*>("LoginPage");
        if (loginPage)
            ui->stackedWidget->setCurrentWidget(loginPage);
    });

    gioHangPage->setQL_DSHoaDon(&this->qlHoaDon);
}

MainWindow::~MainWindow() {
    qDebug() << "Dang luu du lieu truoc khi thoat...";

    if (hoaDonHienTai && hoaDonHienTai->tinhTongTienTruocGiam() > 0) {
        FileManagerHoaDon fm;
        fm.ghiHoaDonDayDu(*hoaDonHienTai, maNhanVienHienTai);
        qDebug() << "Da luu hoa don dang lam viec: " << QString::fromStdString(hoaDonHienTai->get_MaHD());
    }

    if (hoaDonHienTai) {
        delete hoaDonHienTai;
        hoaDonHienTai = nullptr;
    }

    qDebug() << "Da giai phong bo nho.";

    delete ui;
}

void MainWindow::loadSpecificData()
{
    // Không cần làm gì thêm, chỉ dùng để giữ cấu trúc.
}

void MainWindow::on_loginSuccess(const string& maNV) {
    this->qlHoaDon.setMaNhanVienHienTai(maNV);

    taoHoaDonMoi();

    ui->stackedWidget->setCurrentWidget(thucDonPage);
    qDebug() << "Dang nhap thanh cong -> Trang thuc don. NV:" << QString::fromStdString(maNV);
}

void MainWindow::chuyenTrangGioHang() {
    gioHangPage->capNhatHienThi();
    ui->stackedWidget->setCurrentWidget(gioHangPage);
    qDebug() << "Chuyen den gio hang";
}

void MainWindow::chuyenTrangHoaDon() {
    if (hoaDonPage) {
        hoaDonPage->loadHoaDonData();
        ui->stackedWidget->setCurrentWidget(hoaDonPage);
        qDebug() << "Chuyen den hoa don va da load lai du lieu.";
    }
}

void MainWindow::chuyenTrangChotCa() {
    chotCaPage->capNhatThongTin();
    ui->stackedWidget->setCurrentWidget(chotCaPage);
    cout << "Chuyen den chot ca" << endl;
}

void MainWindow::quayVeThucDon() {
    ui->stackedWidget->setCurrentWidget(thucDonPage);
    thucDonPage->capNhatIconGioHang();
    cout << "Quay ve thuc don" << endl;
}
void MainWindow::taoHoaDonMoi() {
    if (hoaDonHienTai) {
        if (hoaDonHienTai->tinhTongTienTruocGiam() > 0) {
            qlHoaDon.themHoaDonDaXacNhan(*hoaDonHienTai);
        }
        delete hoaDonHienTai;
        hoaDonHienTai = nullptr;
    }

    // Tạo hóa đơn mới từ qlHoaDon
    hoaDonHienTai = qlHoaDon.taoHoaDonMoi();

    if (gioHangPage) {
        gioHangPage->setHoaDon(hoaDonHienTai);
        gioHangPage->capNhatHienThi();
    }
}

void MainWindow::luuHoaDon(HoaDon* hoaDon) {
    if (!hoaDon) {
        qDebug() << "[ERROR] Khong the luu: hoaDon la nullptr";
        return;
    }

    try {
        FileManagerHoaDon fileManager;
        fileManager.ghiHoaDonDayDu(*hoaDon, qlHoaDon.getMaNhanVienHienTai());
        qDebug() << "[SUCCESS] Da luu hoa don:" << QString::fromStdString(hoaDon->get_MaHD());

        // Thêm vào danh sách hóa đơn đã xác nhận
        qlHoaDon.themHoaDonDaXacNhan(*hoaDon);

    } catch (const std::exception& e) {
        qDebug() << "[ERROR] Loi khi luu hoa don:" << e.what();
        QMessageBox::warning(this, "Lỗi", "Không thể lưu hóa đơn vào file!");
    }
}
