#pragma once

#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QTableWidget>
#include <QPushButton>
#include <QHeaderView>
#include "HoaDon.h"

class HoaDonDialog : public QDialog
{
    Q_OBJECT

public:
    explicit HoaDonDialog(const HoaDon& hoaDon, QWidget *parent = nullptr);

private:
    void setupUI(const HoaDon& hoaDon);
};
