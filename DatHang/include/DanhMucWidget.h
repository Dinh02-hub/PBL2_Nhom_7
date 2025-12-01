#ifndef DANHMUCWIDGET_H
#define DANHMUCWIDGET_H

#pragma once
#include <QWidget>
#include <QStackedWidget>
#include <QGridLayout>
#include <QScrollArea>
#include <QLabel>
#include <QTimer>
#include <QVector>
#include <QPixmap>
#include <QString>
#include "TheMonAn.h"
#include "MonAn.h"

// Forward declaration
class DanhMucMenu;

class DanhMucWidget : public QWidget
{
    Q_OBJECT

public:
    explicit DanhMucWidget(QWidget *parent = nullptr);
    ~DanhMucWidget();
    void taiMonAnTuCSV(const QString& filePath);
    void batDauAutoChangeBanner(int intervalMs = 8000);
    static void customizeScrollBar(QScrollArea* scroll);

protected:
    void resizeEvent(QResizeEvent* event) override;

signals:
    void themMonAn(const MonAn& monAn);  // THÊM SIGNAL NÀY

public slots:
    void xuLyThemMonAn(const MonAn& monAn);

private:
    QStackedWidget *stackedWidget;
    QString currentFilePath;
    DanhMucMenu *menu;  // Menu danh mục món ăn

    // ===== BANNER =====
    QVector<QPixmap> preloadedPixmaps;     // Danh sách ảnh đã load sẵn
    QVector<QLabel*> bannerLabels;         // Danh sách label banner trên các trang
    int currentBannerIndex;                // Chỉ số ảnh hiện tại
    QTimer *bannerTimer;                   // Timer để tự động đổi banner

    // ===== HÀM PHỤ TRỢ =====

    // Tạo một trang hiển thị món ăn (có banner + grid)
    QWidget* taoTrangMonAn(const QString &tenLoai, const QVector<MonAn> &danhSach);

    // Tạo widget banner cho mỗi trang
    QWidget* taoWidgetBanner();

    // Nạp danh sách ảnh banner từ resources
    void napDanhSachBanner();
};

#endif // DANHMUCWIDGET_H
