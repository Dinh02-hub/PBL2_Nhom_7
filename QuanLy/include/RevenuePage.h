#pragma once

#include <QWidget>
#include <QTableWidget>
#include <QLineEdit>
#include <QDateEdit>
#include <QComboBox>
#include <QPushButton>
#include "QuanLyLichSu.h"
#include "LichSuCL.h"
#include "HoaDonDetailDialog.h"

class RevenuePage : public QWidget
{
    Q_OBJECT

public:
    explicit RevenuePage(QuanLyMonAn* qlMonAn = nullptr, QuanLyLichSu* qlLichSu = nullptr, QWidget* parent = nullptr);

private slots:
    void loadRevenueData();
    void searchRevenue();
    void filterByDate();
    void filterByEmployee();
    void viewDetailHoaDon(int row);

private:
    QTableWidget* revenueTable = nullptr;
    QLineEdit* searchBar = nullptr;
    QDateEdit* dateFromFilter = nullptr;
    QDateEdit* dateToFilter = nullptr;
    QComboBox* employeeFilter = nullptr;
    QuanLyLichSu* qlLichSu;
    QL_DSHoaDon* qlHoaDon;
    MyVector<LichSuCL> currentData;

    void setupUI();
    void setupTable();
    QWidget* createHeaderWithFilters();
    QWidget* createSearchBar();
    void insertRevenueRow(int row, const QString& startTime, const QString& endTime,
                          const QString& employee, long long revenue);
    QWidget* createDetailCell(int row);
    void customizeScrollBar(QTableWidget* table);
    QString formatCurrency(long long amount);
    void updateEmployeeFilter();
    QString formatDateTime(const QString& dateTimeStr);
};
