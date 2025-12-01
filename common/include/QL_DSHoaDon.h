#ifndef QL_DSHOADON
#define QL_DSHOADON

#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include <iomanip>
#include <ctime>
#include "HoaDon.h"
#include "QuanLyMonAn.h"
#include "MyVector.h"
#include "HamHoTro.h"
#include "MyHashTable.h"
#include "FileManagerHoaDon.h"
using namespace std;

struct ThongKeMon {
    string maMon;
    string tenMon;
    int tongSoLuong;
    long long tongDoanhThu;
};

class QL_DSHoaDon
{
private:
    MyHashTable<string, HoaDon> dsHoaDon;
    QuanLyMonAn* ql_dsMon;
    string maNVHienTai;

public:
    QL_DSHoaDon();
    QL_DSHoaDon(QuanLyMonAn* ql_dsmon);
    ~QL_DSHoaDon();
    QL_DSHoaDon(const QL_DSHoaDon& other);

    HoaDon* taoHoaDonMoi();

    // Phương thức cho nhân viên quản lý
    void setMaNhanVienHienTai(const string& maNV);
    string getMaNhanVienHienTai() const;

    // Thao tác với hóa đơn
    void themHoaDonDaXacNhan(const HoaDon& confirmedHoaDon);
    HoaDon* timHoaDon(const string& maHD);
    void hienThiDanhSach(bool chiHienThiChuaThanhToan) const;
    bool xoaHoaDon(const string& maHD);

    // ====== Thống kê & xử lý logic ======
    MyVector<HoaDon> locHoaDonTrongCa(time_t startTime, time_t endTime) const;
    long long tinhTongDoanhThuGrossTrongCa(time_t startTime, time_t endTime) const;
    long long tinhTongGiamGiaTrongCa(time_t startTime, time_t endTime) const;

    void tinhThongKeThanhToanTrongCa(time_t startTime, time_t endTime,
                                     long long& tienMat, int& countTienMat,
                                     long long& chuyenKhoan, int& countChuyenKhoan) const;

    MyVector<ThongKeMon> tinhThongKeMonBanDuocTrongCa(time_t startTime, time_t endTime) const;

    // ====== Cung cấp truy cập để FileManagerHoaDon sử dụng ======
    MyHashTable<string, HoaDon>& getDSHoaDon();
    const MyHashTable<string, HoaDon>& getDSHoaDon() const;
    QuanLyMonAn* getQLMonAn();

    // Hàm lưu dữ liệu
    void luuDuLieu();
    void clearCa();

    void setQLMonAn(QuanLyMonAn* qlMon);

    QL_DSHoaDon& operator=(const QL_DSHoaDon& other);
};

#endif
