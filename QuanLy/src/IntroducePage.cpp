#include <QPixmap>
#include <QPainterPath>
#include <QHBoxLayout>
#include <QVBoxLayout>
#include <QGridLayout>
#include <QSpacerItem>
#include <QPainter>
#include <QDir>
#include <QParallelAnimationGroup>

#include "IntroducePage.h"

IntroducePage::IntroducePage(QWidget *parent) : QWidget(parent) {
    debugResources();

    slideImages = {
        ":/images/anhintro.jpg",
        ":/images/anhintro1.jpg",
        ":/images/anhintro2.jpg",
        ":/images/anhintro3.jpg",
        ":/images/anhintro4.jpg"
    };

    currentSlideIndex = 0;

    imageLabel = new QLabel();
    imageLabel->setScaledContents(true);
    imageLabel->setStyleSheet("background: transparent; border: none;");
    imageLabel->setPixmap(roundedPixmap(slideImages[currentSlideIndex]));
    imageLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    imageLabel->setMinimumSize(300, 100);

    nextImageLabel = new QLabel();
    nextImageLabel->setScaledContents(true);
    nextImageLabel->setStyleSheet("background: transparent; border: none;");
    nextImageLabel->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    nextImageLabel->setMinimumSize(300, 100);

    // Nền phía trên ảnh trượt (fontgroundLabel)
    frontgroundLabel = new QLabel();
    frontgroundLabel->setText(" QUẢN LÝ ");
    frontgroundLabel->setFixedWidth(300);
    frontgroundLabel->setStyleSheet("background-color: rgba(244, 244, 244, 0.9); border-radius: 15px;"
                                    "color: black; font-size: 50px; font-weight: bold; font-family: Arial; qproperty-alignment: AlignCenter;");

    // Tạo animation trượt ảnh
    slideAnimation = new QPropertyAnimation(nextImageLabel, "geometry");
    slideAnimation->setDuration(3000);
    slideAnimation->setEasingCurve(QEasingCurve::OutQuad);

    // Tạo timer để chuyển ảnh mỗi 10 giây
    slideTimer = new QTimer(this);
    connect(slideTimer, &QTimer::timeout, this, &IntroducePage::updateSlide);
    slideTimer->start(5500);

    // Nút CRUD
    crudButton = new QToolButton(this);
    crudButton->setText("CRUD");
    crudButton->setIcon(QIcon(":icons/galery/24x24@2/create.png"));
    crudButton->setIconSize(QSize(48, 48));
    crudButton->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    crudButton->setGeometry(60, 380, 201, 171);
    crudButton->setStyleSheet(R"(
        QToolButton {
            background-color: rgba(255, 126, 33, 0.5);
            font-size: 20px;
            color: black;
            font-family: Arial;
            font-weight: bold;
            border-radius: 10px;
            padding-top: 20px;
        }
        QToolButton:hover {
            background-color: rgba(255, 126, 33, 0.7);
        }
    )");
    // Nút THEO DÕI THÔNG TIN
    infoButton = new QToolButton(this);
    infoButton->setText("CHỈNH SỬA");
    infoButton->setIcon(QIcon(":/icons/galery/24x24@2/monitor.png"));
    infoButton->setIconSize(QSize(64, 64));
    infoButton->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    infoButton->setGeometry(350, 380, 201, 171);
    infoButton->setStyleSheet(R"(
        QToolButton {
            background-color: rgba(245, 198, 0, 0.5);
            font-size: 20px;
            color: black;
            font-family: Arial;
            font-weight: bold;
            border-radius: 10px;
            padding-top: 20px;
        }
        QToolButton:hover {
            background-color: rgba(245, 198, 0, 0.7);
        }
    )");

    // Nút OTHER FUNCTIONS
    otherButton = new QToolButton(this);
    otherButton->setText("CHỨC NĂNG KHÁC");
    otherButton->setIcon(QIcon(":/icons/galery/24x24@2/other.png"));
    otherButton->setIconSize(QSize(64, 64));
    otherButton->setToolButtonStyle(Qt::ToolButtonTextUnderIcon);
    otherButton->setGeometry(640, 380, 201, 171);
    otherButton->setStyleSheet(R"(
        QToolButton {
            background-color: rgba(0, 111, 255, 0.5);
            font-size: 20px;
            color: black;
            font-family: Arial;
            font-weight: bold;
            border-radius: 10px;
            padding-top: 20px;
        }
        QToolButton:hover {
            background-color: rgba(0, 111, 255, 0.7);
        }
    )");

    // ----------------------------------------------------
    // BẮT ĐẦU SỬ DỤNG LAYOUTS

    // 1. KHU VỰC TRÊN CÙNG (SLIDE + TEXT OVERLAY)
    QWidget *topSlideContainer = new QWidget();
    topSlideContainer->setMaximumHeight(500);
    // Chúng ta dùng QGridLayout vì nó cho phép xếp chồng widget
    QGridLayout *slideLayout = new QGridLayout(topSlideContainer);
    slideLayout->setContentsMargins(0, 0, 0, 0); // Sát lề
    slideLayout->setSpacing(0);

    slideLayout->addWidget(imageLabel, 0, 0);
    slideLayout->addWidget(nextImageLabel, 0, 0);

    // Đặt frontgroundLabel lên trên cùng, chỉ chiếm 1/3 chiều ngang
    slideLayout->addWidget(frontgroundLabel, 0, 0, Qt::AlignLeft);


    // 2. KHU VỰC DƯỚI CÙNG (3 NÚT)
    const int STRETCH_FACTOR = 1;

    // Tạo vùng chứa cho phần nút
    QWidget *buttonContainer = new QWidget();

    // Tạo layout ngang cho các nút
    QHBoxLayout *buttonLayout = new QHBoxLayout(buttonContainer);
    buttonLayout->setContentsMargins(60, 40, 60, 40); // khoảng cách lề
    buttonLayout->setSpacing(40); // khoảng cách giữa các nút

    crudButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    infoButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);
    otherButton->setSizePolicy(QSizePolicy::Expanding, QSizePolicy::Expanding);

    buttonLayout->addWidget(crudButton, STRETCH_FACTOR);
    buttonLayout->addWidget(infoButton, STRETCH_FACTOR);
    buttonLayout->addWidget(otherButton, STRETCH_FACTOR);


    // 3. BỐ CỤC CHÍNH (VERTICAL LAYOUT)
    QVBoxLayout *mainLayout = new QVBoxLayout(this);
    mainLayout->setContentsMargins(10, 10, 10, 10);
    mainLayout->setSpacing(20);

    mainLayout->addWidget(topSlideContainer, 2);
    mainLayout->addWidget(buttonContainer, 1);

    setLayout(mainLayout);


    slideAnimation = new QPropertyAnimation(imageLabel, "pos");
    slideAnimation->setDuration(1000);
    slideAnimation->setEasingCurve(QEasingCurve::OutQuad);
}


QPixmap IntroducePage::roundedPixmap(const QString &path) {
    // DEBUG từng bước
    qDebug() << "Loading image:" << path;

    QPixmap original(path);

    // Kiểm tra nếu ảnh không load được
    if (original.isNull()) {
        qDebug() << "Cannot load image:" << path;

        // Tạo ảnh placeholder để debug
        QPixmap placeholder(831, 301);
        placeholder.fill(Qt::red); // Màu đỏ để dễ nhận biết lỗi
        original = placeholder;

        qDebug() << "Created placeholder, file exists:" << QFile::exists(path);
        qDebug() << "Current directory:" << QDir::currentPath();
    }

    // Scale ảnh
    original = original.scaled(831, 301, Qt::KeepAspectRatioByExpanding, Qt::SmoothTransformation);

    // Tạo ảnh bo góc
    QPixmap rounded(original.size());
    rounded.fill(Qt::transparent);

    QPainter painter(&rounded);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.setRenderHint(QPainter::SmoothPixmapTransform);

    QPainterPath pathRounded;
    pathRounded.addRoundedRect(QRectF(0, 0, original.width(), original.height()), 20, 20);
    painter.setClipPath(pathRounded);
    painter.drawPixmap(0, 0, original);

    if (!painter.end()) {
        qDebug() << "Painter end failed";
    }

    return rounded;
}

void IntroducePage::updateSlide() {
    if (slideImages.isEmpty()) return;

    currentSlideIndex = (currentSlideIndex + 1) % slideImages.size();

    // Gán ảnh mới vào nextImageLabel
    nextImageLabel->setPixmap(roundedPixmap(slideImages[currentSlideIndex]));

    // Đặt vị trí ban đầu cho nextImageLabel (ngoài màn hình trái)
    nextImageLabel->move(-831, 20);
    nextImageLabel->raise();
    frontgroundLabel->raise();

    // Animation trượt ảnh hiện tại sang phải
    QPropertyAnimation *slideOut = new QPropertyAnimation(imageLabel, "pos");
    slideOut->setDuration(1200);
    slideOut->setStartValue(QPoint(10, 10));
    slideOut->setEndValue(QPoint(831, 10)); // trượt ra ngoài bên phải
    slideOut->setEasingCurve(QEasingCurve::OutQuad);

    // Animation trượt ảnh mới vào từ trái
    QPropertyAnimation *slideIn = new QPropertyAnimation(nextImageLabel, "pos");
    slideIn->setDuration(1200);
    slideIn->setStartValue(QPoint(-831, 10));
    slideIn->setEndValue(QPoint(10, 10)); // trượt vào đúng vị trí
    slideIn->setEasingCurve(QEasingCurve::OutQuad);

    // Chạy đồng thời cả hai animation
    QParallelAnimationGroup *group = new QParallelAnimationGroup(this);
    group->addAnimation(slideOut);
    group->addAnimation(slideIn);

    connect(group, &QParallelAnimationGroup::finished, this, [=]() {
        // Sau khi trượt xong, cập nhật ảnh chính
        imageLabel->setPixmap(nextImageLabel->pixmap(Qt::ReturnByValue));
        imageLabel->move(10, 20); // reset vị trí
        nextImageLabel->move(-831, 20); // reset ảnh phụ
        group->deleteLater(); // dọn bộ nhớ
    });

    group->start();
}

void IntroducePage::debugResources() {
    qDebug() << "=== DEBUG RESOURCES ===";

    QStringList testImages = {
        ":/images/anhintro.jpg",
        ":/images/anhintro1.jpg",
        ":/images/anhintro2.jpg",
        ":/images/anhintro3.jpg",
        ":/images/anhintro4.jpg",
        ":/icons/galery/24x24@2/create.png",
        ":/icons/galery/24x24@2/monitor.png",
        ":/icons/galery/24x24@2/other.png"
    };

    for (const QString& path : testImages) {
        QPixmap testPixmap(path);
        if (testPixmap.isNull()) {
            qDebug() << "FAIL:" << path << "- File exists:" << QFile::exists(path);
        }
    }
}

