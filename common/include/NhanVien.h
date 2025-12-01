#pragma once
#include "CaLam.h"
#include "MyVector.h"
#include <string>
#include <ctime>
#include <iostream>
using namespace std;

class NhanVien {
private:
    string MaNV, hoTen, chucVu, sdt, password;
    MyVector<CaLam> danhSachCaLam;

public:
    NhanVien() = default;
    NhanVien(const NhanVien& other);
    NhanVien(const string& ma, const string& ten, const string& cv,
             const string& dt, const string& password);

    NhanVien(NhanVien&& other) noexcept;

    ~NhanVien() = default;

    // Getter
    const string& getMaNV() const;
    const string& getHoTen() const;
    const string& getChucVu() const;
    const string& getSDT() const;
    const string& getPassword() const;
    const MyVector<CaLam>& getDanhSachLam() const;

    // Setter
    void setHoTen(const string& ten);
    void setChucVu(const string& cv);
    void setSDT(const string& dt);
    void setPassword(const string& ps);

    // Ca làm
    void themCaLam(const CaLam& ca);
    void themCaLam(CaLam&& ca);
    void xoaCaLam(int, const MyVector<int>&);
    void clearCaLam();
    void showCaLam() const;

    // Utility
    string getCaLamAsString() const;
    static bool kiemTraMaNV(const string& maNV);

    // Validation và tính toán
    bool isValid() const;
    bool isLamCa(const CaLam& ca) const;
    bool isTrungLich(const NhanVien& other) const;

    // Toán tử
    bool operator==(const NhanVien& other) const;
    bool operator!=(const NhanVien& other) const;
    NhanVien& operator=(const NhanVien& other);
    NhanVien& operator=(NhanVien&& other) noexcept;

    friend ostream& operator<<(ostream& os, const NhanVien& nv);

    // Static methods
    static bool kiemTraSDT(const string& sdt);
    void xoaTatCaLichLam() { danhSachCaLam.clear(); }

    static string nhapSDT();
};
