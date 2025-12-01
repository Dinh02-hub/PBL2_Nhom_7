#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QMessageBox>

#include "ChartPage.h"
#include "QuanLyLichSu.h"
#include "LichSuCL.h"
using namespace std;

ChartPage::ChartPage(QuanLyLichSu* qlLichSu, QWidget* parent)
    : QWidget(parent), qlLichSu(qlLichSu)
{
    setupUI();
    loadEmployeeList();
    updateRevenueChart();
    updateEmployeeChart();
}

static QString formatCurrency(long long amount) {
    QString str = QString::number(amount);
    int n = str.length() - 3;
    while (n > 0) {
        str.insert(n, ".");
        n -= 3;
    }
    return str;
}

void ChartPage::setupUI()
{
    QVBoxLayout* mainLayout = new QVBoxLayout(this);

    // Tạo tab widget
    tabWidget = new QTabWidget();

    // ===== TAB DOANH THU =====
    revenueTab = new QWidget();
    QVBoxLayout* revenueLayout = new QVBoxLayout(revenueTab);

    // Panel điều khiển cho doanh thu
    QGroupBox* controlGroup = new QGroupBox("Tùy chọn doanh thu");
    QHBoxLayout* controlLayout = new QHBoxLayout(controlGroup);

    dateFrom = new QDateEdit();
    dateFrom->setDate(QDate::currentDate().addDays(-7));
    dateFrom->setDisplayFormat("dd/MM/yyyy");
    dateFrom->setFixedWidth(120);
    dateFrom->setStyleSheet(R"(
        QDateEdit {
            border: 1px solid #ccc;
            border-radius: 6px;
            padding: 6px;
            background-color: white;
        }
        QDateEdit:focus {
            border: 1px solid #777777;
        }
    )");

    dateTo = new QDateEdit();
    dateTo->setDate(QDate::currentDate());
    dateTo->setDisplayFormat("dd/MM/yyyy");
    dateTo->setFixedWidth(120);
    dateTo->setStyleSheet(R"(
        QDateEdit {
            border: 1px solid #ccc;
            border-radius: 6px;
            padding: 6px;
            background-color: white;
        }
        QDateEdit:focus {
            border: 1px solid #777777;
        }
    )");

    QPushButton* btnUpdateRevenue = new QPushButton("Cập nhật");
    btnUpdateRevenue->setStyleSheet(R"(
        QPushButton {
            background-color: white;
            color: black;
            border: 1px solid #CCCCCC;
            border-radius: 8px;
            padding: 8px 16px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #BBBBBB;
        }
        QPushButton:pressed {
            background-color: #BBBBBB;
        }
    )");

    controlLayout->addWidget(new QLabel("Từ:"));
    controlLayout->addWidget(dateFrom);
    controlLayout->addWidget(new QLabel("Đến:"));
    controlLayout->addWidget(dateTo);
    controlLayout->addWidget(btnUpdateRevenue);
    controlLayout->addStretch();

    // Thống kê doanh thu
    lblTotalRevenue = new QLabel("Tổng doanh thu: 0 VND");
    lblTotalRevenue->setStyleSheet("font-weight: bold; color: #2E8B57; font-size: 16px;");

    // Biểu đồ doanh thu
    revenueChartView = new QChartView();
    revenueChartView->setMinimumSize(600, 400);

    revenueLayout->addWidget(controlGroup);
    revenueLayout->addWidget(lblTotalRevenue);
    revenueLayout->addWidget(revenueChartView);

    // ===== TAB NHÂN VIÊN =====
    employeeTab = new QWidget();
    QVBoxLayout* employeeLayout = new QVBoxLayout(employeeTab);

    // Panel điều khiển cho nhân viên
    QGroupBox* empControlGroup = new QGroupBox("Tùy chọn nhân viên");
    QHBoxLayout* empControlLayout = new QHBoxLayout(empControlGroup);

    cmbEmployee = new QComboBox();
    cmbEmployee->addItem("Tất cả nhân viên");
    cmbEmployee->setStyleSheet(R"(
        QComboBox {
            border: 1px solid #ccc;
            border-radius: 6px;
            padding: 6px 12px;
            background-color: white;
        }
        QComboBox:focus {
            border: 1px solid #00A06B;
        }
        QComboBox QAbstractItemView {
            border: 1px solid #ccc;
            border-radius: 6px;
            background-color: white;
            selection-background-color: #00A06B;
        }
    )");

    empDateFrom = new QDateEdit();
    empDateFrom->setDate(QDate::currentDate().addDays(-7));
    empDateFrom->setDisplayFormat("dd/MM/yyyy");
    empDateFrom->setFixedWidth(120);
    empDateFrom->setStyleSheet(dateFrom->styleSheet());

    empDateTo = new QDateEdit();
    empDateTo->setDate(QDate::currentDate());
    empDateTo->setDisplayFormat("dd/MM/yyyy");
    empDateTo->setFixedWidth(120);
    empDateTo->setStyleSheet(dateTo->styleSheet());

    QPushButton* btnUpdateEmployee = new QPushButton("Cập nhật");
    btnUpdateEmployee->setStyleSheet(R"(
        QPushButton {
            background-color: white;
            color: black;
            border: 1px solid #CCCCCC;
            border-radius: 8px;
            padding: 8px 16px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #BBBBBB;
        }
        QPushButton:pressed {
            background-color: #BBBBBB;
        }
    )");

    empControlLayout->addWidget(new QLabel("Nhân viên:"));
    empControlLayout->addWidget(cmbEmployee);
    empControlLayout->addWidget(new QLabel("Từ:"));
    empControlLayout->addWidget(empDateFrom);
    empControlLayout->addWidget(new QLabel("Đến:"));
    empControlLayout->addWidget(empDateTo);
    empControlLayout->addWidget(btnUpdateEmployee);
    empControlLayout->addStretch();

    // Thống kê nhân viên
    lblTotalEmployee = new QLabel("Tổng doanh thu: 0 VND");
    lblTotalEmployee->setStyleSheet("font-weight: bold; color: #2E8B57; font-size: 16px;");

    // Biểu đồ nhân viên
    employeeChartView = new QChartView();
    employeeChartView->setMinimumSize(600, 400);

    employeeLayout->addWidget(empControlGroup);
    employeeLayout->addWidget(lblTotalEmployee);
    employeeLayout->addWidget(employeeChartView);

    // Thêm các tab vào tab widget
    tabWidget->addTab(revenueTab, "Doanh Thu");
    tabWidget->addTab(employeeTab, "Nhân Viên");

    mainLayout->addWidget(tabWidget);

    // Kết nối signals
    connect(btnUpdateRevenue, &QPushButton::clicked, this, &ChartPage::updateRevenueChart);
    connect(btnUpdateEmployee, &QPushButton::clicked, this, &ChartPage::updateEmployeeChart);
}

void ChartPage::loadEmployeeList()
{
    if (!qlLichSu) return;

    const auto& danhSach = qlLichSu->getDanhSachCaLam();

    MyVector<string> employees;
    for (size_t i = 0; i < danhSach.size(); i++) {
        string maNV = danhSach[i].getMaNV();
        bool found = false;
        for (size_t j = 0; j < employees.size(); j++) {
            if (employees[j] == maNV) {
                found = true;
                break;
            }
        }
        if (!found) {
            employees.push_back(maNV);
            cmbEmployee->addItem(QString::fromStdString(maNV));
        }
    }
}

void ChartPage::updateRevenueChart()
{
    if (!qlLichSu) {
        QMessageBox::warning(this, "Lỗi", "Không có dữ liệu quản lý lịch sử!");
        return;
    }

    if (dateFrom->date() > dateTo->date()) {
        QMessageBox::warning(this, "Lỗi", "Ngày bắt đầu phải nhỏ hơn ngày kết thúc!");
        return;
    }

    string fromDate = dateFrom->date().toString("dd/MM/yyyy").toStdString();
    string toDate = dateTo->date().toString("dd/MM/yyyy").toStdString();

    MyVector<LichSuCL> caLamList = qlLichSu->timCaLamTheoKhoangNgay(fromDate, toDate);

    if (caLamList.size() == 0) {
        auto chart = new QChart();
        chart->setTitle("Không có dữ liệu trong khoảng thời gian đã chọn");
        revenueChartView->setChart(chart);
        lblTotalRevenue->setText("Tổng doanh thu: 0 VND");
        return;
    }

    createRevenueChart(caLamList);
}

void ChartPage::updateEmployeeChart()
{
    if (!qlLichSu) {
        QMessageBox::warning(this, "Lỗi", "Không có dữ liệu quản lý lịch sử!");
        return;
    }

    if (empDateFrom->date() > empDateTo->date()) {
        QMessageBox::warning(this, "Lỗi", "Ngày bắt đầu phải nhỏ hơn ngày kết thúc!");
        return;
    }

    string fromDate = empDateFrom->date().toString("dd/MM/yyyy").toStdString();
    string toDate = empDateTo->date().toString("dd/MM/yyyy").toStdString();

    string selectedEmployee = "";
    if (cmbEmployee->currentIndex() > 0) {
        selectedEmployee = cmbEmployee->currentText().toStdString();
    }

    MyVector<LichSuCL> caLamList = qlLichSu->timCaLamTheoKhoangNgay(fromDate, toDate);

    if (!selectedEmployee.empty()) {
        MyVector<LichSuCL> filtered;
        for (size_t i = 0; i < caLamList.size(); i++) {
            if (caLamList[i].getMaNV() == selectedEmployee) {
                filtered.push_back(caLamList[i]);
            }
        }
        caLamList = filtered;
    }

    if (caLamList.size() == 0) {
        auto chart = new QChart();
        chart->setTitle("Không có dữ liệu trong khoảng thời gian đã chọn");
        employeeChartView->setChart(chart);
        lblTotalEmployee->setText("Tổng doanh thu: 0 VND");
        return;
    }

    createEmployeeChart(caLamList);
}

// ===== HÀM CHO TAB DOANH THU =====
void ChartPage::createRevenueChart(const MyVector<LichSuCL>& caLamList)
{
    // Gom nhóm theo ngày (đơn giản nhất)
    MyVector<string> dates;
    MyVector<long long> revenues;

    for (size_t i = 0; i < caLamList.size(); i++) {
        string date = qlLichSu->extractDateFromTime(caLamList[i].getThoiGianBatDau());
        long long revenue = caLamList[i].getTongDoanhThu();

        bool found = false;
        for (size_t j = 0; j < dates.size(); j++) {
            if (dates[j] == date) {
                revenues[j] += revenue;
                found = true;
                break;
            }
        }

        if (!found) {
            dates.push_back(date);
            revenues.push_back(revenue);
        }
    }

    auto barSet = new QBarSet("Doanh thu");
    barSet->setColor(QColor(65, 105, 225));

    QStringList categories;
    long long totalRevenue = 0;

    for (size_t i = 0; i < dates.size(); i++) {
        *barSet << revenues[i];
        categories << QString::fromStdString(dates[i]);
        totalRevenue += revenues[i];
    }

    auto series = new QBarSeries();
    series->append(barSet);

    auto chart = new QChart();
    chart->addSeries(series);
    chart->setTitle(QString("DOANH THU THEO NGÀY (%1 - %2)").arg(dateFrom->date().toString("dd/MM/yyyy")).arg(dateTo->date().toString("dd/MM/yyyy")));
    chart->setAnimationOptions(QChart::SeriesAnimations);

    auto axisX = new QBarCategoryAxis();
    axisX->append(categories);
    axisX->setTitleText("Ngày");
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    auto axisY = new QValueAxis();
    axisY->setLabelFormat("%'d VND");
    axisY->setTitleText("Doanh thu");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);

    revenueChartView->setChart(chart);
    lblTotalRevenue->setText(QString("Tổng doanh thu: %1 VND").arg(formatCurrency(totalRevenue)));
}

// ===== HÀM CHO TAB NHÂN VIÊN =====
void ChartPage::createEmployeeChart(const MyVector<LichSuCL>& caLamList)
{
    MyVector<string> employees;
    MyVector<long long> revenues;

    for (size_t i = 0; i < caLamList.size(); i++) {
        string maNV = caLamList[i].getMaNV();
        long long revenue = caLamList[i].getTongDoanhThu();

        bool found = false;
        for (size_t j = 0; j < employees.size(); j++) {
            if (employees[j] == maNV) {
                revenues[j] += revenue;
                found = true;
                break;
            }
        }

        if (!found) {
            employees.push_back(maNV);
            revenues.push_back(revenue);
        }
    }

    auto barSet = new QBarSet("Doanh thu");
    barSet->setColor(QColor(70, 130, 180));

    QStringList categories;
    long long totalRevenue = 0;

    for (size_t i = 0; i < employees.size(); i++) {
        *barSet << revenues[i];
        categories << QString::fromStdString(employees[i]);
        totalRevenue += revenues[i];
    }

    auto series = new QBarSeries();
    series->append(barSet);

    auto chart = new QChart();
    chart->addSeries(series);
    chart->setTitle(QString("DOANH THU THEO NHÂN VIÊN (%1 - %2)").arg(empDateFrom->date().toString("dd/MM/yyyy")).arg(empDateTo->date().toString("dd/MM/yyyy")));
    chart->setAnimationOptions(QChart::SeriesAnimations);

    auto axisX = new QBarCategoryAxis();
    axisX->append(categories);
    axisX->setTitleText("Mã nhân viên");
    chart->addAxis(axisX, Qt::AlignBottom);
    series->attachAxis(axisX);

    auto axisY = new QValueAxis();
    axisY->setLabelFormat("%'d VND");
    axisY->setTitleText("Doanh thu");
    chart->addAxis(axisY, Qt::AlignLeft);
    series->attachAxis(axisY);

    chart->legend()->setVisible(true);
    chart->legend()->setAlignment(Qt::AlignBottom);

    employeeChartView->setChart(chart);

    lblTotalEmployee->setText(QString("Tổng doanh thu: %1 VND").arg(formatCurrency(totalRevenue)));
}
