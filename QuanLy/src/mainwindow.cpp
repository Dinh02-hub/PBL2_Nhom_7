#include "mainwindow.h"
#include "ui_mainwindow.h"
#include "IntroducePage.h"
#include "StaffPage.h"
#include "RevenuePage.h"
#include "ChartPage.h"
#include <QDir>
#include <QCloseEvent>
#include <QMessageBox>
#include "DataLoader.h"

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent), BaseMainWindow()
    , ui(new Ui::MainWindow)
{
    ui->setupUi(this);

    try {
        loadSpecificData();
    } catch (const std::exception& e) {
        QMessageBox::critical(this, "Lỗi Tải Dữ Liệu",
                              QString("Không thể tải dữ liệu: %1").arg(e.what()));
    }

    introducePage = new IntroducePage(this);
    staffPage = new StaffPage(qlnv, this);
    chartPage = new ChartPage(qlLichSu, this);
    foodPage = new FoodPage(qlma, this);
    revenuePage = new RevenuePage(qlma, qlLichSu, this);

    ui->stackedWidget->addWidget(introducePage);
    ui->stackedWidget->addWidget(staffPage);
    ui->stackedWidget->addWidget(chartPage);
    ui->stackedWidget->addWidget(foodPage);
    ui->stackedWidget->addWidget(revenuePage);

    ui->stackedWidget->setCurrentWidget(introducePage);

    QString baseButtonStyle =
        "QPushButton {"
        "    font-size: 16px;"
        "    color: #333333;"
        "    text-align: left;"
        "    padding-left: 10px;"
        "    background-color: transparent;"
        "    border: none;"
        "}"
        "QPushButton:hover {"
        "    background-color: rgb(194, 194, 194);"
        "    color: #333333;"
        "}";

    ui->mainMenuButton->setStyleSheet(baseButtonStyle);
    ui->staffButton->setStyleSheet(baseButtonStyle);
    ui->revenueButton->setStyleSheet(baseButtonStyle);
    ui->chartButton->setStyleSheet(baseButtonStyle);
    ui->foodButton->setStyleSheet(baseButtonStyle);
    ui->chartButton->setIcon(QIcon(":/icons/galery/24x24/chart.png"));

    defaultMainMenuStyle = ui->mainMenuButton->styleSheet();
    defaultStaffStyle = ui->staffButton->styleSheet();
    defaultRevenueStyle = ui->revenueButton->styleSheet();
    defaultChartStyle = ui->chartButton->styleSheet();
    defaultFoodStyle = ui->foodButton->styleSheet();
}

MainWindow::~MainWindow()
{
    delete ui;
}

void MainWindow::loadSpecificData()
{
    // Khởi tạo các thành phần RIÊNG
    qlnv = new QuanLyNhanVien();
    qlLichSu = new QuanLyLichSu();

    qlLichSu->setQLMonAn(qlma);
    qlLichSu->loadFromFile();
}

void MainWindow::closeEvent(QCloseEvent *event)
{
    if (qlnv) {
        QDir currentDir(QDir::currentPath());
        currentDir.cdUp();
        currentDir.cdUp();
        QString nvFilePath = currentDir.absoluteFilePath("Data/nhanvien.txt");
        QString maFilePath = currentDir.absoluteFilePath("Data/monan.csv");

        qDebug() << "[mainwindow] Dang luu nhan vien vao:" << nvFilePath;
        DataLoader::saveNhanVien(nvFilePath.toStdString(), qlnv->getDanhSachNV());

        if (qlma) {
            qDebug() << "[mainwindow] Dang luu mon an vao:" << maFilePath;
            DataLoader::saveMonAn(maFilePath.toStdString(), qlma->getDanhSachMon());
        }

        qDebug() << "[mainwindow] Da luu xong";
    }
    event->accept();
}

void MainWindow::on_mainMenuButton_clicked() {
    resetMenuStyles();
    ui->stackedWidget->setCurrentWidget(introducePage);
    ui->mainMenuButton->setStyleSheet(
        "color: black;"
        "background-color: rgba(30, 144, 255, 0.5);"
        "font-size: 16px;"
        "text-align: left;"
        "padding-left: 10px;"
    );
    qDebug() << "Current page: " << ui->stackedWidget->currentIndex();
}

void MainWindow::on_staffButton_clicked() {
    resetMenuStyles();
    ui->stackedWidget->setCurrentWidget(staffPage);
    ui->staffButton->setStyleSheet(
        "color: black;"
        "background-color: rgba(30, 144, 255, 0.5);"
        "font-size: 16px;"
        "text-align: left;"
        "padding-left: 10px;"
        );
    qDebug() << "Current page: " << ui->stackedWidget->currentIndex();
}

void MainWindow::on_revenueButton_clicked() {
    resetMenuStyles();
    ui->stackedWidget->setCurrentWidget(revenuePage);
    ui->revenueButton->setStyleSheet(
        "color: black;"
        "background-color: rgba(30, 144, 255, 0.5);"
        "font-size: 16px;"
        "text-align: left;"
        "padding-left: 10px;"
        );
    qDebug() << "Curent page: " << ui->stackedWidget->currentIndex();
}


void MainWindow::on_chartButton_clicked() {
    resetMenuStyles();
    ui->stackedWidget->setCurrentWidget(chartPage);
    ui->chartButton->setIconSize(QSize(24, 24));
    ui->chartButton->setStyleSheet(R"(
        QPushButton{
            color: black;
            background-color: rgba(30, 144, 255, 0.5);
            font-size: 16px;
            text-align: left;
            padding-left: 10px;
        }

        QPushButton:hover {
            background-color: rgba(30, 144, 255, 0.7);
        }
    )");
    qDebug() << "Current page: " << ui->stackedWidget->currentIndex();
}

void MainWindow::on_foodButton_clicked() {
    resetMenuStyles();
    ui->stackedWidget->setCurrentWidget(foodPage);
    ui->foodButton->setStyleSheet(
        "color: black;"
        "background-color: rgba(30, 144, 255, 0.5);"
        "font-size: 16px;"
        "text-align: left;"
        "padding-left: 10px;"
        );
    qDebug() << "Current page: " << ui->stackedWidget->currentIndex();
}

void MainWindow::resetMenuStyles() {
    ui->mainMenuButton->setStyleSheet(defaultMainMenuStyle);
    ui->staffButton->setStyleSheet(defaultStaffStyle);
    ui->revenueButton->setStyleSheet(defaultRevenueStyle);
    ui->chartButton->setStyleSheet(defaultChartStyle);
    ui->foodButton->setStyleSheet(defaultFoodStyle);
}
