#include "QuanLyMonAn.h"
#include <iostream>
using namespace std;

string QuanLyMonAn::toLower(const string& str) const {
    string result = str;
    for (size_t i = 0; i < result.length(); i++) {
        char c = result[i];
        if (c >= 'A' && c <= 'Z') result[i] = c + 32;
    }
    return result;
}

bool QuanLyMonAn::containsString(const string& str, const string& substr) const {
    if (substr.empty()) return true;
    string strLower = toLower(str);
    string substrLower = toLower(substr);
    return strLower.find(substrLower) != string::npos;
}

void QuanLyMonAn::themMon(const MonAn& mon) {
    const string& maMon = mon.get_MaMon();
    dsMon.insert(maMon, mon);
}

bool QuanLyMonAn::xoaMon(const string& maMon) {
    if (dsMon.remove(maMon)) return true;
    else return false;
}

bool QuanLyMonAn::capNhatMon(const string& maMon, const MonAn& monMoi) {
    if (dsMon.find(maMon)) {
        dsMon.insert(maMon, monMoi);
        return true;
    }
    return false;
}


void QuanLyMonAn::chinhSuaMon(const string& maMon) {
    MonAn* monCanSua = timMonTheoMa(maMon);
    if (monCanSua == nullptr) {
        cout << "[!] Khong tim thay mon an voi ma: " << maMon << endl;
        return;
    }

    string newTen, newLoai;
    int newGia;

    cout << "Nhap Ten mon moi: ";
    getline(cin, newTen);
    cout << "Nhap Loai mon moi: ";
    getline(cin, newLoai);
    cout << "Nhap Gia mon moi: ";
    cin >> newGia;
    cin.ignore();

    if (!newTen.empty()) monCanSua->set_TenMon(newTen);
    if (!newLoai.empty()) monCanSua->set_LoaiMon(newLoai);
    if (newGia > 0) monCanSua->set_GiaMon(newGia);
}

// Tìm món ăn theo mã món
MonAn* QuanLyMonAn::timMonTheoMa(const string& maMon) {
    return dsMon.find(maMon);
}

MyVector<MonAn*> QuanLyMonAn::timMonTheoTen(const string& ten) {
    MyVector<MonAn*> result;

    for (auto it = dsMon.begin(); it != dsMon.end(); ++it) {
        if (containsString(it->second.get_TenMon(), ten)) {
            result.push_back(&(it->second));
        }
    }
    return result;
}

MyVector<MonAn*> QuanLyMonAn::timMonTheoLoai(const string& loai) {
    MyVector<MonAn*> result;

    for (auto it = dsMon.begin(); it != dsMon.end(); ++it) {
        if (containsString(it->second.get_LoaiMon(), loai)) {
            result.push_back(&(it->second));
        }
    }
    return result;
}

// Utility functions
string QuanLyMonAn::taoMaMonTuDong() {
    if (dsMon.empty()) {
        return "MA001";
    }

    int maxSoTT = 0;

    MyVector<string> allKeys = dsMon.getAllKeys();
    for (size_t i = 0; i < allKeys.size(); i++) {
        string maMon = allKeys[i];

        if (maMon.length() > 2 && maMon.substr(0, 2) == "MA") {
            try {
                int soTT = stoi(maMon.substr(2));
                if (soTT > maxSoTT) {
                    maxSoTT = soTT;
                }
            } catch (...) {
                continue;
            }
        }
    }

    int newSoTT = maxSoTT + 1;

    if (newSoTT < 10) {
        return "MA00" + to_string(newSoTT);
    } else if (newSoTT < 100) {
        return "MA0" + to_string(newSoTT);
    } else {
        return "MA" + to_string(newSoTT);
    }
}

int QuanLyMonAn::soLuongMonAn() const {
    return dsMon.size();
}

MyHashTable<string, MonAn>& QuanLyMonAn::getDanhSachMon() {
    return dsMon;
}

const MyHashTable<string, MonAn>& QuanLyMonAn::getDanhSachMon() const {
    return dsMon;
}
