#ifndef FOODDIALOG_H
#define FOODDIALOG_H

#include <QDialog>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QFormLayout>
#include <QLineEdit>
#include <QComboBox>
#include <QSpinBox>
#include <QPushButton>
#include <QLabel>
#include <QGroupBox>
#include <QMessageBox>

#include "MonAn.h"
#include "QuanLyMonAn.h"

class FoodDialog : public QDialog
{
    Q_OBJECT

public:
    enum Mode { THEM_MOI, CAP_NHAT };

    FoodDialog(QWidget *parent = nullptr, Mode mode = THEM_MOI, MonAn* monAn = nullptr, QuanLyMonAn* qlma = nullptr
               ,const QString& tenAnhHienTai = "");
    ~FoodDialog();

    QString getTenAnh() const;
    bool isImageFileNameValid(const QString& fileName) const;

private slots:
    void onSaveClicked();
    void onCancelClicked();

private:
    void setupUI();
    void loadFoodData();
    bool validateInput();

    Mode currentMode;
    MonAn* currentMonAn;
    QString currentTenAnh;
    QuanLyMonAn* quanLyMA;

    // UI components
    QLabel *titleLabel;
    QLabel *maMALabel;
    QLineEdit *tenMAEdit;
    QLineEdit *tenAnhEdit;
    QComboBox *loaiMACombo;
    QSpinBox *giaSpinBox;
    QPushButton *saveButton;
    QPushButton *cancelButton;
};

#endif // FOODDIALOG_H
