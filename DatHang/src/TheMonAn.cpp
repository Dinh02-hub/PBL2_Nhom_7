#include <QVBoxLayout>
#include <QLabel>
#include <QPushButton>
#include <QPainter>
#include <QDebug>
#include <QLocale>

#include "TheMonAn.h"
#include "ImageLoader.h"
#include "MonAn.h"


TheMonAn::TheMonAn(const MonAn& monAn, QWidget* parent)
    : QWidget(parent), monAn(monAn)
{
    setupUI();
}

void TheMonAn::setupUI() {
    QVBoxLayout *layout = new QVBoxLayout(this);
    layout->setContentsMargins(8, 8, 8, 8);
    layout->setSpacing(6);

    // --- PHẦN HÌNH ẢNH ---
    QLabel *imgLabel = new QLabel(this);
    imgLabel->setFixedSize(240, 220);
    imgLabel->setAlignment(Qt::AlignCenter);
    imgLabel->setStyleSheet("border: none; background-color: #f8f9fa;");

    // Lấy ảnh từ ImageLoader
    QPixmap pixmap = ImageLoader::getInstance().getPixmap(QString::fromStdString(monAn.get_MaMon()));
    if (pixmap.isNull()) pixmap = createPlaceholderImage();

    QSize targetSize(240, 200);
    QPixmap scaledPixmap = pixmap.scaled(targetSize, Qt::KeepAspectRatio, Qt::SmoothTransformation);

    imgLabel->setPixmap(scaledPixmap);
    imgLabel->setFixedSize(targetSize);
    imgLabel->setScaledContents(false);

    // --- THÔNG TIN MÓN ĂN ---
    QLabel *lblTenGia = new QLabel(this);

    QLocale locale(QLocale::Vietnamese);
    QString giaFormatted = locale.toString(monAn.get_GiaMon());

    lblTenGia->setText(QString("<b>%1</b>&nbsp;&nbsp;&nbsp;<span style='color: #000000;'>%2 đ</span>")
                           .arg(QString::fromStdString(monAn.get_TenMon()))
                           .arg(giaFormatted));
    lblTenGia->setStyleSheet("font-size: 14px; margin: 2px 0;");
    lblTenGia->setWordWrap(true);

    // --- NÚT THÊM ---
    QPushButton *btnThem = new QPushButton("Thêm", this);
    btnThem->setCursor(Qt::PointingHandCursor);
    btnThem->setAutoFillBackground(true);
    btnThem->setContentsMargins(10, 0, 20, 0);
    btnThem->setStyleSheet(R"(
        QPushButton {
            background-color: #DF0029;
            color: white;
            border-radius: 20px;
            padding: 12px 12px;
            font-size: 13px;
            font-weight: bold;
        }
        QPushButton:hover { background-color: #EE7C6B; }
        QPushButton:pressed { background-color: #EE7C6B; }
    )");

    // --- STYLE CHO CARD ---
    setStyleSheet(R"(
        QWidget {
            background: white;
            border: none;
        }
    )");

    // --- THÊM VÀO LAYOUT ---
    layout->addWidget(imgLabel);
    layout->addWidget(lblTenGia);
    layout->addWidget(btnThem);

    setFixedSize(260, 320);

    // --- KẾT NỐI SIGNAL ---
    connect(btnThem, &QPushButton::clicked, this, [this]() {
        emit themMonAn(this->monAn);
    });
}

QPixmap TheMonAn::createPlaceholderImage() {
    QPixmap placeholder(180, 120);
    placeholder.fill(QColor(240, 240, 240));

    QPainter painter(&placeholder);
    painter.setRenderHint(QPainter::Antialiasing);

    painter.setPen(QPen(QColor(200, 200, 200), 1));
    painter.drawRect(0, 0, placeholder.width()-1, placeholder.height()-1);

    painter.setPen(QPen(QColor(150, 150, 150), 2));
    painter.drawRect(60, 30, 60, 40);
    painter.drawLine(70, 40, 100, 70);
    painter.drawLine(100, 40, 70, 70);

    painter.setPen(QPen(QColor(120, 120, 120)));
    painter.setFont(QFont("Arial", 10));
    painter.drawText(placeholder.rect(), Qt::AlignBottom | Qt::AlignHCenter, "Ảnh trống");

    return placeholder;
}
