#ifndef EMPLOYEEDIALOG_H
#define EMPLOYEEDIALOG_H

#pragma once

#include <QDialog>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QDoubleSpinBox>
#include <QDateEdit>
#include <QCheckBox>
#include <QGridLayout>
#include <QPushButton>
#include <QLabel>
#include <QMessageBox>
#include <QGroupBox>

#include "QuanLyNhanVien.h"
#include "DataLoader.h"

class EmployeeDialog : public QDialog
{
    Q_OBJECT

public:
    enum Mode { THEM_MOI, CAP_NHAT };

    explicit EmployeeDialog(QWidget *parent = nullptr,
                            Mode mode = THEM_MOI,
                            NhanVien* nv = nullptr,
                            QuanLyNhanVien* qlnv = nullptr);
    ~EmployeeDialog();

private slots:
    void onSaveClicked();
    void onCancelClicked();

private:
    void setupUI();
    void loadEmployeeData();
    void setupCaLamGrid();
    void saveEmployeeData();
    bool validateInput();
    void clearCaLamCheckboxes();

    Mode currentMode;
    NhanVien* currentEmployee;
    QuanLyNhanVien* quanLyNV;

    // UI Components
    QLabel *maNVLabel;
    QLineEdit *hoTenEdit;
    QComboBox *chucVuCombo;
    QLineEdit *sdtEdit;
    QLineEdit *passwordEdit;
    QCheckBox *caCheckboxes[7][3]; // [thu][buoi]

    QPushButton *saveButton;
    QPushButton *cancelButton;
};

#endif
