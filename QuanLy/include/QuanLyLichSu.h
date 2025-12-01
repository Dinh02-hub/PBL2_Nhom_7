#pragma once

#include <iostream>
#include <string>
#include "MyVector.h"
#include "LichSuCL.h"

class QuanLyLichSu {
private:
    MyVector<LichSuCL> danhSachCaLam;
    QuanLyMonAn* qlMonAn = nullptr;

public:
    QuanLyLichSu();

    void loadFromFile();
    // Getter
    MyVector<LichSuCL>& getDanhSachCaLam();
    const MyVector<LichSuCL>& getDanhSachCaLam() const;

    // CRUD operations
    void themCaLam(const LichSuCL& caLam);
    bool xoaCaLam(const string& thoiGianBatDau);
    LichSuCL* timCaLamTheoThoiGian(const string& thoiGianBatDau);
    const LichSuCL* timCaLamTheoThoiGian(const string& thoiGianBatDau) const;

    // Tìm kiếm và lọc
    MyVector<LichSuCL> timCaLamTheoNhanVien(const string& maNV) const;
    MyVector<LichSuCL> timCaLamTheoKhoangNgay(const string& tuNgay, const string& denNgay) const;

    // Thống kê
    long long tinhTongDoanhThu() const;
    long long tinhDoanhThuTheoNhanVien(const string& maNV) const;
    long long tinhDoanhThuTheoKhoangNgay(const string& tuNgay, const string& denNgay) const;

    // Tiện ích
    size_t soLuongCaLam() const;
    bool tonTaiCaLam(const string& thoiGianBatDau) const;
    void xoaTatCaCaLam();

    void setQLMonAn(QuanLyMonAn* qlMonAn) {
        this->qlMonAn = qlMonAn;
        cout << "[QuanLyLichSu] Da set QuanLyMonAn: " << (qlMonAn ? "VALID" : "NULL") << endl;
    }
    string extractDateFromTime(const string& dateTime) const;

private:
    bool isDateInRange(const string& date, const string& startDate, const string& endDate) const;
};
