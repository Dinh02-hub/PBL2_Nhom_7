#include <QHeaderView>
#include <QDebug>
#include <QFrame>
#include <QFile>
#include <QCoreApplication>
#include <QBrush>
#include <QScrollBar>
#include <QPushButton>
#include <QMessageBox>
#include <QDir>

#include "FoodPage.h"
#include "DataLoader.h"
#include "ImageLoader.h"
#include "FoodDialog.h"

FoodPage::FoodPage(QuanLyMonAn* qlMA, QWidget *parent)
    : QWidget(parent), qlMA(qlMA)
{
    QStringList headers = {"STT", "Mã món", "Tên món", "Loại", "Giá món", "Tên ảnh", "Chỉnh sửa"};

    // Tạo và cấu hình bảng
    foodTable = new QTableWidget(this);
    foodTable->setColumnCount(7);
    foodTable->setHorizontalHeaderLabels(headers);
    foodTable->verticalHeader()->setVisible(false);

    customizeScrollBar(foodTable);

    // Cấu hình cột
    foodTable->horizontalHeader()->setSectionResizeMode(0, QHeaderView::Fixed); // STT
    foodTable->setColumnWidth(0, 45);

    foodTable->horizontalHeader()->setSectionResizeMode(1, QHeaderView::Fixed); // Mã món
    foodTable->setColumnWidth(1, 80);

    foodTable->horizontalHeader()->setSectionResizeMode(2, QHeaderView::Stretch); // Tên món

    foodTable->horizontalHeader()->setSectionResizeMode(3, QHeaderView::Fixed); // Loại
    foodTable->setColumnWidth(3, 100);

    foodTable->horizontalHeader()->setSectionResizeMode(4, QHeaderView::Fixed); // Giá món
    foodTable->setColumnWidth(4, 100);

    foodTable->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Fixed); // Tên ảnh
    foodTable->setColumnWidth(5, 200);

    foodTable->horizontalHeader()->setSectionResizeMode(5, QHeaderView::Fixed); // Chỉnh sửa
    foodTable->setColumnWidth(6, 100);

    // Cấu hình bảng
    foodTable->setSelectionBehavior(QAbstractItemView::SelectRows);
    foodTable->setEditTriggers(QAbstractItemView::NoEditTriggers);
    foodTable->setAlternatingRowColors(false);
    foodTable->setShowGrid(false);
    foodTable->setStyleSheet(R"(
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
                background-color: white;
                color: black;
        }
    )");

    // Style cho header
    foodTable->horizontalHeader()->setStyleSheet(R"(
        QHeaderView::section {
            background-color: rgba(245, 198, 0, 0.5);
            padding: 6px;
            border: none;
            font-size: 13px;
            font-weight: bold;
            color: black;
        }
    )");

    // Layout chính
    int rowHeight = foodTable->verticalHeader()->defaultSectionSize();

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(8, 4, 8, 8);
    mainLayout->setSpacing(8);

    mainLayout->addWidget(createSearchBar());
    mainLayout->addSpacing(3 * rowHeight);
    mainLayout->addWidget(createHeaderWithAddButton());
    mainLayout->addSpacing(15);
    mainLayout->addWidget(foodTable);
    mainLayout->addSpacerItem(new QSpacerItem(20, 90, QSizePolicy::Minimum, QSizePolicy::Fixed));

    setLayout(mainLayout);

    // Load data
    QString filePath = DataLoader::getCorrectDataPathQ("monan.csv");
    if (QFile::exists(filePath)) {
        loadFoodData(filePath);
    } else {
        qDebug() << "File không tồn tại:" << filePath;
        DataLoader::saveMonAn(filePath.toStdString(), MyHashTable<string, MonAn>());
    }
}


void FoodPage::insertMonAnRow(int rowIndex, const MonAn& monAn) {
    string maMon = monAn.get_MaMon();
    int row = foodTable->rowCount();
    foodTable->insertRow(row);

    QTableWidgetItem *sttItem = new QTableWidgetItem(QString::number(row + 1));
    sttItem->setTextAlignment(Qt::AlignCenter);
    foodTable->setItem(row, 0, sttItem);
    foodTable->setItem(row, 1, new QTableWidgetItem(QString::fromStdString(monAn.get_MaMon())));
    foodTable->setItem(row, 2, new QTableWidgetItem(QString::fromStdString(monAn.get_TenMon())));
    foodTable->setItem(row, 3, new QTableWidgetItem(QString::fromStdString(monAn.get_LoaiMon())));

    // Định dạng giá với dấu phân cách hàng nghìn
    QString giaStr = formatGiaMon(monAn.get_GiaMon());

    QTableWidgetItem *giaItem = new QTableWidgetItem(giaStr);
    giaItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
    foodTable->setItem(row, 4, giaItem);

    string tenFileAnh = tenAnh.find(maMon) ? *tenAnh.find(maMon) : "chưa có ảnh";
    foodTable->setItem(row, 5, new QTableWidgetItem(QString::fromStdString(tenFileAnh)));

    foodTable->setCellWidget(row, 6, createActionCell(row));
}

void FoodPage::loadFoodData(const QString &filePath) {
    foodTable->setRowCount(0);

    qDebug() << "BEFORE: tenAnh size:" << tenAnh.size();

    ImageLoader::loadForHash("anhmon.csv", tenAnh);

    qDebug() << "AFTER: tenAnh size:" << tenAnh.size();

    // DEBUG: In tất cả ảnh trong tenAnh
    qDebug() << "=== CONTENT OF TENANH ===";
    for (auto it = tenAnh.begin(); it != tenAnh.end(); ++it) {
        qDebug() << QString::fromStdString(it->first) << "->" << QString::fromStdString(it->second);
    }

    MyHashTable<string, MonAn> danhSachMon = DataLoader::loadMonAn(filePath.toStdString());

    qlMA->getDanhSachMon() = danhSachMon;

    int row = 0;
    for (auto it = qlMA->getDanhSachMon().begin(); it != qlMA->getDanhSachMon().end(); ++it) {
        insertMonAnRow(row++, it->second);
    }
}

QString FoodPage::formatGiaMon(int giaMon) {
    QString giaStr = QString::number(giaMon);
    QString formattedGia;
    int count = 0;
    for (int i = giaStr.length() - 1; i >= 0; i--) {
        formattedGia.prepend(giaStr[i]);
        count++;
        if (count % 3 == 0 && i > 0) {
            formattedGia.prepend(".");
        }
    }
    formattedGia += " VNĐ";
    return formattedGia;
}

QWidget* FoodPage::createActionCell(int row) {
    QWidget *actionWidget = new QWidget(this);
    QHBoxLayout *layout = new QHBoxLayout(actionWidget);
    layout->setAlignment(Qt::AlignCenter);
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
    deleteBtn->setToolTip("Xóa món ăn");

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
    editBtn->setToolTip("Chỉnh sửa món ăn");

    layout->addWidget(deleteBtn);
    layout->addWidget(editBtn);
    layout->addStretch();

    // Gắn sự kiện
    connect(editBtn, &QPushButton::clicked, this, [=]() {
        QTableWidgetItem *maMonItem = foodTable->item(row, 1);
        if (maMonItem) {
            std::string maMon = maMonItem->text().toStdString();
            qDebug() << "Edit row" << row << "MaMon:" << QString::fromStdString(maMon);
            openEditFoodDialog(maMon);
        }
    });

    connect(deleteBtn, &QPushButton::clicked, this, [=]() {
        QMessageBox msgBox;
        msgBox.setWindowTitle("Thông báo xóa món ăn");
        msgBox.setText("Bạn chắc chắn muốn xóa món ăn này?");
        msgBox.setIcon(QMessageBox::Question);
        msgBox.setStandardButtons(QMessageBox::Yes | QMessageBox::No);
        msgBox.setDefaultButton(QMessageBox::No);

        QMessageBox::StandardButton reply = (QMessageBox::StandardButton)msgBox.exec();

        if (reply == QMessageBox::Yes) {
            QString maMon = foodTable->item(row, 1)->text();
            std::string maMonStr = maMon.toStdString();

            if (qlMA->xoaMon(maMonStr)) {
                foodTable->removeRow(row);
                qDebug() << "Da xoa mon an co ma:" << maMon;

                // Lưu lại file sau khi xóa
                std::string filePath = DataLoader::getCorrectDataPathQ("monan.csv").toStdString();
                DataLoader::saveMonAn(filePath, qlMA->getDanhSachMon());
            } else {
                qDebug() << "Khong tim thay mon an de xoa:" << maMon;
            }
        } else {
            qDebug() << "Huy xoa dong:" << row;
        }
    });

    return actionWidget;
}

QWidget* FoodPage::createSearchBar() {
    QHBoxLayout *searchLayout = new QHBoxLayout();
    searchLayout->setContentsMargins(8, 8, 8, 8);
    searchLayout->setSpacing(3);

    QLabel *iconLabel = new QLabel(this);
    iconLabel->setPixmap(QPixmap(":/icons/galery/24x24@2/search.png")
                             .scaled(16, 16, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    searchLayout->addWidget(iconLabel);

    QLineEdit *searchBar = new QLineEdit(this);
    searchBar->setPlaceholderText("Tìm kiếm tại đây (nhập Mã, Tên hoặc Loại món)...");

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
        searchFood(searchBar->text().trimmed());
    });

    return searchWidget;
}

void FoodPage::searchFood(const QString &keyword) {
    if (keyword.isEmpty()) {
        QString filePath = DataLoader::getCorrectDataPathQ("monan.csv");
        loadFoodData(filePath);
        return;
    }

    foodTable->setRowCount(0);

    // Tìm theo mã
    MonAn* monTheoMa = qlMA->timMonTheoMa(keyword.toStdString());
    if (monTheoMa) {
        insertMonAnRow(0, *monTheoMa);
        return;
    }

    // Tìm theo tên
    MyVector<MonAn*> ketQuaTen = qlMA->timMonTheoTen(keyword.toStdString());
    if (ketQuaTen.size() > 0) {
        for (int i = 0; i < ketQuaTen.size(); ++i) {
            insertMonAnRow(i, *ketQuaTen[i]);
        }
        return;
    }

    // Tìm theo loại
    MyVector<MonAn*> ketQuaLoai = qlMA->timMonTheoLoai(keyword.toStdString());
    if (ketQuaLoai.size() > 0) {
        for (int i = 0; i < ketQuaLoai.size(); ++i) {
            insertMonAnRow(i, *ketQuaLoai[i]);
        }
    } else {
        QMessageBox msgBox;
        msgBox.setWindowTitle("Thông báo tìm kiếm món ăn");
        msgBox.setText("Không tìm thấy món ăn nào phù hợp với từ khóa bạn đã nhập.");
        msgBox.setIcon(QMessageBox::Information);
        msgBox.setStandardButtons(QMessageBox::Ok);
        msgBox.setDefaultButton(QMessageBox::Ok);
        msgBox.exec();
    }
}

void FoodPage::customizeScrollBar(QTableWidget* table) {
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

QWidget* FoodPage::createHeaderWithAddButton() {
    QWidget *headerWidget = new QWidget(this);
    QHBoxLayout *headerLayout = new QHBoxLayout(headerWidget);
    headerLayout->setContentsMargins(6, 2, 6, 2);
    headerLayout->setSpacing(6);

    QLabel *titleLabel = new QLabel("Danh sách món ăn");
    titleLabel->setStyleSheet("font-size: 14px; font-weight: bold; color: #333;");

    QPushButton *addButton = new QPushButton("+ Thêm món ăn");
    addButton->setObjectName("btnThemMonAn");
    addButton->setCursor(Qt::PointingHandCursor);
    addButton->setFixedHeight(28);
    addButton->setFixedWidth(120);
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
        qDebug() << "Nut Them mon an duoc nhan!";
        openAddFoodDialog();
    });

    return headerWidget;
}

void FoodPage::openEditFoodDialog(const std::string& maMon) {
    MonAn* monAnCanSua = qlMA->timMonTheoMa(maMon);

    if (monAnCanSua) {
        string tenAnhHienTai = tenAnh.find(maMon) ? *tenAnh.find(maMon) : "";

        FoodDialog *dialog = new FoodDialog(this, FoodDialog::CAP_NHAT, monAnCanSua, qlMA,
                                            QString::fromStdString(tenAnhHienTai));

        connect(dialog, &FoodDialog::finished, this, [=](int result) {
            if (result == QDialog::Accepted) {
                QString tenAnhMoi = dialog->getTenAnh();
                tenAnh.insert(maMon, tenAnhMoi.toStdString());
                ImageLoader::saveForHash("anhmon.csv", tenAnh);

                for (int row = 0; row < foodTable->rowCount(); ++row) {
                    QTableWidgetItem *maMonItem = foodTable->item(row, 1);
                    if (maMonItem && maMonItem->text().toStdString() == maMon) {
                        foodTable->item(row, 2)->setText(QString::fromStdString(monAnCanSua->get_TenMon()));
                        foodTable->item(row, 3)->setText(QString::fromStdString(monAnCanSua->get_LoaiMon()));

                        QString formattedGia = formatGiaMon(monAnCanSua->get_GiaMon());

                        QTableWidgetItem* giaItem = foodTable->item(row, 4);
                        if (giaItem) {
                            giaItem->setText(formattedGia);
                            giaItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
                        } else {
                            giaItem = new QTableWidgetItem(formattedGia);
                            giaItem->setTextAlignment(Qt::AlignRight | Qt::AlignVCenter);
                            foodTable->setItem(row, 4, giaItem);
                        }

                        foodTable->item(row, 5)->setText(tenAnhMoi);
                        break;
                    }
                }

                std::string filePath = DataLoader::getCorrectDataPathQ("monan.csv").toStdString();
                DataLoader::saveMonAn(filePath, qlMA->getDanhSachMon());

                QMessageBox::information(this, "Thành công", "Đã cập nhật thông tin món ăn!");
            }
            dialog->deleteLater();
        });
        dialog->exec();
    } else {
        qDebug() << "ERROR: monAnCanSua is NULL!";

        // Debug: in tất cả món ăn
        qDebug() << "All MonAn in qlMA:";
        auto& danhSach = qlMA->getDanhSachMon();
        for (auto it = danhSach.begin(); it != danhSach.end(); ++it) {
            qDebug() << "  -" << QString::fromStdString(it->first)
            << QString::fromStdString(it->second.get_TenMon());
        }

        QMessageBox errorBox(this);
        errorBox.setWindowTitle("Lỗi");
        errorBox.setText("Không tìm thấy món ăn!");
        errorBox.setIcon(QMessageBox::Warning);
        errorBox.exec();
    }
}

void FoodPage::openAddFoodDialog() {
    FoodDialog *dialog = new FoodDialog(this, FoodDialog::THEM_MOI, nullptr, qlMA, "");
    connect(dialog, &FoodDialog::finished, this, [=](int result) {
        if (result == QDialog::Accepted) {
            QString tenAnhMoi = dialog->getTenAnh();

            auto danhSach = qlMA->getDanhSachMon();
            if (!danhSach.empty()) {
                string maTiepTheo = qlMA->taoMaMonTuDong();
                string maMoiNhat = "MA" + to_string(stoi(maTiepTheo.substr(2)) - 1);

                tenAnh.insert(maMoiNhat, tenAnhMoi.toStdString());
                ImageLoader::saveForHash("anhmon.csv", tenAnh);

                MonAn* monMoi = danhSach.find(maMoiNhat);
                if (monMoi != nullptr) {
                    int newRow = foodTable->rowCount();
                    insertMonAnRow(newRow, *monMoi);
                }
            }

            std::string filePath = DataLoader::getCorrectDataPathQ("monan.csv").toStdString();
            DataLoader::saveMonAn(filePath, qlMA->getDanhSachMon());

            QMessageBox::information(this, "Thành công", "Đã thêm món ăn mới!");
        }
        dialog->deleteLater();
    });
    dialog->exec();
}
