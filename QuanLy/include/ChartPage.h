#ifndef CHARTPAGE_H
#define CHARTPAGE_H

#include <QWidget>
#include <QtCharts/QChartView>
#include <QtCharts/QBarSeries>
#include <QtCharts/QBarSet>
#include <QtCharts/QBarCategoryAxis>
#include <QtCharts/QValueAxis>
#include <QPushButton>
#include <QComboBox>
#include <QDateEdit>
#include <QLabel>
#include <QTabWidget>
#include "MyVector.h"

class QuanLyLichSu;

class ChartPage : public QWidget
{
    Q_OBJECT

public:
    explicit ChartPage(QuanLyLichSu* qlLichSu, QWidget* parent = nullptr);

private slots:
    void updateRevenueChart();
    void updateEmployeeChart();

private:
    void setupUI();
    void loadEmployeeList();

    // Tab Doanh thu
    void createRevenueChart(const MyVector<class LichSuCL>& caLamList);

    // Tab Nhân viên
    void createEmployeeChart(const MyVector<class LichSuCL>& caLamList);

    QTabWidget* tabWidget;

    // Tab Doanh thu
    QWidget* revenueTab;
    QChartView* revenueChartView;
    QComboBox* cmbEmployee;
    QDateEdit* dateFrom;
    QDateEdit* dateTo;
    QLabel* lblTotalRevenue;

    // Tab Nhân viên
    QWidget* employeeTab;
    QChartView* employeeChartView;
    QDateEdit* empDateFrom;
    QDateEdit* empDateTo;
    QLabel* lblTotalEmployee;

    QuanLyLichSu* qlLichSu;
};

#endif // CHARTPAGE_H
