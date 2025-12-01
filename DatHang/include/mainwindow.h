#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "ThucDonPage.h"
#include "GioHangPage.h"
#include "QuanLyMonAn.h"
#include "HoaDonPage.h"
#include "ChotCaPage.h"
#include "HoaDon.h"
#include "QL_DSHoaDon.h"
#include "BaseMainWindow.h"

using namespace std;

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow, public BaseMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

    HoaDon* getHoaDonHienTai() { return hoaDonHienTai; }
    ThucDonPage* getThucDonPage() const { return thucDonPage; }

    void taoHoaDonMoi();

private slots:
    void on_loginSuccess(const string& maNV);
    void chuyenTrangGioHang();
    void chuyenTrangHoaDon();
    void chuyenTrangChotCa();
    void quayVeThucDon();
    void luuHoaDon(HoaDon* hoaDon);

private:
    Ui::MainWindow *ui;
    string maNhanVienHienTai;
    HoaDon* hoaDonHienTai = nullptr;;

    ThucDonPage *thucDonPage;
    GioHangPage *gioHangPage;
    HoaDonPage *hoaDonPage;
    ChotCaPage *chotCaPage;

    void loadSpecificData();
};

#endif // MAINWINDOW_H
