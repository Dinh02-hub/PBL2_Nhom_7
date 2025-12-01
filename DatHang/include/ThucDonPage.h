#ifndef THUCDONPAGE_H
#define THUCDONPAGE_H

#include <QWidget>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QStackedWidget>
#include <QTimer>
#include <QResizeEvent>
#include <QMessageBox>
#include "MonAn.h"

class MainWindow;

class DanhMucWidget;
class QHBoxLayout;
class QVBoxLayout;

class ThucDonPage : public QWidget {
    Q_OBJECT

public:
    explicit ThucDonPage(QWidget *parent = nullptr);
    void setMainWindow(MainWindow* mainWindow) { this->mainWindow = mainWindow; }

    void capNhatIconGioHang();

signals:
    void quayVeThucDon();
    void chuyenTrangHoaDon();
    void chuyenTrangChotCa();
    void chuyenTrangGioHang();

private slots:
    void xuLyThemMonAn(const MonAn& monAn);

private:
    QWidget *createMenuBar();
    QWidget *createSearch();
    DanhMucWidget *danhMucWidget;
    QVector<QPixmap> preloadedPixmaps;
    MainWindow* mainWindow = nullptr;

    QPushButton *btnGioHang;
};

#endif // THUCDONPAGE_H
