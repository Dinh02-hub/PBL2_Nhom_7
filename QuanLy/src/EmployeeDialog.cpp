#include <QVBoxLayout>
#include <QMessageBox>
#include <QHBoxLayout>
#include <QGroupBox>
#include <QRegularExpressionValidator>

#include "EmployeeDialog.h"

EmployeeDialog::EmployeeDialog(QWidget *parent, Mode mode, NhanVien* nv, QuanLyNhanVien* qlnv)
    : QDialog(parent), currentMode(mode), currentEmployee(nv), quanLyNV(qlnv)
{
    setupUI();
    if (mode == CAP_NHAT && nv != nullptr) {
        loadEmployeeData();
    }

    setWindowFlags(windowFlags() & ~Qt::WindowContextHelpButtonHint);
}

EmployeeDialog::~EmployeeDialog() {}

void EmployeeDialog::setupUI()
{
    setFixedSize(700, 650);
    setWindowTitle(currentMode == THEM_MOI ? "Thêm nhân viên mới" : "Cập nhật nhân viên");

    QVBoxLayout *mainLayout = new QVBoxLayout(this);

    // === TIÊU ĐỀ ===
    QLabel *titleLabel = new QLabel(currentMode == THEM_MOI ? "THÊM NHÂN VIÊN MỚI" : "CẬP NHẬT NHÂN VIÊN");
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet("font-size: 20px; font-weight: bold; color: #222; margin-bottom: 10px;");
    mainLayout->addWidget(titleLabel);

    // === KHUNG FORM THÔNG TIN ===
    QWidget *formWidget = new QWidget();
    formWidget->setStyleSheet("background-color: white; border: 1px solid #ccc; border-radius: 10px;");
    QFormLayout *formLayout = new QFormLayout(formWidget);
    formLayout->setContentsMargins(30, 25, 30, 25);
    formLayout->setSpacing(12);

    // Giúp Qt tự chia cột hợp lý, không ép nhãn về 0px
    formLayout->setFormAlignment(Qt::AlignLeft | Qt::AlignTop);
    formLayout->setLabelAlignment(Qt::AlignVCenter | Qt::AlignRight);
    formLayout->setFieldGrowthPolicy(QFormLayout::AllNonFixedFieldsGrow);

    // Style cho nhãn
    QString labelStyle = "color: #333; font-weight: 500; min-width: 140px;";

    // Mã NV (readonly)
    string maNV = currentMode == THEM_MOI ? quanLyNV->taoMaNVTuDong() : currentEmployee->getMaNV();
    maNVLabel = new QLabel(QString::fromStdString(maNV));
    maNVLabel->setStyleSheet("font-weight: bold; background-color: #f6f6f6; border: 1px solid #ddd; padding: 6px; border-radius: 4px; color: #222;");

    // Họ tên
    hoTenEdit = new QLineEdit();
    hoTenEdit->setPlaceholderText("Nhập họ tên nhân viên");
    hoTenEdit->setStyleSheet("background-color: white; border: 1px solid #ccc; border-radius: 4px; padding: 6px; color: #222;");

    // Chức vụ
    chucVuCombo = new QComboBox();
    chucVuCombo->addItems({"dau bep", "quan ly", "thu ngan", "phuc vu", "bao ve", "pha che"});
    chucVuCombo->setStyleSheet("background-color: white; border: 1px solid #ccc; border-radius: 4px; padding: 6px; color: #222;");

    // Số điện thoại
    sdtEdit = new QLineEdit();
    sdtEdit->setPlaceholderText("Nhập số điện thoại 10 chữ số");
    sdtEdit->setStyleSheet("background-color: white; border: 1px solid #ccc; border-radius: 4px; padding: 6px; color: #222;");

    // Password
    passwordEdit = new QLineEdit();
    passwordEdit->setPlaceholderText("Chỉ thu ngân và quản lý có mật khẩu, còn lại là 'khongco'");
    passwordEdit->setStyleSheet("background-color: white; border: 1px solid #ccc; border-radius: 4px; padding: 6px; color: #222;");

    // Thêm vào layout form
    formLayout->addRow(new QLabel("Mã NV:"), maNVLabel);
    formLayout->addRow(new QLabel("Họ tên:"), hoTenEdit);
    formLayout->addRow(new QLabel("Chức vụ:"), chucVuCombo);
    formLayout->addRow(new QLabel("Số điện thoại:"), sdtEdit);
    formLayout->addRow(new QLabel("Password nhân viên:"), passwordEdit);

    // Áp dụng style cho tất cả label trong form
    for (int i = 0; i < formLayout->rowCount(); ++i) {
        QLayoutItem *item = formLayout->itemAt(i, QFormLayout::LabelRole);
        if (QLabel *label = qobject_cast<QLabel*>(item->widget())) {
            label->setStyleSheet(labelStyle);
        }
    }

    mainLayout->addWidget(formWidget);

    // === LỊCH LÀM VIỆC ===
    QLabel *lichLamLabel = new QLabel("Lịch làm việc trong tuần (tùy chọn)");
    lichLamLabel->setStyleSheet("font-weight: bold; color: #333; margin-top: 15px;");
    mainLayout->addWidget(lichLamLabel);

    QWidget *scheduleWidget = new QWidget();
    QGridLayout *gridLayout = new QGridLayout(scheduleWidget);

    QStringList thuList = {"Thứ 2", "Thứ 3", "Thứ 4", "Thứ 5", "Thứ 6", "Thứ 7", "Chủ nhật"};
    QStringList buoiList = {"Sáng", "Chiều", "Tối"};

    // Header
    gridLayout->addWidget(new QLabel(""), 0, 0);
    for (int buoi = 0; buoi < 3; buoi++) {
        QLabel *buoiLabel = new QLabel(buoiList[buoi]);
        buoiLabel->setAlignment(Qt::AlignCenter);
        buoiLabel->setStyleSheet("font-weight: bold; color: #222;");
        gridLayout->addWidget(buoiLabel, 0, buoi + 1);
    }

    // Các dòng cho mỗi thứ
    for (int thu = 0; thu < 7; thu++) {
        QLabel *thuLabel = new QLabel(thuList[thu]);
        thuLabel->setStyleSheet("font-weight: bold; color: #222;");
        gridLayout->addWidget(thuLabel, thu + 1, 0);

        for (int buoi = 0; buoi < 3; buoi++) {
            caCheckboxes[thu][buoi] = new QCheckBox();
            caCheckboxes[thu][buoi]->setFixedSize(20, 20);
            caCheckboxes[thu][buoi]->setStyleSheet(R"(
                QCheckBox::indicator {
                    width: 18px;
                    height: 18px;
                    border: 1px solid #00A06B;
                    background-color: white;
                    border-radius: 3px;
                }
                QCheckBox::indicator:checked {
                    background-color: #00A06B;
                    image: url(:/icons/checkmark.png);
                }
            )");
            gridLayout->addWidget(caCheckboxes[thu][buoi], thu + 1, buoi + 1, Qt::AlignCenter);
        }
    }

    mainLayout->addWidget(scheduleWidget);

    // === NÚT HÀNH ĐỘNG ===
    QWidget *buttonWidget = new QWidget();
    QHBoxLayout *buttonLayout = new QHBoxLayout(buttonWidget);
    buttonLayout->setContentsMargins(0, 20, 0, 0);

    cancelButton = new QPushButton("Hủy");
    saveButton = new QPushButton(currentMode == THEM_MOI ? "Lưu nhân viên" : "Cập nhật");

    cancelButton->setFixedSize(100, 35);
    saveButton->setFixedSize(130, 35);

    cancelButton->setStyleSheet(R"(
        QPushButton {
            background-color: #6c757d;
            color: white;
            border-radius: 6px;
            font-weight: 500;
            cursor: pointer;

        }
        QPushButton:hover {
            background-color: #FF4040;
        }
    )");

    saveButton->setStyleSheet(R"(
        QPushButton {
            background-color: #1874CD;
            color: white;
            border-radius: 6px;
            font-weight: 500;
            cursor: pointer;
        }

        QPushButton:hover {
            background-color: #1E90FF;
        }
    )");

    buttonLayout->addStretch();
    buttonLayout->addWidget(cancelButton);
    buttonLayout->addWidget(saveButton);
    mainLayout->addWidget(buttonWidget);

    // === KẾT NỐI SIGNALS ===
    connect(saveButton, &QPushButton::clicked, this, &EmployeeDialog::onSaveClicked);
    connect(cancelButton, &QPushButton::clicked, this, &EmployeeDialog::onCancelClicked);
}


void EmployeeDialog::loadEmployeeData()
{
    if (!currentEmployee) return;

    // Hiển thị thông tin cơ bản
    maNVLabel->setText(QString::fromStdString(currentEmployee->getMaNV()));
    hoTenEdit->setText(QString::fromStdString(currentEmployee->getHoTen()));

    // Chức vụ
    int index = chucVuCombo->findText(QString::fromStdString(currentEmployee->getChucVu()));
    if (index >= 0) chucVuCombo->setCurrentIndex(index);

    sdtEdit->setText(QString::fromStdString(currentEmployee->getSDT()));
    passwordEdit->setText(QString::fromStdString(currentEmployee->getPassword()));

    // Hiển thị ca làm hiện tại
    const MyVector<CaLam>& caLams = currentEmployee->getDanhSachLam();
    for (int i = 0; i < caLams.size(); i++) {
        const CaLam& ca = caLams[i];
        int thu = static_cast<int>(ca.getThu());
        int buoi = static_cast<int>(ca.getBuoi());

        if (thu >= 0 && thu < 7 && buoi >= 0 && buoi < 3) {
            caCheckboxes[thu][buoi]->setChecked(true);
        }
    }
}

void EmployeeDialog::clearCaLamCheckboxes()
{
    for (int thu = 0; thu < 7; thu++) {
        for (int buoi = 0; buoi < 3; buoi++) {
            caCheckboxes[thu][buoi]->setChecked(false);
        }
    }
}

void EmployeeDialog::onSaveClicked()
{
    if (!validateInput()) return;
    saveEmployeeData();
    accept();
}

void EmployeeDialog::onCancelClicked()
{
    reject();
}

bool EmployeeDialog::validateInput()
{
    string hoTen = hoTenEdit->text().trimmed().toStdString();
    string sdt = sdtEdit->text().trimmed().toStdString();
    string chucVu = chucVuCombo->currentText().toStdString();
    string password = passwordEdit->text().toStdString();

    // Kiểm tra họ tên
    if (hoTen.empty()) {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Lỗi");
        msgBox.setText("Vui lòng nhập họ tên!");
        msgBox.setIcon(QMessageBox::Warning);
        msgBox.setStyleSheet("QLabel { color: black; min-width: 300px; } QMessageBox { background-color: white; }");
        msgBox.exec();
        hoTenEdit->setFocus();
        return false;
    }

    if (hoTen.length() < 3 || hoTen.length() > 50) {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Lỗi");
        msgBox.setText("Họ tên phải từ 3 đến 50 ký tự!");
        msgBox.setIcon(QMessageBox::Warning);
        msgBox.setStyleSheet("QLabel { color: black; min-width: 300px; } QMessageBox { background-color: white; }");
        msgBox.exec();
        hoTenEdit->setFocus();
        return false;
    }

    // Kiểm tra số điện thoại
    if (sdt.empty()) {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Lỗi");
        msgBox.setText("Vui lòng nhập số điện thoại!");
        msgBox.setIcon(QMessageBox::Warning);
        msgBox.setStyleSheet("QLabel { color: black; min-width: 300px; } QMessageBox { background-color: white; }");
        msgBox.exec();
        sdtEdit->setFocus();
        return false;
    }

    if (!NhanVien::kiemTraSDT(sdt)) {
        QMessageBox msgBox(this);
        msgBox.setWindowTitle("Lỗi");
        msgBox.setText("Số điện thoại không hợp lệ!\nSố điện thoại phải có 10 chữ số và bắt đầu bằng 0 với đầu số hợp lệ.");
        msgBox.setIcon(QMessageBox::Warning);
        msgBox.setStyleSheet("QLabel { color: black; min-width: 300px; } QMessageBox { background-color: white; }");
        msgBox.exec();
        sdtEdit->setFocus();
        return false;
    }

    // Kiểm tra đúng chức vụ có mật khẩu không
    if (chucVu == "thu ngan" || chucVu == "quan ly") {
        // Chức vụ cần có mật khẩu
        if (password.empty()) {
            QMessageBox msgBox(this);
            msgBox.setWindowTitle("Lỗi");
            msgBox.setText("Chức vụ " + QString::fromStdString(chucVu) + " cần phải có mật khẩu!");
            msgBox.setIcon(QMessageBox::Warning);
            msgBox.setStyleSheet("QLabel { color: black; min-width: 300px; } QMessageBox { background-color: white; }");
            msgBox.exec();
            passwordEdit->setFocus();
            return false;
        }
    } else passwordEdit->setText("khongco");

    return true;
}

void EmployeeDialog::saveEmployeeData()
{
    string maNV = maNVLabel->text().toStdString();
    string hoTen = hoTenEdit->text().toStdString();
    string chucVu = chucVuCombo->currentText().toStdString();
    string sdt = sdtEdit->text().toStdString();
    string password = passwordEdit->text().toStdString();

    if (currentMode == THEM_MOI) {
        NhanVien nv(maNV, hoTen, chucVu, sdt, password);

        // Thêm ca làm
        for (int thu = 0; thu < 7; thu++) {
            for (int buoi = 0; buoi < 3; buoi++) {
                if (caCheckboxes[thu][buoi]->isChecked()) {
                    Buoi b = static_cast<Buoi>(buoi);
                    Thu t = static_cast<Thu>(thu);
                    CaLam ca(b, t);
                    try {
                        nv.themCaLam(ca);
                    } catch (const exception& e) {
                        qDebug() << "Loi them ca lam" << e.what();
                    }
                }
            }
        }

        quanLyNV->themNhanVien(nv);
    } else {
        currentEmployee->setHoTen(hoTen);
        currentEmployee->setChucVu(chucVu);
        currentEmployee->setSDT(sdt);
        currentEmployee->setPassword(password);

        currentEmployee->clearCaLam();

        for (int thu = 0; thu < 7; thu++) {
            for (int buoi = 0; buoi < 3; buoi++) {
                if (caCheckboxes[thu][buoi]->isChecked()) {
                    Buoi b = static_cast<Buoi>(buoi);
                    Thu t = static_cast<Thu>(thu);
                    CaLam ca(b, t);
                    try {
                        currentEmployee->themCaLam(ca);
                    } catch (const exception& e) {
                        // Bỏ qua lỗi trùng ca
                        qDebug() << "Loi them ca lam:" << e.what();
                    }
                }
            }
        }
    }
    qDebug() << "EmployeeDialog: saveEmployeeData called";
}
