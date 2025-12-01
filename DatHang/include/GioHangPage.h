#ifndef GIOHANGPAGE_H
#define GIOHANGPAGE_H

#include <QWidget>
#include <QCheckBox>
#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QScrollArea>
#include <QLineEdit>
#include <QRadioButton>

#include "MonAn.h"
#include "HoaDon.h"
#include "QL_DSHoaDon.h"

class MainWindow;

class GioHangPage : public QWidget
{
    Q_OBJECT

public:
    explicit GioHangPage(QWidget *parent = nullptr);
    void setHoaDon(HoaDon* newHoaDon);
    ~GioHangPage();
    void setMainWindow(MainWindow* mw) { this->mainWindow = mw; }
    void setQL_DSHoaDon(QL_DSHoaDon* qlHoaDonPtr);

private:
    // Layouts
    QHBoxLayout *mainLayout;
    QVBoxLayout *dsLayout;
    QVBoxLayout *thanhToanLayout;

    // Widgets
    QWidget *dsWidget;
    QWidget *thanhToanWidget;
    QLineEdit *leMaGiamGia;
    QLabel *tongMonLabel;
    QLabel *tongTienTruocGiamLabel;
    QLabel *tongTienLabel;
    QPushButton *btnThanhToan;
    MainWindow* mainWindow = nullptr;
    QRadioButton *rdbTienMat;
    QRadioButton *rdbChuyenKhoan;
    QCheckBox *chkInHoaDon;

    // thanh cuộn
    QScrollArea *scrollArea;

    HoaDon* hoaDonHienTai = nullptr;
    QL_DSHoaDon* qlHoaDon_ptr = nullptr;

private:
    void setupUI();
    void setupColTrai();       // Cột trái: danh sách món
    void setupColPhai();       // Cột phải: thanh toán
    void setupDanhSachMon();
    void setupThongTinThanhToan();
    void themMonVaoDanhSach(const ChiTietHoaDon &item, const std::string &maMon);

public slots:
    void themMon(const MonAn &mon);
    void xoaMon(const std::string &maMon);
    void thayDoiSoLuong(const std::string &maMon, int soLuongMoi);
    void capNhatHienThi();
    void thanhToan(bool coInHoaDon = false);
    void apDungMaGiamGia();

signals:
    void quayVeThucDon();
    void hoaDonDaThanhToan(HoaDon* confirmedHD);
    void thanhToanThanhCong();
};

#endif // GIOHANGPAGE_H
