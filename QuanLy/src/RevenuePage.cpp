#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QHeaderView>
#include <QScrollBar>
#include <QLocale>
#include <QMessageBox>
#include <QSignalMapper>

#include "HoaDonDetailDialog.h"
#include "LichSuCL.h"
#include "RevenuePage.h"

using namespace std;

string qStringToString(const QString& qs) {
    return qs.toStdString();
}

QString stringToQString(const string& s) {
    return QString::fromStdString(s);
}

string qDateToString(const QDate& date) {
    return date.toString("dd-MM-yyyy").toStdString();
}

RevenuePage::RevenuePage(QuanLyMonAn* qlMonAn, QuanLyLichSu* qlLichSu, QWidget* parent)
    : QWidget(parent), qlLichSu(qlLichSu) {

    setupUI();
    updateEmployeeFilter();
    loadRevenueData();
}

void RevenuePage::setupUI() {
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(8, 4, 8, 8);
    mainLayout->setSpacing(8);

    mainLayout->addWidget(createSearchBar());
    mainLayout->addWidget(createHeaderWithFilters());

    setupTable();
    mainLayout->addWidget(revenueTable);

    setLayout(mainLayout);
}



void RevenuePage::setupTable() {
    QStringList headers = {"STT", "Bắt đầu", "Kết thúc", "Mã NV", "Tổng doanh thu", "Chi tiết"};
    revenueTable = new QTableWidget(this);
    revenueTable->setColumnCount(6);
    revenueTable->setHorizontalHeaderLabels(headers);
    revenueTable->verticalHeader()->setVisible(false);

    // Cấu hình cột
    revenueTable->setColumnWidth(0, 50);
    revenueTable->setColumnWidth(1, 230);
    revenueTable->setColumnWidth(2, 230);
    revenueTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Interactive);
    revenueTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Stretch);
    revenueTable->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Interactive);

    revenueTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    revenueTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    revenueTable->setFrameShape(QFrame::NoFrame);

    revenueTable->setStyleSheet(R"(
        QTableWidget {
            border: none;
            background-color: white;
        }
        QHeaderView::section {
            background-color: #339966;
            padding: 8px;
            border: none;
            font-weight: bold;
            color: #333333;
        }
    )");

    customizeScrollBar(revenueTable);
}

QWidget* RevenuePage::createSearchBar() {
    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchLayout->setContentsMargins(8, 8, 8, 8);
    searchLayout->setSpacing(3);

    QLabel *iconLabel = new QLabel(this);
    iconLabel->setPixmap(QPixmap(":/icons/galery/24x24@2/search.png")
                             .scaled(24, 24, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    searchLayout->addWidget(iconLabel);

    searchBar = new QLineEdit(this);
    searchBar->setPlaceholderText("Tìm kiếm tại đây (nhập ngày hoặc mã nhân viên)...");

    searchBar->setStyleSheet(R"(
        QLineEdit {
            border: 1px solid #ccc;
            border-radius: 16px;
            padding: 6px 12px;
            font-size: 14px;
            background-color: white;
            color: black;
        }
        QLineEdit:focus {
            border: 1px solid #1778ff;
        }
    )");

    searchLayout->addWidget(searchBar);
    searchLayout->setStretch(1, 1);

    QWidget *searchWidget = new QWidget(this);
    searchWidget->setLayout(searchLayout);

    connect(searchBar, &QLineEdit::returnPressed, this, &RevenuePage::searchRevenue);

    return searchWidget;
}

QWidget* RevenuePage::createHeaderWithFilters() {
    QWidget *headerWidget = new QWidget();
    QVBoxLayout *mainLayout = new QVBoxLayout(headerWidget); // Đổi sang QVBoxLayout

    // Tiêu đề
    QLabel *titleLabel = new QLabel("Danh Sách Doanh Thu");
    titleLabel->setStyleSheet("font-size: 16px; font-weight: bold; text-decoration: underline;");
    mainLayout->addWidget(titleLabel);

    // Layout cho các bộ lọc
    QHBoxLayout *filterLayout = new QHBoxLayout();

    // Bộ lọc thời gian
    dateFromFilter = new QDateEdit();
    dateFromFilter->setCalendarPopup(true);
    dateFromFilter->setDate(QDate::currentDate().addDays(-30));
    dateFromFilter->setFixedSize(120, 40);
    dateFromFilter->setStyleSheet(R"(
        QDateEdit {
            border: 1px solid #CCCCCC;
            border-radius: 14px;
            padding: 4px;
            background-color: white;
        }
        QDateEdit:hover {
            border: 1px solid #888888;
        }
        QDateEdit::drop-down {
            subcontrol-origin: padding;
            subcontrol-position: top right;
            width: 20px;
            color: black;
            border-left: 1px solid #ccc;
        }

        QCalendarWidget {
            background-color: white;
        }
        QCalendarWidget QToolButton {
            color: black;
            font-weight: bold;
        }
        QCalendarWidget QMenu {
            background-color: white;
        }
    )");

    dateToFilter = new QDateEdit();
    dateToFilter->setCalendarPopup(true);
    dateToFilter->setDate(QDate::currentDate());
    dateToFilter->setFixedSize(120, 40);
    dateToFilter->setStyleSheet(dateFromFilter->styleSheet());

    QPushButton *dateFilterBtn = new QPushButton("Lọc");
    dateFilterBtn->setFixedSize(60, 40);
    dateFilterBtn->setStyleSheet(R"(
        QPushButton {
            background-color: white;
            color: #363636;
            border: 1px solid #777777;
            font-weight : bold;
            border-radius: 10px;
            font-weight: 500;
        }
        QPushButton:hover {
            background-color: #BBBBBB;
        }
        QPushButton:pressed {
            background-color: #BBBBBB;
        }
    )");

    // Bộ lọc nhân viên
    employeeFilter = new QComboBox();
    employeeFilter->setEditable(true);
    employeeFilter->setPlaceholderText("Tổng số NV: 10 - VD: NV001");
    employeeFilter->setFixedSize(200, 40);
    employeeFilter->setStyleSheet(R"(
        QComboBox {
            border: 1px solid #CCCCCC;
            border-radius: 14px;
            padding: 4px;
            background-color: white;
        }
        QComboBox:hover {
            border: 1px solid #888888;
        }
        QComboBox::drop-down {
            subcontrol-origin: padding;
            subcontrol-position: center right;
            width: 25px;
            border-left: 1px solid #CCCCCC;
            border-top-right-radius: 14px;
            border-bottom-right-radius: 14px;
            background-color: white;
        }
    )");

    QPushButton *empFilterBtn = new QPushButton("Lọc");
    empFilterBtn->setFixedSize(60, 40);
    empFilterBtn->setStyleSheet(dateFilterBtn->styleSheet());

    // THÊM NÚT LÀM MỚI
    QPushButton *refreshBtn = new QPushButton("Làm mới");
    refreshBtn->setFixedSize(80, 40);
    refreshBtn->setStyleSheet(R"(
        QPushButton {
            background-color: #009999;
            color: white;
            border: none;
            border-radius: 10px;
            font-weight: bold;
        }
        QPushButton:hover {
            background-color: #33CCCC;
        }
    )");

    // Thêm các widget vào filterLayout
    filterLayout->addWidget(new QLabel("Từ:"));
    filterLayout->addWidget(dateFromFilter);
    filterLayout->addWidget(new QLabel("Đến:"));
    filterLayout->addWidget(dateToFilter);
    filterLayout->addWidget(dateFilterBtn);
    filterLayout->addSpacing(20); // Khoảng cách
    filterLayout->addWidget(new QLabel("NV:"));
    filterLayout->addWidget(employeeFilter);
    filterLayout->addWidget(empFilterBtn);
    filterLayout->addStretch();
    filterLayout->addWidget(refreshBtn);
    filterLayout->addStretch();

    mainLayout->addLayout(filterLayout);

    connect(dateFilterBtn, &QPushButton::clicked, this, &RevenuePage::filterByDate);
    connect(empFilterBtn, &QPushButton::clicked, this, &RevenuePage::filterByEmployee);
    connect(refreshBtn, &QPushButton::clicked, this, &RevenuePage::loadRevenueData);

    return headerWidget;
}

void RevenuePage::loadRevenueData()
{
    try {
        currentData = qlLichSu->getDanhSachCaLam();

        revenueTable->setRowCount(0);

        long long tongDoanhThu = 0;
        int count = 0;

        for (int i = 0; i < currentData.size(); i++) {
            const LichSuCL& caLam = currentData[i];

            insertRevenueRow(count,
                             formatDateTime(QString::fromStdString(caLam.getThoiGianBatDau())),
                             formatDateTime(QString::fromStdString(caLam.getThoiGianKetThuc())),
                             QString::fromStdString(caLam.getMaNV()),
                             caLam.getTongDoanhThu());
            tongDoanhThu += caLam.getTongDoanhThu();
            count++;
        }

        updateEmployeeFilter();

        qDebug() << "Da tai " << count << " ca lam. Tong doanh thu: " << tongDoanhThu;

    } catch (const exception& e) {
        QMessageBox::critical(this, "Loi", QString("Khong the tai du lieu doanh thu: %1").arg(e.what()));
    }
}

void RevenuePage::updateEmployeeFilter()
{
    employeeFilter->clear();
    employeeFilter->addItem("Tất cả");

    QSet<QString> uniqueEmployees;
    for (int i = 0; i < currentData.size(); i++) {
        uniqueEmployees.insert(QString::fromStdString(currentData[i].getMaNV()));
    }

    for (const QString& emp : uniqueEmployees) {
        employeeFilter->addItem(emp);
    }

    employeeFilter->setPlaceholderText(QString("Tổng số NV: %1 - VD: NV001").arg(uniqueEmployees.size()));
}

void RevenuePage::insertRevenueRow(int row, const QString& startTime, const QString& endTime,
                                   const QString& employee, long long revenue) {
    revenueTable->insertRow(row);

    revenueTable->setItem(row, 0, new QTableWidgetItem(QString::number(row + 1))); // STT
    revenueTable->setItem(row, 1, new QTableWidgetItem(startTime)); // Thời gian bắt đầu
    revenueTable->setItem(row, 2, new QTableWidgetItem(endTime)); // Thời gian kết thúc
    revenueTable->setItem(row, 3, new QTableWidgetItem(employee)); // Mã nhân viên
    revenueTable->setItem(row, 4, new QTableWidgetItem(formatCurrency(revenue))); // Tổng doanh thu
    revenueTable->setCellWidget(row, 5, createDetailCell(row)); // Nút xem chi tiết
}

QWidget* RevenuePage::createDetailCell(int row)
{
    QPushButton *detailBtn = new QPushButton("Xem");
    detailBtn->setFixedSize(60, 25);
    detailBtn->setStyleSheet(R"(
        QPushButton {
            background-color: #28a745;
            color: white;
            border-radius: 4px;
            font-weight: 500;
        }
        QPushButton:hover {
            background-color: #218838;
        }
        QPushButton:pressed {
            background-color: #1e7e34;
        }
    )");
    detailBtn->setCursor(Qt::PointingHandCursor);
    detailBtn->setToolTip("Xem danh sách hóa đơn của ca làm này");

    // KẾT NỐI ĐẾN viewDetailHoaDon
    connect(detailBtn, &QPushButton::clicked, this, [this, row]() {
        viewDetailHoaDon(row);
    });

    return detailBtn;
}

QString RevenuePage::formatCurrency(long long amount) {
    QLocale locale(QLocale::Vietnamese);
    return locale.toString(amount) + " VND";
}

void RevenuePage::searchRevenue() {
    QString keyword = searchBar->text().trimmed();

    if (keyword.isEmpty()) {
        loadRevenueData();
        return;
    }

    revenueTable->setRowCount(0);
    int count = 0;

    // Sử dụng hàm từ QuanLyLichSu
    MyVector<LichSuCL> ketQua;

    // Kiểm tra xem keyword là mã NV hay ngày
    if (keyword.startsWith("NV")) {
        // Tìm theo nhân viên
        ketQua = qlLichSu->timCaLamTheoNhanVien(keyword.toStdString());
    } else {
        // Tìm theo thời gian (giả sử keyword là ngày)
        // Hoặc có thể dùng tìm kiếm tổng hợp
        MyVector<LichSuCL> allData = qlLichSu->getDanhSachCaLam();
        for (int i = 0; i < allData.size(); i++) {
            const LichSuCL& caLam = allData[i];
            string thoiGian = caLam.getThoiGianBatDau();
            if (thoiGian.find(keyword.toStdString()) != string::npos) {
                ketQua.push_back(caLam);
            }
        }
    }

    // Hiển thị kết quả
    for (int i = 0; i < ketQua.size(); i++) {
        const LichSuCL& caLam = ketQua[i];
        insertRevenueRow(count,
                         formatDateTime(QString::fromStdString(caLam.getThoiGianBatDau())),
                         formatDateTime(QString::fromStdString(caLam.getThoiGianKetThuc())),
                         QString::fromStdString(caLam.getMaNV()),
                         caLam.getTongDoanhThu());
        count++;
    }

    if (count == 0) {
        QMessageBox::information(this, "Thông báo", "Không tìm thấy ca làm nào phù hợp.");
    }
}

void RevenuePage::filterByDate()
{
    QDate fromDate = dateFromFilter->date();
    QDate toDate = dateToFilter->date();


    if (fromDate > toDate) {
        QMessageBox::warning(this, "Lỗi", "Ngày bắt đầu không thể lớn hơn ngày kết thúc!");
        return;
    }

    revenueTable->setRowCount(0);
    int count = 0;

    for (int i = 0; i < currentData.size(); i++) {
        const LichSuCL& caLam = currentData[i];
        QString dateStr = QString::fromStdString(caLam.getThoiGianBatDau()).split(' ')[1];
        QDate caDate = QDate::fromString(dateStr, "dd/MM/yyyy");

        if (caDate >= fromDate && caDate <= toDate) {
            insertRevenueRow(count++,
                             QString::fromStdString(caLam.getThoiGianBatDau()),
                             QString::fromStdString(caLam.getThoiGianKetThuc()),
                             QString::fromStdString(caLam.getMaNV()),
                             caLam.getTongDoanhThu());
        }
    }

    if (count == 0) {
        QMessageBox::information(this, "Thông báo", "Không có ca làm nào trong khoảng thời gian này.");
    } else {
        qDebug() << "Loc theo ngay: Tim thay " << count << " ca lam";
    }
}

void RevenuePage::filterByEmployee()
{
    QString selectedEmp = employeeFilter->currentText();

    revenueTable->setRowCount(0);
    int count = 0;

    for (int i = 0; i < currentData.size(); i++) {
        const LichSuCL& caLam = currentData[i];
        QString emp = QString::fromStdString(caLam.getMaNV());

        if (selectedEmp == "Tất cả" || emp == selectedEmp) {
            insertRevenueRow(count++,
                             QString::fromStdString(caLam.getThoiGianBatDau()),
                             QString::fromStdString(caLam.getThoiGianKetThuc()),
                             emp,
                             caLam.getTongDoanhThu());
        }
    }

    qDebug() << "Loc theo NV: Tim thay " << count << " ca lam cua NV " << selectedEmp;
}

void RevenuePage::customizeScrollBar(QTableWidget* table) {
    // Giữ nguyên customizeScrollBar từ code cũ
    table->horizontalScrollBar()->setStyleSheet(R"(
        QScrollBar:horizontal {
            border: none; background: #f0f0f0; height: 10px; margin: 0px; border-radius: 5px;
        }
        QScrollBar::handle:horizontal {
            background: #c0c0c0; min-width: 20px; border-radius: 5px;
        }
        QScrollBar::handle:horizontal:hover { background: #a0a0a0; }
    )");

    table->verticalScrollBar()->setStyleSheet(R"(
        QScrollBar:vertical {
            border: none; background: #f0f0f0; width: 10px; margin: 0px; border-radius: 5px;
        }
        QScrollBar::handle:vertical {
            background: #c0c0c0; min-height: 20px; border-radius: 5px;
        }
        QScrollBar::handle:vertical:hover { background: #a0a0a0; }
    )");
}

QString RevenuePage::formatDateTime(const QString& dateTimeStr) {
    QStringList parts = dateTimeStr.split(' ');
    if (parts.size() == 2) {
        return parts[0] + " | " + parts[1];
    }
    return dateTimeStr;
}

void RevenuePage::viewDetailHoaDon(int row)
{
    // Kiểm tra index hợp lệ
    if (row < 0 || row >= currentData.size()) {
        QMessageBox::warning(this, "Lỗi", "Không tìm thấy thông tin ca làm!");
        return;
    }

    // Lấy thông tin ca làm
    const LichSuCL& caLam = currentData[row];
    QL_DSHoaDon* qlHoaDon = caLam.getQLHoaDon();

    // Kiểm tra con trỏ QL_DSHoaDon
    if (!qlHoaDon) {
        QMessageBox::warning(this, "Thông báo",
                             "Không có dữ liệu hóa đơn cho ca làm này!\n\n"
                             "Ca làm có thể chưa có hóa đơn nào được tạo.");
        return;
    }

    // Kiểm tra có hóa đơn không
    if (qlHoaDon->getDSHoaDon().size() == 0) {
        QMessageBox::information(this, "Thông báo",
                                 QString("Ca làm này chưa có hóa đơn nào!\n\n"
                                         "Thời gian: %1 → %2\n"
                                         "Nhân viên: %3")
                                     .arg(formatDateTime(QString::fromStdString(caLam.getThoiGianBatDau())))
                                     .arg(formatDateTime(QString::fromStdString(caLam.getThoiGianKetThuc())))
                                     .arg(QString::fromStdString(caLam.getMaNV())));
        return;
    }

    // Tạo tiêu đề cho dialog
    QString title = QString("Danh Sách Hóa Đơn - Ca Làm [%1]")
                        .arg(QString::fromStdString(caLam.getMaNV()));

    // Mở dialog chứa HoaDonPage
    try {
        HoaDonDetailDialog *dialog = new HoaDonDetailDialog(qlHoaDon, title, this);
        dialog->setModal(true); // Đặt dialog là modal
        dialog->exec();
        dialog->deleteLater();

        qDebug() << "Da mo dialog hoa don cho ca lam:" << QString::fromStdString(caLam.getMaNV());
    } catch (const exception& e) {
        QMessageBox::critical(this, "Lỗi",
                              QString("Không thể mở danh sách hóa đơn!\n\nLỗi: %1").arg(e.what()));
    }
}
