#ifndef LICHSUCL_H
#define LICHSUCL_H

#include <iostream>
#include <iostream>
#include <string>
#include <fstream>
#include <sstream>
#include "MyHashTable.h"
#include "MyVector.h"
#include "QL_DSHoaDon.h"

class LichSuCL {
    string thoiGianBatDau;
    string thoiGianKetThuc;
    string maNV;
    long long tongDoanhThu;
    QL_DSHoaDon* qlHoaDon;

public:
    LichSuCL();
    LichSuCL(const string& timeStart, const string& timeEnd, const string& maNV, long long revenue);
    ~LichSuCL();
    LichSuCL(const LichSuCL& other);

    LichSuCL& operator=(const LichSuCL& other);

    // Getter method
    string getThoiGianBatDau() const;
    string getThoiGianKetThuc() const;
    string getMaNV() const;
    long long getTongDoanhThu() const;
    QL_DSHoaDon* getQLHoaDon() const;

    // Setter methods
    void setThoiGianBatDau(const string& startTime);
    void setThoiGianKetThuc(const string& endTime);
    void setMaNV(const string& employeeID);
    void setTongDoanhThu(long long revenue);
    void setQLMonAn(QuanLyMonAn* qlMonAn);

    // Phương thức chuyển đổi sang chuỗi để lưu file
    string toString() const;

    // Phương thức tạo từ chuỗi (từ file)
    static LichSuCL fromString(const string& data);
    string getNgay() const;
    string getGioBatDau() const;
    string getGioKetThuc() const;
};

#endif // LICHSUCL_H
