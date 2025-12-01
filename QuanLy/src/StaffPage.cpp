#include <QHeaderView>
#include <QLabel>
#include <QDebug>
#include <QLineEdit>
#include <QFrame>
#include <QFile>
#include <QCoreApplication>
#include <QBrush>
#include <QScrollBar>
#include <QPushButton>
#include <QMessageBox>

#include "StaffPage.h"
#include "DataLoader.h"
#include "EmployeeDialog.h"

using namespace std;

StaffPage::StaffPage(QuanLyNhanVien* qlNV, QWidget *parent)
    : QWidget(parent), qlNV(qlNV)
{
    QStringList headers = {"STT", "Mã NV", "Tên NV", "Chức vụ", "SĐT", "Mật khẩu", "Ca làm", "Chỉnh sửa"};

    // Tạo và cấu hình bảng
    staffTable = new QTableWidget(this);
    staffTable->setColumnCount(8);
    staffTable->setHorizontalHeaderLabels(headers);

    staffTable->verticalHeader()->setVisible(false);
    customizeScrollBar(staffTable);

    // Cấu hình cột - SỬA LẠI CHO ĐÚNG
    staffTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed); // STT
    staffTable->setColumnWidth(0, 50);

    staffTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed); // Mã NV
    staffTable->setColumnWidth(1, 80);

    staffTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch); // Tên NV

    staffTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed); // Chức vụ
    staffTable->setColumnWidth(3, 100);

    staffTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed); // SĐT
    staffTable->setColumnWidth(4, 90);

    staffTable->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Fixed); // Mật khẩu
    staffTable->setColumnWidth(5, 110);

    staffTable->horizontalHeader()->setSectionResizeMode(6, QHeaderView::Stretch); // Ca làm

    staffTable->horizontalHeader()->setSectionResizeMode(7, QHeaderView::Fixed);
    staffTable->setColumnWidth(7, 80); // hoặc 120 nếu bạn muốn rộng hơn

    // Cấu hình bảng
    staffTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    staffTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    staffTable->setAlternatingRowColors(false);
    staffTable->setShowGrid(false);
    staffTable->setStyleSheet(R"(
        QTableWidget {
            background-color: white;
            color: black;
            border: none;
        }
        QTableWidget::item {
            border-bottom: 1px solid #dcdcdc;
            padding: 4px;
        }
        QTableWidget::item:selected {
            background-color: #7eb4ff;
            color: black;
        }
        QTableWidget::item:selected:!active {
                background-color: white; /* khi mất focus thì nền trở lại trắng */
                color: black;
        }
    )");

    // Style cho header
    staffTable->horizontalHeader()->setStyleSheet(R"(
        QHeaderView::section {
            background-color: rgba(255, 156, 48, 0.6);
            padding: 6px;
            border: none;
            font-size: 13px;
            font-weight: bold;
            color: #3c434d;
        }
    )");

    // Layout chính
    int rowHeight = staffTable->verticalHeader()->defaultSectionSize();

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(8, 4, 8, 8);
    mainLayout->setSpacing(8);

    mainLayout->addWidget(createSearchBar());
    mainLayout->addSpacing(3 * rowHeight);
    mainLayout->addWidget(createHeaderWithAddButton());
    mainLayout->addSpacing(15);
    mainLayout->addWidget(staffTable);
    mainLayout->addSpacerItem(new QSpacerItem(20, 90, QSizePolicy::Minimum, QSizePolicy::Fixed));

    setLayout(mainLayout);

    // Load data
    QString filePath = getSourceDataPath();
    if (QFile::exists(filePath)) {
        loadStaffData(filePath);
    } else {
        qDebug() << "File không tồn tại:" << filePath;
        DataLoader::saveNhanVien(filePath.toStdString(), MyHashTable<string, NhanVien>());
    }
}

QString StaffPage::getSourceDataPath() {
    // Lấy thư mục chứa file exe đang chạy
    string sourcePath = DataLoader::getCorrectDataPath("nhanvien.csv");

    QString qSourcePath = QString::fromStdString(sourcePath);
    qDebug() << "Source data path:" << sourcePath;
    return qSourcePath;
}

// Hàm giảm tải sức làm việc của loadStaff
void StaffPage::insertNhanVienRow(int i, const NhanVien &nv) {
    int row = staffTable->rowCount();
    staffTable->insertRow(row);

    QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(i + 1));
    sttItem->setTextAlignment(Qt::AlignCenter);
    staffTable->setItem(row, 0, sttItem);

    staffTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(nv.getMaNV())));
    staffTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(nv.getHoTen())));
    staffTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(nv.getChucVu())));
    staffTable->setItem(row, 4, new QTableWidgetItem(QString::fromStdString(nv.getSDT())));
    staffTable->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(nv.getPassword())));

    QString caLamStr;
    const auto &caLams = nv.getDanhSachLam();
    for (size_t j = 0; j < caLams.size(); ++j) {
        if (j > 0) caLamStr += " | ";
        caLamStr += QString::fromStdString(caLams[j].toString());
    }
    staffTable->setItem(row, 6, new QTableWidgetItem(caLamStr));

    staffTable->setCellWidget(row, 7, createActionCell(row));
}

void StaffPage::loadStaffData(const QString &filePath)
{
    staffTable->setRowCount(0);
    MyHashTable<string, NhanVien> danhSachNV = DataLoader::loadNhanVien(filePath.toStdString());

    qlNV->getDanhSachNV() = danhSachNV;

    int row = 0;
    for (auto it = danhSachNV.begin(); it != danhSachNV.end(); ++it, ++row) {
        insertNhanVienRow(row, it->second);
    }
}

// Tạo cột chức năng xóa và chỉnh sửa nhân viên
QWidget* StaffPage::createActionCell(int row) {
    QWidget *actionWidget = new QWidget(this);
    QHBoxLayout *layout = new QHBoxLayout(actionWidget);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(4);

    QPushButton *deleteBtn = new QPushButton();
    deleteBtn->setIcon(QIcon(":/icons/galery/24x24@2/delete.png"));
    deleteBtn->setFixedSize(30, 30);
    deleteBtn->setStyleSheet(R"(
        QPushButton {
            border: none;
        }
        QPushButton:hover {
            background-color: #FF6A6A;
        }
    )");
    deleteBtn->setCursor(Qt::PointingHandCursor);
    deleteBtn->setToolTip("Xóa nhân viên");

    QPushButton *editBtn = new QPushButton();
    editBtn->setIcon(QIcon(":/icons/galery/24x24@2/edit.png"));
    editBtn->setFixedSize(30, 30);
    editBtn->setStyleSheet(R"(
        QPushButton {
            border: none;
        }
        QPushButton:hover {
            background-color: #99FFCC;
        }
    )");
    editBtn->setCursor(Qt::PointingHandCursor);
    editBtn->setToolTip("Chỉnh sửa nhân viên");

    layout->addWidget(deleteBtn);
    layout->addWidget(editBtn);
    layout->addStretch();

    // Gắn sự kiện
    connect(editBtn, &QPushButton::clicked, this, [=]() {
        // Lấy mã NV từ cột 1 của bảng
        QTableWidgetItem *maNVItem = staffTable->item(row, 1);
        if (maNVItem) {
            string maNV = maNVItem->text().toStdString();
            qDebug() << "Edit row" << row << "MaNV:" << QString::fromStdString(maNV);
            openEditEmployeeDialog(maNV);
        }
    });

    connect(deleteBtn, &QPushButton::clicked, this, [=]() {
        QMessageBox msgBox;
        msgBox.setWindowTitle("Thông báo xóa nhân viên");
        msgBox.setText("Bạn chắc chắn muốn xóa nhân viên này?");
        msgBox.setIcon(QMessageBox::Question);
        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
        msgBox.setDefaultButton(QMessageBox::No);

        QMessageBox::StandardButton reply = (QMessageBox::StandardButton)msgBox.exec();

        if (reply == QMessageBox::Yes) {
            QString maNV = staffTable->item(row, 1)->text();
            string maNVStr = maNV.toStdString();

            // Gọi hàm xóa trong quản lý
            if (qlNV->xoaNhanVien(maNVStr)) {
                staffTable->removeRow(row);
                qDebug() << "Da xoa nhan vien co ma:" << maNV;
            } else {
                qDebug() << "Khong tim thay nhan vien de xoa:" << maNV;
            }
        } else {
            qDebug() << "Huy xoa dong:" << row;
        }
    });

    return actionWidget;
}


// Thanh tìm kiếm
QWidget* StaffPage::createSearchBar() {
    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchLayout->setContentsMargins(8, 8, 8, 8);
    searchLayout->setSpacing(3);

    QLabel *iconLabel = new QLabel(this);
    iconLabel->setPixmap(QPixmap(":/icons/galery/24x24@2/search.png")
                             .scaled(16, 16, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    searchLayout->addWidget(iconLabel);

    QLineEdit *searchBar = new QLineEdit(this);
    searchBar->setPlaceholderText("Tìm kiếm tại đây (nhập Mã hoặc Tên)...");

    // Giữ nguyên style bạn đang có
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

    connect(searchBar, &QLineEdit::returnPressed, this, [=]() {
        searchStaff(searchBar->text().trimmed());
    });

    return searchWidget;
}

// Hàm tìm kiếm nhân viên
void StaffPage::searchStaff(const QString &keyword)
{
    if (keyword.isEmpty()) {
        QString filePath = getSourceDataPath();
        loadStaffData(filePath);
        return;
    }

    staffTable->setRowCount(0);

    NhanVien* nvTheoMa = qlNV->timNhanVienTheoMa(keyword.toStdString());
    if (nvTheoMa) {
        insertNhanVienRow(0, *nvTheoMa);
        return;
    }

    MyVector<NhanVien*> ketQuaTen = qlNV->timNhanVienTheoTen(keyword.toStdString());
    if (ketQuaTen.size() > 0) {
        for (int i = 0; i < ketQuaTen.size(); ++i) {
            insertNhanVienRow(i, *ketQuaTen[i]);
        }
    } else {
        QMessageBox msgBox;
        msgBox.setWindowTitle("Thông báo tìm kiếm nhân viên");
        msgBox.setText("Không tìm thấy nhân viên nào phù hợp với từ khóa bạn đã nhập.");
        msgBox.setIcon(QMessageBox::Information);
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.setDefaultButton(QMessageBox::Ok);
        msgBox.exec();
    }
}

// Hàm chỉnh sửa thanh trượt ngang và dọc
void StaffPage::customizeScrollBar(QTableWidget* table) {
    table->horizontalScrollBar()->setStyleSheet(R"(
        QScrollBar:horizontal {
            border: none;
            background: #f0f0f0;
            height: 10px;
            margin: 0px;
            border-radius: 5px;
        }
        QScrollBar::handle:horizontal {
            background: #c0c0c0;
            min-width: 20px;
            border-radius: 5px;
        }
        QScrollBar::handle:horizontal:hover {
            background: #a0a0a0;
        }
        QScrollBar::add-line:horizontal, QScrollBar::sub-line:horizontal,
        QScrollBar::add-page:horizontal, QScrollBar::sub-page:horizontal {
            background: none;
            width: 0px;
        }
    )");

    table->verticalScrollBar()->setStyleSheet(R"(
        QScrollBar:vertical {
            border: none;
            background: #f0f0f0;
            width: 10px;
            margin: 0px;
            border-radius: 5px;
        }
        QScrollBar::handle:vertical {
            background: #c0c0c0;
            min-height: 20px;
            border-radius: 5px;
        }
        QScrollBar::handle:vertical:hover {
            background: #a0a0a0;
        }
        QScrollBar::add-line:vertical, QScrollBar::sub-line:vertical,
        QScrollBar::add-page:vertical, QScrollBar::sub-page:vertical {
            background: none;
            height: 0px;
        }
    )");
}

QWidget* StaffPage::createHeaderWithAddButton() {
    QWidget *headerWidget = new QWidget(this);
    QHBoxLayout *headerLayout = new QHBoxLayout(headerWidget);
    headerLayout->setContentsMargins(6, 2, 6, 2);
    headerLayout->setSpacing(6);

    QLabel *titleLabel = new QLabel("Danh sách nhân viên");
    titleLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #333;");

    QPushButton *addButton = new QPushButton("+ Thêm nhân viên");
    addButton->setObjectName("btnThemNhanVien");
    addButton->setCursor(Qt::PointingHandCursor);
    addButton->setFixedHeight(28);
    addButton->setFixedWidth(130);
    addButton->setStyleSheet(R"(
        QPushButton {
            background-color: #00A06B;
            color: white;
            border-radius: 6px;
            padding: 4px 10px;
            font-size: 13px;
            font-weight: 500;
        }
        QPushButton:hover {
            background-color: #67BF7F;
        }
    )");

    headerLayout->addWidget(titleLabel);
    headerLayout->addStretch();
    headerLayout->addWidget(addButton);

    connect(addButton, &QPushButton::clicked, this, [=]() {
        qDebug() << "Nut Them nhan vien duoc nhan!";
        openAddEmployeeDialog();
    });

    return headerWidget;
}

// Hàm tạo bảng cập nhật và thêm mới nhân viên
void StaffPage::openEditEmployeeDialog(const string& maNV) {
    NhanVien* nv = qlNV->timNhanVienTheoMa(maNV);
    if (nv) {
        EmployeeDialog *dialog = new EmployeeDialog(this, EmployeeDialog::CAP_NHAT, nv, qlNV);
        connect(dialog, &EmployeeDialog::finished, this, [=](int result) {
            if (result == QDialog::Accepted) {
                for (int row = 0; row < staffTable->rowCount(); ++row) {
                    QTableWidgetItem *maNVItem = staffTable->item(row, 1);
                    if (maNVItem && maNVItem->text().toStdString() == maNV) {
                        staffTable->item(row, 2)->setText(QString::fromStdString(nv->getHoTen()));
                        staffTable->item(row, 3)->setText(QString::fromStdString(nv->getChucVu()));
                        staffTable->item(row, 4)->setText(QString::fromStdString(nv->getSDT()));
                        staffTable->item(row, 5)->setText(QString::fromStdString(nv->getPassword()));

                        QString caLamStr;
                        const auto &caLams = nv->getDanhSachLam();
                        for (size_t j = 0; j < caLams.size(); ++j) {
                            if (j > 0) caLamStr += " | ";
                            caLamStr += QString::fromStdString(caLams[j].toString());
                        }
                        staffTable->item(row, 6)->setText(caLamStr);

                        qDebug() << "[StaffPage] Da cap nhat truc tiep cho dong" << row << "cho nhan vien" << QString::fromStdString(maNV);
                        break;
                    }
                }

                string filePath = getSourceDataPath().toStdString();
                DataLoader::saveNhanVien(filePath, qlNV->getDanhSachNV());

                QMessageBox successBox(this);
                successBox.setWindowTitle("Thành công");
                successBox.setText("Đã cập nhật thông tin nhân viên!");
                successBox.setIcon(QMessageBox::Information);
                successBox.setStyleSheet("QLabel { color: black; } QMessageBox { background-color: white; } QPushButton { background-color: #00A06B; color: white; border: none; padding: 5px 10px; border-radius: 4px; }");
                successBox.exec();
            }
            dialog->deleteLater();
        });
        dialog->exec();
    } else {
        QMessageBox errorBox(this);
        errorBox.setWindowTitle("Lỗi");
        errorBox.setText("Không tìm thấy nhân viên!");
        errorBox.setIcon(QMessageBox::Warning);
        errorBox.setStyleSheet("QLabel { color: black; } QMessageBox { background-color: white; } QPushButton { background-color: gray; color: white; border: none; padding: 5px 10px; border-radius: 4px; }");
        errorBox.exec();
    }
}

void StaffPage::openAddEmployeeDialog() {
    EmployeeDialog *dialog = new EmployeeDialog(this, EmployeeDialog::THEM_MOI, nullptr, qlNV);
    connect(dialog, &EmployeeDialog::finished, this, [=](int result) {
        if (result == QDialog::Accepted) {
            MyHashTable<string, NhanVien>& danhSach = qlNV->getDanhSachNV();
            if (!danhSach.empty()) {
                string maTiepTheo = qlNV->taoMaNVTuDong();
                string maMoiNhat = "NV" + to_string(stoi(maTiepTheo.substr(2)) - 1);

                NhanVien* nvMoi = danhSach.find(maMoiNhat);
                if (nvMoi != nullptr) {
                    int newRow = staffTable->rowCount();
                    insertNhanVienRow(newRow, *nvMoi);
                    qDebug() << "Da them nhan vien moi:" << maMoiNhat.c_str() << "vao dong" << newRow;
                }
            }

            string filePath = getSourceDataPath().toStdString();
            DataLoader::saveNhanVien(filePath, qlNV->getDanhSachNV());

            QMessageBox successBox(this);
            successBox.setWindowTitle("Thành công");
            successBox.setText("Đã thêm nhân viên mới!");
            successBox.setIcon(QMessageBox::Information);
            successBox.setStyleSheet("QLabel { color: black; } QMessageBox { background-color: white; } QPushButton { background-color: #00A06B; color: white; border: none; padding: 5px 10px; border-radius: 4px; }");
            successBox.exec();
        }
        dialog->deleteLater();
    });
    dialog->exec();
}
