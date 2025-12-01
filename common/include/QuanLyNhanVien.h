#pragma once
#include "NhanVien.h"
#include "MyVector.h"
#include <string>
#include "MyHashTable.h"

using namespace std;

class QuanLyNhanVien {
private:
    MyHashTable<string, NhanVien> danhSachNV;

public:
    QuanLyNhanVien(int capacity = 100) : danhSachNV(capacity) {};

    // Quản lý cơ bản
    void themNhanVien(const NhanVien& nv);
    bool xoaNhanVien(const string& ma);
    bool capNhatNhanVien(const string& ma, const NhanVien& nv);
    
    // Tìm kiếm
    NhanVien* timNhanVienTheoMa(const string& ma);
    MyVector<NhanVien*> timNhanVienTheoTen(const string& ten);
    MyVector<NhanVien*> timNhanVienTheoChucVu(const string& chucVu);
    
    // Hiển thị
    void hienThiTatCaNhanVien();
    int soLuongNhanVien() const;

    // Tiện ích
    string taoMaNVTuDong();
    MyHashTable<string, NhanVien>& getDanhSachNV();
    const MyHashTable<string, NhanVien>& getDanhSachNV() const;

private:
    // Chỉ các hàm utility cần thiết
    string toLower(const string& str);
    bool containsString(const string& str, const string& substr);
    string formatMaNV(int soTT);
};
