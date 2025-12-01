#ifndef HOADONDETAILDIALOG_H
#define HOADONDETAILDIALOG_H

#include <QDialog>
#include <QVBoxLayout>
#include <QPushButton>
#include "HoaDonPage.h"
#include "QL_DSHoaDon.h"

class HoaDonDetailDialog : public QDialog
{
    Q_OBJECT
public:
    explicit HoaDonDetailDialog(QL_DSHoaDon* qlHoaDon, const QString& title, QWidget *parent = nullptr);

private:
    HoaDonPage* hoaDonPage;
    void setupUI(QL_DSHoaDon* qlHoaDon, const QString& title);
};

#endif // HOADONDETAILDIALOG_H
