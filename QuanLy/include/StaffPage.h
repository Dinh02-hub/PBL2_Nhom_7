#ifndef STAFFPAGE_H
#define STAFFPAGE_H

#include <QWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QLineEdit>
#include "NhanVien.h"
#include "QuanLyNhanVien.h"
using namespace std;

class StaffPage : public QWidget
{
    Q_OBJECT

public:
    explicit StaffPage(QuanLyNhanVien* qlnv, QWidget *parent = nullptr);

private:
    QTableWidget *staffTable;
    QLineEdit *searchBar;
    QuanLyNhanVien* qlNV;

    // Hàm xử lý
    void loadStaffData(const QString &filePath);
    QString getSourceDataPath();
    // Hàm tạo các nút
    QWidget* createSearchBar();
    QWidget* createHeaderWithAddButton();
    QWidget* createActionCell(int row);
    void customizeScrollBar(QTableWidget* table);
    void searchStaff(const QString &keyword);
    void insertNhanVienRow(int index, const NhanVien &nv);
    void handleSearch();

    // Các form cập nhật thêm nhân viên
    void openEditEmployeeDialog(const string& maNV);
    void openAddEmployeeDialog();
};

#endif // STAFFPAGE_H
