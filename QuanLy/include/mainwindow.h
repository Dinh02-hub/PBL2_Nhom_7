#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>

#include "BaseMainWindow.h"
#include "IntroducePage.h"
#include "StaffPage.h"
#include "RevenuePage.h"
#include "ChartPage.h"
#include "FoodPage.h"

QT_BEGIN_NAMESPACE
namespace Ui {
class MainWindow;
}
QT_END_NAMESPACE

class MainWindow : public QMainWindow, public BaseMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();
    void resetMenuStyles();

private slots:
    void on_staffButton_clicked();
    void on_mainMenuButton_clicked();
    void on_revenueButton_clicked();
    void on_chartButton_clicked();
    void on_foodButton_clicked();

private:
    Ui::MainWindow *ui;
    QuanLyNhanVien* qlnv;
    QuanLyLichSu* qlLichSu;

    IntroducePage *introducePage;
    StaffPage *staffPage;
    RevenuePage *revenuePage;
    ChartPage *chartPage;
    FoodPage *foodPage;
    QString defaultMainMenuStyle;
    QString defaultStaffStyle;
    QString defaultRevenueStyle;
    QString defaultChartStyle;
    QString defaultFoodStyle;

    void loadSpecificData();

protected:
    void closeEvent(QCloseEvent *event) override;
};

#endif // MAINWINDOW_H
