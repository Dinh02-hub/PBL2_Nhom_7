#include <QVBoxLayout>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QLocale>

#include "FoodDialog.h"

FoodDialog::FoodDialog(QWidget *parent, Mode mode, MonAn* monAn, QuanLyMonAn* qlma, const QString& tenAnhHienTai)
    : QDialog(parent), currentMode(mode), currentMonAn(monAn), quanLyMA(qlma), currentTenAnh(tenAnhHienTai)
{
    // THÊM DEBUG Ở ĐÂY
    qDebug() << "=== FoodDialog Constructor ===";
    qDebug() << "Mode:" << (mode == THEM_MOI ? "THEM_MOI" : "CAP_NHAT");
    qDebug() << "currentMonAn pointer:" << currentMonAn;
    if (currentMonAn) {
        qDebug() << "MonAn details - Ma:" << QString::fromStdString(currentMonAn->get_MaMon())
        << "Ten:" << QString::fromStdString(currentMonAn->get_TenMon())
        << "Loai:" << QString::fromStdString(currentMonAn->get_LoaiMon())
        << "Gia:" << currentMonAn->get_GiaMon();
    } else {
        qDebug() << "currentMonAn is NULL!";
    }
    qDebug() << "quanLyMA pointer:" << quanLyMA;

    setupUI();
    if (mode == CAP_NHAT && monAn != nullptr) {
        qDebug() << "Calling loadFoodData...";
        loadFoodData();
    }

    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
}

FoodDialog::~FoodDialog()
{
}

void FoodDialog::setupUI() {
    setFixedSize(600, 550);
    setWindowTitle(currentMode == THEM_MOI ? "Thêm món ăn mới" : "Cập nhật món ăn");

    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(30, 30, 30, 30);
    mainLayout->setSpacing(20);

    // === TIÊU ĐỀ ===
    titleLabel = new QLabel(currentMode == THEM_MOI ? "THÊM MÓN ĂN MỚI" : "CẬP NHẬT MÓN ĂN");
    titleLabel->setStyleSheet("font-size: 18pt; font-weight: bold; color: #2c3e50;");
    titleLabel->setAlignment(Qt::AlignCenter);
    mainLayout->addWidget(titleLabel);

    // === THÔNG TIN MÓN ĂN ===
    QGroupBox *infoGroup = new QGroupBox("Thông tin món ăn");
    infoGroup->setStyleSheet(R"(
        QGroupBox {
            font-weight: bold;
            font-size: 12pt;
            color: #2c3e50;
            border: 2px solid #bdc3c7;
            border-radius: 10px;
            margin-top: 10px;
            padding-top: 10px;
        }
        QGroupBox::title {
            subcontrol-origin: margin;
            left: 10px;
            padding: 0 10px;
        }
    )");

    QFormLayout *infoFormLayout = new QFormLayout(infoGroup);
    infoFormLayout->setContentsMargins(25, 25, 25, 25);
    infoFormLayout->setVerticalSpacing(20);
    infoFormLayout->setHorizontalSpacing(30);
    infoFormLayout->setLabelAlignment(Qt::AlignRight);

    // Mã món ăn
    QLabel *maLabel = new QLabel("Mã món ăn:");
    maLabel->setStyleSheet("font-weight: bold; font-size: 11pt; color: #2c3e50;");
    QString maMA = currentMode == THEM_MOI
                       ? (quanLyMA ? QString::fromStdString(quanLyMA->taoMaMonTuDong()) : "MA001")
                       : (currentMonAn ? QString::fromStdString(currentMonAn->get_MaMon()) : "MA???");

    maMALabel = new QLabel(maMA);
    maMALabel->setStyleSheet(R"(
        background-color: #f8f9fa;
        padding: 8px;
        border-radius: 6px;
        color: #2c3e50;
        font-weight: bold;
        font-size: 11pt;
        border: 1px solid #ced4da;
    )");

    // === Tên món ăn ===
    QLabel *tenLabel = new QLabel("Tên món ăn:");
    tenLabel->setStyleSheet("font-weight: bold; font-size: 11pt; color: #2c3e50;");
    tenMAEdit = new QLineEdit();
    tenMAEdit->setPlaceholderText("Nhập tên món ăn");
    tenMAEdit->setMinimumHeight(40);
    tenMAEdit->setStyleSheet(R"(
        QLineEdit {
            background-color: white;
            color: #2c3e50;
            border: 1px solid #ced4da;
            padding: 8px;
            border-radius: 6px;
            font-size: 11pt;
        }
        QLineEdit:focus {
            border: 2px solid #007bff;
        }
    )");

    // === Loại món ăn ===
    QLabel *loaiLabel = new QLabel("Loại món ăn:");
    loaiLabel->setStyleSheet("font-weight: bold; font-size: 11pt; color: #2c3e50;");
    loaiMACombo = new QComboBox();
    loaiMACombo->addItems({"Nuoc uong", "My", "Banh", "Mon chien", "Kem", "Rau"});
    loaiMACombo->setMinimumHeight(40);
    loaiMACombo->setStyleSheet(R"(
        QComboBox {
            background-color: white;
            color: #2c3e50;
            border: 1px solid #ced4da;
            padding: 8px;
            border-radius: 6px;
            font-size: 11pt;
        }
        QComboBox QAbstractItemView {
            background-color: white;
            color: #2c3e50;
            border: 1px solid #ced4da;
            selection-background-color: #007bff;
            selection-color: white;
        }
    )");

    // === Giá ===
    QLabel *giaLabel = new QLabel("Giá:");
    giaLabel->setStyleSheet("font-weight: bold; font-size: 11pt; color: #2c3e50;");
    giaSpinBox = new QSpinBox();
    giaSpinBox->setRange(1000, 10000000);
    giaSpinBox->setSingleStep(1000);
    giaSpinBox->setGroupSeparatorShown(true);
    QLocale locale(QLocale::Vietnamese);
    giaSpinBox->setLocale(locale);
    giaSpinBox->setSuffix(" VND");
    giaSpinBox->setMinimumHeight(40);
    giaSpinBox->setValue(10000);
    giaSpinBox->setStyleSheet(R"(
        QSpinBox {
            background-color: white;
            color: #2c3e50;
            border: 1px solid #ced4da;
            padding: 8px;
            border-radius: 6px;
            font-size: 11pt;
        }
        QSpinBox:focus {
            border: 2px solid #007bff;
        }
    )");

    // ===== TÊN ẢNH MÓN =====
    QLabel *anhLabel = new QLabel("Tên ảnh:");
    anhLabel->setStyleSheet("font-weight: bold; font-size: 11pt; color: #2c3e50;");
    tenAnhEdit = new QLineEdit();
    tenAnhEdit->setPlaceholderText("VD: spaghetti.jpg, pizza.png");
    tenAnhEdit->setMinimumHeight(40);
    tenAnhEdit->setStyleSheet(R"(
        QLineEdit {
            background-color: white;
            color: #2c3e50;
            border: 1px solid #ced4da;
            padding: 8px;
            border-radius: 6px;
            font-size: 11pt;
        }
        QLineEdit:focus {
            border: 2px solid #007bff;
        }
    )");

    // === Thêm vào form ===
    infoFormLayout->addRow(maLabel, maMALabel);
    infoFormLayout->addRow(tenLabel, tenMAEdit);
    infoFormLayout->addRow(loaiLabel, loaiMACombo);
    infoFormLayout->addRow(giaLabel, giaSpinBox);
    infoFormLayout->addRow(anhLabel, tenAnhEdit);
    mainLayout->addWidget(infoGroup);

    // === Nút hành động ===
    QHBoxLayout *buttonLayout = new QHBoxLayout();
    cancelButton = new QPushButton("Hủy");
    saveButton = new QPushButton(currentMode == THEM_MOI ? "Lưu món ăn" : "Cập nhật");

    cancelButton->setFixedSize(120, 45);
    saveButton->setFixedSize(140, 45);

    cancelButton->setStyleSheet(R"(
        QPushButton {
            background-color: #6c757d;
            color: white;
            border-radius: 8px;
            font-weight: bold;
            font-size: 11pt;
        }
        QPushButton:hover {
            background-color: #5a6268;
        }
    )");

    saveButton->setStyleSheet(R"(
        QPushButton {
            background-color: #28a745;
            color: white;
            border-radius: 8px;
            font-weight: bold;
            font-size: 11pt;
        }
        QPushButton:hover {
            background-color: #218838;
        }
    )");

    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addWidget(saveButton);
    mainLayout->addLayout(buttonLayout);

    connect(saveButton, &QPushButton::clicked, this, &FoodDialog::onSaveClicked);
    connect(cancelButton, &QPushButton::clicked, this, &FoodDialog::onCancelClicked);

    if (currentMode == THEM_MOI)
        tenMAEdit->setFocus();
}

void FoodDialog::loadFoodData()
{
    qDebug() << "=== FoodDialog::loadFoodData ===";
    qDebug() << "currentMonAn pointer:" << currentMonAn;

    if (!currentMonAn) {
        qDebug() << "ERROR: currentMonAn is NULL in loadFoodData!";
        return;
    }

    qDebug() << "Loading data for:" << QString::fromStdString(currentMonAn->get_MaMon());

    // Hiển thị thông tin món ăn
    maMALabel->setText(QString::fromStdString(currentMonAn->get_MaMon()));
    tenMAEdit->setText(QString::fromStdString(currentMonAn->get_TenMon()));

    // Loại món ăn
    QString loaiMon = QString::fromStdString(currentMonAn->get_LoaiMon());
    qDebug() << "Looking for loaiMon in combo:" << loaiMon;
    int index = loaiMACombo->findText(loaiMon);
    qDebug() << "Found index:" << index;
    if (index >= 0) {
        loaiMACombo->setCurrentIndex(index);
    } else {
        qDebug() << "LoaiMon not found in combo box!";
    }

    int gia = currentMonAn->get_GiaMon();
    qDebug() << "Setting gia:" << gia;
    giaSpinBox->setValue(gia);

    qDebug() << "loadFoodData completed";
}

void FoodDialog::onSaveClicked() {
    if (!validateInput()) return;

    string maMA = maMALabel->text().toStdString();
    string tenMA = tenMAEdit->text().trimmed().toStdString();
    string loaiMA = loaiMACombo->currentText().toStdString();
    int gia = giaSpinBox->value();
    QString newTenAnh = tenAnhEdit->text().trimmed();

    if (currentMode == CAP_NHAT) {
        if (!newTenAnh.isEmpty()) {
            if (isImageFileNameValid(newTenAnh)) {
                currentTenAnh = newTenAnh;
            } else {
                QMessageBox::warning(this, "Lỗi Tên Ảnh",
                                     "Tên file ảnh không hợp lệ. Vui lòng sử dụng .jpg, .jpeg, .png, hoặc .gif.");
                return;
            }
        }
    } else if (currentMode == THEM_MOI) {
        if (newTenAnh.isEmpty() || !isImageFileNameValid(newTenAnh)) {
            currentTenAnh = "";
        } else {
            currentTenAnh = newTenAnh;
        }
    }

    if (currentMode == THEM_MOI) {
        MonAn monAn(maMA, tenMA, loaiMA, gia);
        if (quanLyMA) {
            quanLyMA->themMon(monAn);
        }

    } else {
        MonAn monAnMoi(maMA, tenMA, loaiMA, gia);
        if (quanLyMA) {
            quanLyMA->capNhatMon(maMA, monAnMoi);
        }

        // Cập nhật currentMonAn nếu cần
        if (currentMonAn) {
            *currentMonAn = monAnMoi;
        }
    }

    accept();
}

void FoodDialog::onCancelClicked()
{
    reject();
}

bool FoodDialog::validateInput()
{
    string tenMA = tenMAEdit->text().trimmed().toStdString();
    int gia = giaSpinBox->value();

    if (tenMA.empty()) {
        QMessageBox::warning(this, "Lỗi", "Vui lòng nhập tên món ăn!");
        tenMAEdit->setFocus();
        return false;
    }

    if (gia <= 0) {
        QMessageBox::warning(this, "Lỗi", "Giá không hợp lệ!\nGiá phải lớn hơn 0.");
        giaSpinBox->setFocus();
        return false;
    }

    return true;
}

QString FoodDialog::getTenAnh() const {
    return currentTenAnh;
}

bool FoodDialog::isImageFileNameValid(const QString& fileName) const
{
    if (fileName.isEmpty()) {
        return false;
    }
    QString lowerFileName = fileName.toLower();

    return lowerFileName.endsWith(".jpg") ||
           lowerFileName.endsWith(".jpeg") ||
           lowerFileName.endsWith(".png") ||
           lowerFileName.endsWith(".gif");
}
