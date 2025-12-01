#pragma once
#include <QWidget>
#include <QTableWidget>
#include <QPushButton>
#include "HoaDonDialog.h"
#include "QL_DSHoaDon.h"
#include "FileManagerHoaDon.h"

class HoaDonPage : public QWidget {
    Q_OBJECT

public:
    explicit HoaDonPage(QL_DSHoaDon *qlHoaDon, QWidget* parent = nullptr);
    void loadHoaDonData();
    void timKiemHoaDon(const QString &keyword);

    void setReadOnlyMode(bool readOnly);

private slots:
    void openHoaDonDetail(const QString& maHD);
    void onBackToMenuClicked();

signals:
    void quayVeThucDon();

private:
    QL_DSHoaDon* qlHoaDon;
    QTableWidget* hoaDonTable;
    bool isReadOnlyMode = false;

    void setupUI();

    void insertHoaDonRow(int rowIndex, const HoaDon& hoaDon);
    QWidget* createActionCell(int row);
    QWidget* createSearchBar();
    QWidget* createHeaderWithButtons();
    void customizeScrollBar(QTableWidget* table);
};
