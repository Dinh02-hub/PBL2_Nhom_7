#include <QGridLayout>
#include <QVBoxLayout>
#include <QScrollArea>
#include <QResizeEvent>
#include <QScrollBar>
#include <QTimer>
#include <QGraphicsOpacityEffect>
#include <QPropertyAnimation>
#include <QDebug>

#include "DanhMucWidget.h"
#include "DataLoader.h"
#include "DanhMucMenu.h"
#include "ImageLoader.h"

DanhMucWidget::DanhMucWidget(QWidget *parent)
    : QWidget(parent)
    , currentBannerIndex(0)
    , bannerTimer(nullptr)
{
    // Nạp danh sách ảnh banner trước
    napDanhSachBanner();

    // Tạo menu trước
    menu = new DanhMucMenu(this);

    // Tạo StackedWidget chính
    stackedWidget = new QStackedWidget(this);
    stackedWidget->setStyleSheet("QStackedWidget { border: none; background-color: #f5f5f5; }");

    // Layout chính: Menu ở trên, StackedWidget ở dưới
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    mainLayout->addWidget(menu);
    mainLayout->addWidget(stackedWidget);
    setLayout(mainLayout);

    // Kết nối signal từ menu sang stackedWidget
    connect(menu, &DanhMucMenu::danhMucDuocChon, stackedWidget, &QStackedWidget::setCurrentIndex);
}

void DanhMucWidget::taiMonAnTuCSV(const QString &filePath) {
    qDebug() << "=== BAT DAU LOAD MON AN ===";
    currentFilePath = filePath;

    // DỪNG TIMER TRƯỚC KHI XÓA
    if (bannerTimer) {
        bannerTimer->stop();
        bannerTimer->deleteLater();
        bannerTimer = nullptr;
    }

    // XÓA CÁC LABEL POINTER CŨ
    bannerLabels.clear();

    // Xóa tất cả trang cũ
    while (stackedWidget->count() > 0) {
        QWidget* widget = stackedWidget->widget(0);
        stackedWidget->removeWidget(widget);
        widget->deleteLater();
    }

    // Load dữ liệu món ăn
    ImageLoader::getInstance().loadImageMap(DataLoader::getCorrectDataPathQ("anhmon.csv"));
    auto dsMon = DataLoader::loadMonAn(filePath.toStdString());

    if (dsMon.empty()) {
        qDebug() << "CANH BAO: Khong co mon an nao!";
        return;
    }

    QHash<QString, QVector<MonAn>> nhomMon;
    for (auto it = dsMon.begin(); it != dsMon.end(); ++it) {
        QString loai = QString::fromStdString(it->second.get_LoaiMon());
        nhomMon[loai].push_back(it->second);
    }

    // Map từ tên trong CSV sang tên hiển thị
    QHash<QString, QString> mapTenHienThi;
    mapTenHienThi["Mon chien"] = "MÓN CHIÊN";
    mapTenHienThi["Kem"] = "KEM";
    mapTenHienThi["Banh"] = "BÁNH";
    mapTenHienThi["Nuoc uong"] = "NƯỚC UỐNG";
    mapTenHienThi["My"] = "MỲ";
    mapTenHienThi["Rau"] = "RAU";

    QStringList loaiMonCSV = {"Mon chien", "Kem", "Banh", "Nuoc uong", "My", "Rau"};
    QStringList tenHienThi = {"TẤT CẢ", "MÓN CHIÊN", "KEM", "BÁNH", "NƯỚC UỐNG", "MỲ", "RAU"};

    // THÊM: Cập nhật menu với danh sách hiển thị
    if (menu) {
        menu->setDanhMucList(tenHienThi);
    }

    QVector<MonAn> tatCa;
    for (auto it = dsMon.begin(); it != dsMon.end(); ++it) {
        tatCa.push_back(it->second);
    }
    stackedWidget->addWidget(taoTrangMonAn("TẤT CẢ", tatCa));
    qDebug() << "[Trang 0] TAT CA - So luong:" << tatCa.size();

    int pageIndex = 1;
    for (const QString &tenCSV : loaiMonCSV) {
        QVector<MonAn> ds;

        if (nhomMon.contains(tenCSV)) {
            ds = nhomMon[tenCSV];
        } else {
            qDebug() << "CANH BAO: Khong tim thay loai:" << tenCSV << "trong CSV! Tao trang rong.";
        }

        QString tenHT = mapTenHienThi.value(tenCSV, tenCSV.toUpper());
        stackedWidget->addWidget(taoTrangMonAn(tenHT, ds));
        qDebug() << "[Trang" << pageIndex << "]" << " - So luong:" << ds.size();
        pageIndex++;
    }

    stackedWidget->setCurrentIndex(0);
    qDebug() << "=== HOAN TAT: Da tao" << stackedWidget->count() << "trang ===";

    batDauAutoChangeBanner(8000);
}

QWidget* DanhMucWidget::taoTrangMonAn(const QString &tenLoai, const QVector<MonAn> &danhSach) {
    // Tạo scroll area cho toàn bộ trang
    QScrollArea *scrollArea = new QScrollArea();
    scrollArea->setWidgetResizable(true);
    scrollArea->setHorizontalScrollBarPolicy(Qt::ScrollBarAlwaysOff);
    scrollArea->setVerticalScrollBarPolicy(Qt::ScrollBarAsNeeded);
    scrollArea->setStyleSheet("QScrollArea { border: none; background-color: #f5f5f5; }");
    customizeScrollBar(scrollArea);

    // Widget chứa nội dung
    QWidget *pageContent = new QWidget();
    QVBoxLayout *pageLayout = new QVBoxLayout(pageContent);
    pageLayout->setContentsMargins(0, 0, 0, 0);
    pageLayout->setSpacing(10);

    // === THÊM BANNER VÀO TRANG ===
    QWidget *bannerWidget = taoWidgetBanner();
    if (bannerWidget) {
        pageLayout->addWidget(bannerWidget);
    }

    // === THÊM LƯỚI MÓN ĂN ===
    QWidget *gridContainer = new QWidget();
    gridContainer->setStyleSheet("background-color: white;");
    QGridLayout *gridLayout = new QGridLayout(gridContainer);
    gridLayout->setSpacing(15);
    gridLayout->setContentsMargins(20, 20, 20, 20);

    int cardWidth = 280;
    int availableWidth = width() - 60;
    int numCols = qMax(2, availableWidth / cardWidth);

    int row = 0, col = 0;
    for (const auto &mon : danhSach) {
        TheMonAn *card = new TheMonAn(mon);
        connect(card, &TheMonAn::themMonAn, this, &DanhMucWidget::xuLyThemMonAn);
        gridLayout->addWidget(card, row, col);

        col++;
        if (col >= numCols) {
            col = 0;
            row++;
        }
    }

    pageLayout->addWidget(gridContainer);
    pageLayout->addStretch();

    scrollArea->setWidget(pageContent);

    return scrollArea;
}

QWidget* DanhMucWidget::taoWidgetBanner() {
    if (preloadedPixmaps.isEmpty()) {
        qDebug() << "CANH BAO: Chua co banner de hien thi!";
        return nullptr;
    }

    // Container cho banner
    QWidget *container = new QWidget();
    container->setFixedHeight(350);
    container->setStyleSheet("background-color: white; border: none;");

    // Label hiển thị ảnh
    QLabel *label = new QLabel(container);
    label->setAlignment(Qt::AlignCenter);
    label->setScaledContents(false);

    // Hiển thị ảnh đầu tiên
    QPixmap scaledPixmap = preloadedPixmaps[currentBannerIndex].scaled(
        1200, 300,
        Qt::KeepAspectRatioByExpanding,
        Qt::SmoothTransformation
        );
    label->setPixmap(scaledPixmap);

    QVBoxLayout *layout = new QVBoxLayout(container);
    layout->setContentsMargins(0, 0, 0, 0);
    layout->addWidget(label);

    bannerLabels.append(label);

    return container;
}

void DanhMucWidget::napDanhSachBanner() {
    QStringList bannerPaths = {
        ":/images/chuong_trinh_1.png",
        ":/images/chuong_trinh_2.png",
        ":/images/chuong_trinh_3.png",
        ":/images/chuong_trinh_4.png",
        ":/images/chuong_trinh_5.jpg",
        ":/images/chuong_trinh_6.jpg",
    };

    preloadedPixmaps.clear();
    for (const QString &path : bannerPaths) {
        QPixmap pixmap(path);
        if (pixmap.isNull()) {
            qDebug() << "CANH BAO: Khong load duoc banner:" << path;
        } else {
            preloadedPixmaps.append(pixmap);
        }
    }

    currentBannerIndex = 0;
    qDebug() << "Da nap" << preloadedPixmaps.size() << "banner thanh cong";
}

void DanhMucWidget::batDauAutoChangeBanner(int intervalMs) {
    if (preloadedPixmaps.size() <= 1) return;

    if (bannerTimer) {
        bannerTimer->stop();
        bannerTimer->deleteLater();
    }

    bannerTimer = new QTimer(this);
    connect(bannerTimer, &QTimer::timeout, this, [this]() {
        currentBannerIndex = (currentBannerIndex + 1) % preloadedPixmaps.size();

        QPixmap scaledPixmap = preloadedPixmaps[currentBannerIndex].scaled(
            1200, 300,
            Qt::KeepAspectRatioByExpanding,
            Qt::SmoothTransformation
            );

        for (int i = 0; i < bannerLabels.size(); ++i) {
            QLabel *label = bannerLabels[i];

            if (!label || label->isHidden()) {
                continue;
            }

            QWidget *parentWidget = label->parentWidget();
            if (!parentWidget) {
                continue;
            }

            auto *effect = new QGraphicsOpacityEffect(label);
            label->setGraphicsEffect(effect);

            QPropertyAnimation *fadeOut = new QPropertyAnimation(effect, "opacity");
            fadeOut->setDuration(400);
            fadeOut->setStartValue(1.0);
            fadeOut->setEndValue(0.3);

            connect(fadeOut, &QPropertyAnimation::finished, this, [label, scaledPixmap]() {
                if (!label || label->isHidden()) return;

                label->setPixmap(scaledPixmap);

                auto *fadeEffect = new QGraphicsOpacityEffect(label);
                label->setGraphicsEffect(fadeEffect);

                QPropertyAnimation *fadeIn = new QPropertyAnimation(fadeEffect, "opacity");
                fadeIn->setDuration(400);
                fadeIn->setStartValue(0.3);
                fadeIn->setEndValue(1.0);
                fadeIn->start(QAbstractAnimation::DeleteWhenStopped);
            }, Qt::QueuedConnection);

            fadeOut->start(QAbstractAnimation::DeleteWhenStopped);
        }
    });

    bannerTimer->start(intervalMs);
}

void DanhMucWidget::customizeScrollBar(QScrollArea* scroll) {
    if (!scroll) return;

    const QString style = R"(
        QScrollBar:vertical {
            border: none;
            background: #EEEEEE;
            width: 12px;
            margin: 0px;
            border-radius: 6px;
        }
        QScrollBar::handle:vertical {
            background: #DDDDDD;
            min-height: 30px;
            border-radius: 6px;
        }
        QScrollBar::handle:vertical:hover {
            background: #BBBBBB;
        }
        QScrollBar::add-line:vertical,
        QScrollBar::sub-line:vertical,
        QScrollBar::add-page:vertical,
        QScrollBar::sub-page:vertical {
            background: none;
            height: 0px;
        }

        QScrollBar:horizontal {
            border: none;
            background: #EEEEEE;
            height: 12px;
            margin: 0px;
            border-radius: 6px;
        }
        QScrollBar::handle:horizontal {
            background: #DDDDDD;
            min-width: 30px;
            border-radius: 6px;
        }
        QScrollBar::handle:horizontal:hover {
            background: #BBBBBB;
        }
        QScrollBar::add-line:horizontal,
        QScrollBar::sub-line:horizontal,
        QScrollBar::add-page:horizontal,
        QScrollBar::sub-page:horizontal {
            background: none;
            width: 0px;
        }
    )";

    scroll->verticalScrollBar()->setStyleSheet(style);
    scroll->horizontalScrollBar()->setStyleSheet(style);
}

void DanhMucWidget::resizeEvent(QResizeEvent *event) {
    QWidget::resizeEvent(event);

    static QTimer *debounceTimer = nullptr;
    static QSize lastSize;

    if (!debounceTimer) {
        debounceTimer = new QTimer(this);
        debounceTimer->setSingleShot(true);
        connect(debounceTimer, &QTimer::timeout, this, [this]() {
            if (!currentFilePath.isEmpty()) {
                qDebug() << "Resize: Tai lai mon an...";
                taiMonAnTuCSV(currentFilePath);
            }
        });
    }

    if (abs(event->size().width() - lastSize.width()) > 100) {
        lastSize = event->size();
        debounceTimer->start(300);
    }
}

DanhMucWidget::~DanhMucWidget() {
    if (bannerTimer) {
        bannerTimer->stop();
        bannerTimer->deleteLater();
    }
    bannerLabels.clear();
}

void DanhMucWidget::xuLyThemMonAn(const MonAn& monAn) {
    qDebug() << "Them mon vao gio:" << QString::fromStdString(monAn.get_TenMon());
    emit themMonAn(monAn);
}
