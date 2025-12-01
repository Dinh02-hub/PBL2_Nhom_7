#ifndef CHOTCAPAGE_H
#define CHOTCAPAGE_H

#include <QWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QFrame>
#include <QMessageBox>
#include <QGraphicsDropShadowEffect>

#include "QL_DSHoaDon.h"
#include "QuanLyMonAn.h"
#include "HamHoTro.h"

class ChotCaPage : public QWidget
{
    Q_OBJECT

public:
    explicit ChotCaPage(QL_DSHoaDon* qlHD, QuanLyMonAn* qlMon, QWidget *parent = nullptr);  // Thêm tham số QuanLyMonAn
    void capNhatThongTin();
    void resetCaLam();

signals:
    void quayVeThucDon();
    void quayVeDangNhap();

private slots:
    void onBtnQuayVeClicked();
    void onBtnChotCaClicked();

private:
    void setupUI();
    QString formatTien(long long tien);
    void luuLichSuCa();

private:
    QL_DSHoaDon* qlHoaDon;
    QuanLyMonAn* qlMonAn;  // Thêm thành viên này
    time_t thoiGianMoCa;

    // UI Components
    QVBoxLayout* mainLayout;
    QFrame* khungChinh;
    QPushButton* btnQuayVe;
    QPushButton* btnChotCa;

    QLabel* lblMaNV;
    QLabel* lblNgay;
    QLabel* lblThoiGian;
    QLabel* lblDoanhThuGross;
    QLabel* lblDoanhThuNet;
    QLabel* lblTongSoHD;
    QLabel* lblTienTrongKet;
};

#endif // CHOTCAPAGE_H
