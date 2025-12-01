#pragma once
#include <iostream>
#include <string>
#include <sstream>
#include <fstream>
#include <iomanip>
#include <ctime>
#include "MyVector.h"
#include "MonAn.h"
#include "MyHashTable.h"
using namespace std;

struct ChiTietHoaDon
{
    MonAn monAn;
    int soLuong;
};

class HoaDon
{
private:
    string maHD;
    string thoiGianTao;
    MyHashTable<string, ChiTietHoaDon> dsMonDaChon;
    double phanTramGiamGia;
    long long giamGiaTrucTiep;
    int phuongThucThanhToan;

    string taoMaHD();

public:
    HoaDon();
    ~HoaDon();
    HoaDon(const HoaDon& other);
    HoaDon& operator=(const HoaDon& other);

    void themMonVoiSoLuong(const MonAn& mon, int soLuong);
    void thayDoiSoLuong(const string& maMon, int soLuongMoi);
    void xoaMon(const string& maMon);

    long long tinhTongTienTruocGiam() const ;
    long long tinhTienGiam() const ;
    long long tinhTongTienSauGiam() const ;

    void inHoaDon() const ;
    void inHoaDonRaFileTXT(const string& tenFile, const string& maNV = "") const ;
    void inGioHang() const;

    string get_MaHD() const;
    string get_thoiGianTao() const;
    const MyHashTable<string, ChiTietHoaDon>& get_DSMonDaChon() const;
    double get_PhanTramGiamGia() const;
    long long get_GiamGiaTrucTiep() const;
    int get_PhuongThucThanhToan() const;

    void set_maHD(const string& ma);
    void set_thoiGianTao(const string& tg);
    void set_PhanTramGiamGia(double phanTram);
    void set_GiamGiaTrucTiep(long long soTien);
    void set_PhuongThucThanhToan(int method);
};
