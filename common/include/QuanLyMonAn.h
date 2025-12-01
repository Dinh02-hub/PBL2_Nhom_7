#pragma once
#include "MonAn.h"
#include "MyVector.h"
#include <string>
#include "MyHashTable.h"
using namespace std;

class QuanLyMonAn {
private:
    MyHashTable<string, MonAn> dsMon;

    string toLower(const string& str) const;
    bool containsString(const string& str, const string& substr) const;

public:
    QuanLyMonAn() = default;

    void themMon(const MonAn& mon);
    bool xoaMon(const string& maMon);
    bool capNhatMon(const string& maMon, const MonAn& monMoi);
    void chinhSuaMon(const string& maMon);

    MonAn* timMonTheoMa(const string& maMon);
    MyVector<MonAn*> timMonTheoTen(const string& ten);
    MyVector<MonAn*> timMonTheoLoai(const string& loai);

    // Utility functions
    string taoMaMonTuDong();
    int soLuongMonAn() const;

    MyHashTable<string, MonAn>& getDanhSachMon();
    const MyHashTable<string, MonAn>& getDanhSachMon() const;
};
