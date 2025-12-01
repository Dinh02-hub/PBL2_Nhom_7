#include <QVBoxLayout>
#include <QLabel>
#include <QTimer>
#include <QPixmap>
#include <QPushButton>
#include <QLineEdit>
#include <QDateTime>
#include <QMessageBox>
#include <QApplication>
#include <QRegularExpression>
#include <QAction>

#include "NhanVien.h"
#include "LoginPage.h"
#include "QuanLyNhanVien.h"
#include "DataLoader.h"
using namespace std;

LoginPage::LoginPage(QWidget *parent)
    : QWidget(parent)
{
    MyHashTable<string, NhanVien> dsNV = DataLoader::loadNhanVien("nhanvien.txt");
    quanLyNV.getDanhSachNV() = dsNV;
    setupUI();
}

void LoginPage::setupUI()
{
    // ===== LAYOUT CHÍNH =====
    QHBoxLayout *mainLayout = new QHBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    // ===== BACKGROUND LABEL (toàn màn hình) =====
    backgroundLabel = new QLabel(this);
    backgroundLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    backgroundLabel->setScaledContents(true);

    QPixmap backgroundPixmap(":/images/login.png");
    if (backgroundPixmap.isNull()) {
        backgroundLabel->setStyleSheet("background-color: #f1c40f;");
        backgroundLabel->setText("KHÔNG TÌM THẤY ẢNH\nlogin.png");
        backgroundLabel->setAlignment(Qt::AlignCenter);
    } else {
        backgroundLabel->setPixmap(backgroundPixmap);
    }

    // ===== FORM ĐĂNG NHẬP =====
    loginForm = new QFrame(this);
    loginForm->setStyleSheet("background-color: white;");
    loginForm->setMaximumWidth(800);

    QVBoxLayout *formLayout = new QVBoxLayout(loginForm);
    formLayout->setContentsMargins(30, 50, 0, 50);
    loginForm->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    formLayout->setSpacing(20);

    // === THÊM CÁC THÀNH PHẦN VÀO FORM ===
    QLabel *titleLabel = createTitleLabel();
    titleLabel->setAlignment(Qt::AlignCenter);
    formLayout->addWidget(titleLabel);

    formLayout->addWidget(createDateTimeWidget());
    formLayout->addStretch(1);

    formLayout->addWidget(createEmployeeIdInput());
    formLayout->addSpacing(10);
    formLayout->addWidget(createPasswordInput());
    formLayout->addSpacing(8);
    formLayout->addWidget(createCashInput());
    formLayout->addSpacing(20);

    formLayout->addWidget(createButtons());
    formLayout->addStretch(2);

    // ===== CHỒNG FORM LÊN BACKGROUND (sát phải, kéo dài từ trên xuống dưới) =====
    QVBoxLayout *backgroundLayout = new QVBoxLayout(backgroundLabel);
    backgroundLayout->setContentsMargins(0, 0, 0, 0);
    backgroundLayout->setSpacing(0);

    // Dùng QHBoxLayout để đẩy form sang phải
    QHBoxLayout *rightAlignLayout = new QHBoxLayout();
    rightAlignLayout->addStretch(4);
    rightAlignLayout->addWidget(loginForm, 3);
    rightAlignLayout->setContentsMargins(0, 0, 0, 0);
    backgroundLayout->addLayout(rightAlignLayout, 1);

    mainLayout->addWidget(backgroundLabel);
}

QString formatTienHienThi(long long tien) {
    QString s = QString::number(tien);
    int len = s.length();
    QString result;
    int count = 0;

    for (int i = len - 1; i >= 0; --i) {
        result.prepend(s[i]);
        count++;
        if (count % 3 == 0 && i != 0)
            result.prepend('.');
    }

    return result;
}

QWidget* LoginPage::createDateTimeWidget() {
    QWidget *container = new QWidget(this);
    QHBoxLayout *layout = new QHBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->setSpacing(8);

    // Icon lịch
    QLabel *iconLabel = new QLabel(container);
    QPixmap iconPixmap(":/icons/galery/24x24@2/calendar.png");
    iconLabel->setPixmap(iconPixmap.scaled(24, 24, Qt::KeepAspectRatio, Qt::SmoothTransformation));
    iconLabel->setFixedSize(32, 32);

    // Label thời gian
    QLabel *dateTimeLabel = new QLabel(container);
    dateTimeLabel->setAlignment(Qt::AlignLeft | Qt::AlignVCenter);
    dateTimeLabel->setStyleSheet(R"(
        QLabel {
            font-size: 16px;
            color: #7f8c8d;
            font-weight: 500;
            padding: 6px 10px;
            background-color: #f8f9fa;
            border-radius: 12px;
            border: 1px solid #e9ecef;
        }
    )");

    layout->addStretch(12);
    layout->addWidget(iconLabel);
    layout->addWidget(dateTimeLabel);
    layout->addStretch(1);

    // Cập nhật thời gian
    QTimer *timer = new QTimer(this);
    connect(timer, &QTimer::timeout, this, [dateTimeLabel]() {
        QString currentDateTime = QDateTime::currentDateTime().toString("dddd, hh:mm\n\tdd/MM/yyyy");
        dateTimeLabel->setText(currentDateTime);
    });
    timer->start(1000);

    dateTimeLabel->setText(QDateTime::currentDateTime().toString("dddd, hh:mm\n\tdd/MM/yyyy"));

    return container;
}

QLabel* LoginPage::createTitleLabel()
{
    QLabel *titleLabel = new QLabel("ĐẶT HÀNG", this);
    titleLabel->setAlignment(Qt::AlignCenter);
    titleLabel->setStyleSheet(R"(
        QLabel {
            font-size: 32px;
            font-weight: bold;
            color: #2c3e50;
            margin: 20px 0px;
            text-decoration: underline;
            letter-spacing: 2px;
            text-transform: uppercase;
        }
    )");
    return titleLabel;
}


QWidget* LoginPage::createEmployeeIdInput()
{
    QVBoxLayout *inputLayout = new QVBoxLayout();
    inputLayout->setContentsMargins(0, 0, 20, 0);
    inputLayout->setSpacing(8);

    // Label
    QLabel *inputLabel = new QLabel("Nhập Mã Nhân Viên:", this);
    inputLabel->setStyleSheet(R"(
        QLabel {
            font-size: 20px;
            font-weight: 600;
            color: black;
            padding-left: 2px;
        }
    )");

    // Input field
    employeeIdEdit = new QLineEdit(this); // LƯU VÀO BIẾN THÀNH VIÊN
    employeeIdEdit->setPlaceholderText("NV001, NV002, ...");
    employeeIdEdit->setMaxLength(10);
    employeeIdEdit->setStyleSheet(R"(
        QLineEdit {
            padding: 14px 16px;
            border-radius: 15px;
            font-size: 16px;
            background-color: rgba(242, 242, 243, 0.5);
            selection-background-color: #3498db;
            font-weight: 500;
            border: 2px solid #e9ecef;
        }
        QLineEdit:focus {
            border: 2px solid #F4A460;
            background-color: #f8f9fa;
        }
        QLineEdit::placeholder {
            color: #adb5bd;
            font-style: italic;
            font-weight: normal;
        }
    )");

    // Label hiển thị lỗi
    errorLabel = new QLabel(this); // LƯU VÀO BIẾN THÀNH VIÊN
    errorLabel->setStyleSheet(R"(
        QLabel {
            color: #e74c3c;
            font-size: 14px;
            font-weight: 500;
            padding-left: 5px;
        }
    )");
    errorLabel->setVisible(false);

    inputLayout->addWidget(inputLabel);
    inputLayout->addWidget(employeeIdEdit);
    inputLayout->addWidget(errorLabel);

    QWidget *inputWidget = new QWidget(this);
    inputWidget->setLayout(inputLayout);

    // Kết nối signal - RÚT GỌN
    connect(employeeIdEdit, &QLineEdit::textChanged, this, [this](const QString& text) {
        string maNV = text.trimmed().toStdString();

        if (maNV.empty()) {
            errorLabel->setVisible(false);
            employeeIdEdit->setStyleSheet(employeeIdEdit->styleSheet().replace("border: 2px solid #[a-fA-F0-9]{6};", "") + "border: 2px solid #e9ecef;");
        } else if (NhanVien::kiemTraMaNV(maNV)) {
            errorLabel->setVisible(false);
            employeeIdEdit->setStyleSheet(employeeIdEdit->styleSheet().replace("border: 2px solid #[a-fA-F0-9]{6};", "") + "border: 2px solid #27ae60;");
        } else {
            errorLabel->setText("Mã NV không hợp lệ! Ví dụ: NV001");
            errorLabel->setVisible(true);
            employeeIdEdit->setStyleSheet(employeeIdEdit->styleSheet().replace("border: 2px solid #[a-fA-F0-9]{6};", "") + "border: 2px solid #e74c3c;");
        }
    });

    connect(employeeIdEdit, &QLineEdit::returnPressed, this, &LoginPage::onLoginClicked);

    return inputWidget;
}

QWidget* LoginPage::createPasswordInput() {
    QVBoxLayout *inputLayout = new QVBoxLayout();
    inputLayout->setContentsMargins(0, 0, 20, 0);
    inputLayout->setSpacing(8);

    // Label
    QLabel *inputLabel = new QLabel("Mật khẩu:", this);
    inputLabel->setStyleSheet(R"(
        QLabel {
            font-size: 20px;
            font-weight: 600;
            color: black;
            padding-left: 2px;
        }
    )");

    // Input field
    passwordEdit = new QLineEdit(this);
    passwordEdit->setPlaceholderText("Nhập mật khẩu...");
    passwordEdit->setEchoMode(QLineEdit::Password);
    passwordEdit->setMaxLength(20);

    passwordErrorLabel = new QLabel(this);
    passwordErrorLabel->setStyleSheet(R"(
        QLabel {
            color: #e74c3c;
            font-size: 14px;
            font-weight: 500;
            padding-left: 5px;
        }
    )");
    passwordErrorLabel->setVisible(false);

    // ============ NHÚNG ICON VÀO QLineEdit ============
    QAction *eyeAction = new QAction(this);
    eyeAction->setCheckable(true);

    QPixmap eyeClosed(":/icons/galery/24x24@2/eye_close.png");
    QPixmap eyeOpen(":/icons/galery/24x24@2/eye_open.png");

    eyeAction->setIcon(eyeClosed);
    passwordEdit->addAction(eyeAction, QLineEdit::TrailingPosition);

    connect(eyeAction, &QAction::triggered, this, [=](bool checked){
        if (checked) {
            passwordEdit->setEchoMode(QLineEdit::Normal);
            eyeAction->setIcon(eyeOpen);
        } else {
            passwordEdit->setEchoMode(QLineEdit::Password);
            eyeAction->setIcon(eyeClosed);
        }
    });

    // ============ CẬP NHẬT STYLESHEET CỦA QLineEdit ============
    passwordEdit->setStyleSheet(R"(
        QLineEdit {
            padding: 14px 16px;
            border-radius: 15px;
            font-size: 16px;
            background-color: rgba(242, 242, 243, 0.5);
            selection-background-color: #3498db;
            font-weight: 500;
            border: 2px solid #e9ecef;
        }
        QLineEdit:focus {
            border: 2px solid #F4A460;
            background-color: #f8f9fa;
        }
        QLineEdit::placeholder {
            color: #adb5bd;
            font-style: italic;
            font-weight: normal;
        }
    )");


    // ============ CẤU TRÚC LAYOUT CUỐI CÙNG ============
    inputLayout->addWidget(inputLabel);
    inputLayout->addWidget(passwordEdit);
    inputLayout->addWidget(passwordErrorLabel);

    QWidget *inputWidget = new QWidget(this);
    inputWidget->setLayout(inputLayout);

    connect(passwordEdit, &QLineEdit::textChanged, this, [this](const QString& text) {
        static const QRegularExpression color_regex("border: 2px solid #[a-fA-F0-9]{6};");

        if (text.trimmed().isEmpty()) {
            passwordErrorLabel->setVisible(false);
            passwordEdit->setStyleSheet(passwordEdit->styleSheet().replace(color_regex, "border: 2px solid #e9ecef;"));
        } else {
            passwordErrorLabel->setVisible(false);
            passwordEdit->setStyleSheet(passwordEdit->styleSheet().replace(color_regex, "border: 2px solid #FCE0A6;"));
        }
    });

    connect(passwordEdit, &QLineEdit::returnPressed, this, &LoginPage::onLoginClicked);

    return inputWidget;
}

QWidget* LoginPage::createCashInput()
{
    QVBoxLayout *layout = new QVBoxLayout();
    layout->setContentsMargins(0, 0, 20, 0);
    layout->setSpacing(8);

    QLabel *label = new QLabel("Tiền trong két:", this);
    label->setStyleSheet(R"(
        QLabel {
            font-size: 20px;
            font-weight: 600;
            color: black;
            padding-left: 2px;
        }
    )");

    tienKetEdit = new QLineEdit(this);
    long long tienGanNhat = TienTrongKet::docTienMoiNhat();
    tienKetEdit->setPlaceholderText(QString("Hiện tại: %1 đ").arg(formatTienHienThi(tienGanNhat)));
    tienKetEdit->setStyleSheet(R"(
        QLineEdit {
            padding: 14px 16px;
            border-radius: 15px;
            font-size: 16px;
            background-color: rgba(242, 242, 243, 0.5);
            border: 2px solid #e9ecef;
        }
    )");

    layout->addWidget(label);
    layout->addWidget(tienKetEdit);

    QWidget *widget = new QWidget(this);
    widget->setLayout(layout);
    connect(tienKetEdit, &QLineEdit::textChanged, this, [=]() {
        QString text = tienKetEdit->text();

        // Xóa hết ký tự không phải số
        QString clean = text;
        clean.remove(QRegularExpression("[^0-9]"));
        if (clean.isEmpty()) return;

        long long val = clean.toLongLong();
        QString formatted = formatTienHienThi(val);

        // Tránh gọi đệ quy liên tục
        if (text != formatted)
            tienKetEdit->setText(formatted);
    });
    return widget;
}

QWidget* LoginPage::createButtons()
{
    QVBoxLayout *buttonLayout = new QVBoxLayout();
    buttonLayout->setContentsMargins(0, 0, 20, 0);
    buttonLayout->setSpacing(12);

    // Nút "VÀO MỞ CA"
    QPushButton *loginButton = new QPushButton("VÀO MỞ CA", this);
    loginButton->setObjectName("loginBtn");
    loginButton->setStyleSheet(R"(
        QPushButton#loginBtn {
            background-color: #FF6A6A;
            color: black;
            border: none;
            padding: 14px 25px;
            border-radius: 18px;
            font-size: 16px;
            font-weight: bold;
        }
        QPushButton#loginBtn:hover {
            background-color: #FFC1C1;
        }
        QPushButton#loginBtn:pressed {
            background-color: #FFC1C1;
        }
    )");

    // Nút "HỦY"
    QPushButton *cancelButton = new QPushButton("HỦY", this);
    cancelButton->setObjectName("cancelBtn");
    cancelButton->setStyleSheet(R"(
        QPushButton#cancelBtn {
            background-color: white;
            color: black;
            border: none;
            padding: 14px 25px;
            border-radius: 18px;
            font-size: 16px;
            font-weight: bold;
        }
        QPushButton#cancelBtn:hover {
            background-color: #DCDCDC;
        }
        QPushButton#cancelBtn:pressed {
            background-color: #DCDCDC;
        }
    )");

    buttonLayout->addWidget(loginButton);
    buttonLayout->addWidget(cancelButton);

    QWidget *buttonWidget = new QWidget(this);
    buttonWidget->setLayout(buttonLayout);

    // Kết nối signals
    connect(loginButton, &QPushButton::clicked, this, &LoginPage::onLoginClicked);
    connect(cancelButton, &QPushButton::clicked, this, &LoginPage::onCancelClicked);

    return buttonWidget;
}


bool LoginPage::validateLogin() {
    string maNV = employeeIdEdit->text().trimmed().toStdString();
    string password = passwordEdit->text().trimmed().toStdString();

    errorLabel->setVisible(false);
    passwordErrorLabel->setVisible(false);

    if (!NhanVien::kiemTraMaNV(maNV)) {
        errorLabel->setText(maNV.empty() ? "Vui lòng nhập mã nhân viên!" : "Mã NV không hợp lệ! Ví dụ: NV001");
        errorLabel->setVisible(true);
        employeeIdEdit->setFocus();
        return false;
    }

    if (password.empty()) {
        passwordErrorLabel->setText("Vui lòng nhập mật khẩu!");
        passwordErrorLabel->setVisible(true);
        passwordEdit->setFocus();
        return false;
    }

    NhanVien* nv = quanLyNV.timNhanVienTheoMa(maNV);
    if (nv == nullptr) {
        errorLabel->setText("Mã nhân viên không tồn tại!");
        errorLabel->setVisible(true);
        employeeIdEdit->setFocus();
        return false;
    }

    string chucVu = nv->getChucVu();
    transform(chucVu.begin(), chucVu.end(), chucVu.begin(), ::tolower);

    if (chucVu != "thu ngan" && chucVu != "quan ly") {
        errorLabel->setText("Chỉ thủ ngân và quản lý được phép đăng nhập!");
        errorLabel->setVisible(true);
        employeeIdEdit->setFocus();
        return false;
    }

    if (nv->getPassword() != password) {
        passwordErrorLabel->setText("Mật khẩu không đúng!");
        passwordErrorLabel->setVisible(true);
        passwordEdit->setFocus();
        return false;
    }

    if (nv->getPassword() == "khongco") {
        passwordErrorLabel->setText("Tài khoản này chưa được cấp mật khẩu!");
        passwordErrorLabel->setVisible(true);
        passwordEdit->setFocus();
        return false;
    }

    return true;
}

void LoginPage::onLoginClicked() {
    if (validateLogin()) {
        string maNV = employeeIdEdit->text().trimmed().toStdString();

        QString tienText = tienKetEdit->text().trimmed();

        if (!tienText.isEmpty()) {
            QString clean = tienText;

            static const QRegularExpression nonDigitRegex("[^0-9]");
            clean.remove(nonDigitRegex);

            if (!clean.isEmpty()) {
                bool ok;
                long long tienMoi = clean.toLongLong(&ok);
                if (ok) {
                    long long tienHienTai = TienTrongKet::docTienMoiNhat();

                    if (tienMoi != tienHienTai && tienMoi > 0) {
                        TienTrongKet::ghiTien(tienMoi);
                        cerr << "[DEBUG] Da cap nhat tien ket: " << tienHienTai << " -> " << tienMoi << " đ\n";
                    } else if (tienMoi == tienHienTai) {
                        cerr << "[DEBUG] Tien ket khong thay doi, bo qua\n";
                    } else if (tienMoi == 0) {
                        cerr << "[DEBUG] Tien ket = 0, co the nhap nham, bo qua\n";
                    }
                }
            }
        }

        emit loginSuccess(maNV);
    }
}

void LoginPage::onCancelClicked()
{
    QMessageBox::StandardButton reply;
    reply = QMessageBox::question(this, "Xác nhận",
                                  "Bạn có chắc muốn thoát chương trình?",
                                  QMessageBox::Yes | QMessageBox::No);
    if (reply == QMessageBox::Yes) {
        QApplication::quit();
    }
}

void LoginPage::showEvent(QShowEvent* event) {
    QWidget::showEvent(event);

    // Mỗi lần trang được hiển thị, cập nhật tiền
    long long tienGanNhat = TienTrongKet::docTienMoiNhat();
    tienKetEdit->setPlaceholderText(QString("Hiện tại: %1 đ").arg(formatTienHienThi(tienGanNhat)));
    tienKetEdit->clear();
}
