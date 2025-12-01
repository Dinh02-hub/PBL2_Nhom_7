#ifndef LOGINPAGE_H
#define LOGINPAGE_H

#include <QWidget>
#include <QLineEdit>
#include <QLabel>
#include <QPixmap>
#include <string>
#include "TienTrongKet.h"
#include "QuanLyNhanVien.h"
using namespace std;

class LoginPage : public QWidget
{
    Q_OBJECT

public:
    explicit LoginPage(QWidget *parent = nullptr);
    QuanLyNhanVien& getQuanLyNhanVien() { return quanLyNV; }

signals:
    void loginSuccess(const string& maNV);

private slots:
    void onLoginClicked();
    void onCancelClicked();
    bool validateLogin();

private:
    void setupUI();

    QLabel *backgroundLabel;
    QFrame *loginForm;
    QLineEdit* employeeIdEdit = nullptr;
    QLabel* errorLabel = nullptr;
    QLineEdit *tienKetEdit;
    QLineEdit *passwordEdit;
    QLabel *passwordErrorLabel;

    QuanLyNhanVien quanLyNV;

    QWidget *createDateTimeWidget();
    QLabel *createTitleLabel();
    QWidget *createEmployeeIdInput();
    QWidget *createPasswordInput();
    QWidget *createButtons();
    QWidget *createCashInput();

    void showEvent(QShowEvent* event);
};

#endif // LOGINPAGE_H
