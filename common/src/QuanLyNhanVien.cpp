#include <iostream>
#include <iomanip>

#include "QuanLyNhanVien.h"
#include "CaLam.h"

using namespace std;

void QuanLyNhanVien::themNhanVien(const NhanVien& nv) {
    danhSachNV.insert(nv.getMaNV(), nv);
}

bool QuanLyNhanVien::xoaNhanVien(const string& ma) {
    return danhSachNV.remove(ma);
}

bool QuanLyNhanVien::capNhatNhanVien(const string& ma, const NhanVien& nv) {
    NhanVien* old = danhSachNV.find(ma);
    if (!old) return false;

    *old = nv;
    return true;
}

NhanVien* QuanLyNhanVien::timNhanVienTheoMa(const string& ma) {
    return danhSachNV.find(ma);
}

MyVector<NhanVien*> QuanLyNhanVien::timNhanVienTheoTen(const string& ten) {
    MyVector<NhanVien*> kq;

    for (auto it = danhSachNV.begin(); it != danhSachNV.end(); ++it) {
        NhanVien& nv = it->second;
        if (containsString(nv.getHoTen(), ten)) {
            kq.push_back(&nv);
        }
    }
    return kq;
}

MyVector<NhanVien*> QuanLyNhanVien::timNhanVienTheoChucVu(const string& chucVu) {
    MyVector<NhanVien*> kq;

    for (auto it = danhSachNV.begin(); it != danhSachNV.end(); ++it) {
        NhanVien& nv = it->second;
        if (containsString(nv.getChucVu(), chucVu)) {
            kq.push_back(&nv);
        }
    }
    return kq;
}

// Thêm các hàm utility vào header
string QuanLyNhanVien::toLower(const string& str) {
    string result = str;
    for (size_t i = 0; i < result.length(); i++) {
        char c = result[i];
        if (c >= 'A' && c <= 'Z') result[i] = c + 32;
    }
    return result;
}

bool QuanLyNhanVien::containsString(const string& str, const string& substr) {
    if (substr.empty()) return true;
    
    // Sử dụng find thay vì tự duyệt
    string strLower = toLower(str);
    string substrLower = toLower(substr);
    return strLower.find(substrLower) != string::npos;
}

// Các hàm còn lại
int QuanLyNhanVien::soLuongNhanVien() const { return danhSachNV.size(); }

void QuanLyNhanVien::hienThiTatCaNhanVien() {
    // Điều chỉnh độ rộng cột cho phù hợp
    cout << left 
         << setw(8) << "Ma NV" 
         << setw(25) << "Ho Ten" 
         << setw(15) << "Chuc Vu" 
         << setw(15) << "Luong" 
         << setw(15) << "SDT"
         << setw(15) << "Mat khau"
         << "Ca lam viec" 
         << endl;
    
    cout << string(140, '-') << endl;
    int dem = 0;

    for (auto it = danhSachNV.begin(); it != danhSachNV.end(); ++it) {
        NhanVien& nv = it->second;
        dem++;

        cout << left
             << setw(8)  << nv.getMaNV()
             << setw(25) << (nv.getHoTen().size() > 24
                                 ? nv.getHoTen().substr(0, 24) + "."
                                 : nv.getHoTen())
             << setw(15) << nv.getChucVu()
             << setw(15) << nv.getSDT()
             << setw(15) << nv.getPassword();

        const auto& caLams = nv.getDanhSachLam();

        if (caLams.empty()) {
            cout << "Khong co ca lam";
        } else {
            cout << caLams.size() << " ca (";
            for (size_t j = 0; j < min((size_t)8, caLams.size()); j++) {
                if (j > 0) cout << ", ";
                cout << caLams[j].toString();
            }
            if (caLams.size() > 8) cout << ", ...";
            cout << ")";
        }

        cout << endl;
    }

    cout << "Tong cong: " << dem << " nhan vien" << endl;
    cout << string(140, '-') << endl;
}

string QuanLyNhanVien::taoMaNVTuDong() {
    MyVector<int> soList;
    int maxSo = 0;

    for (auto it = danhSachNV.begin(); it != danhSachNV.end(); ++it) {
        string ma = it->first;

        if (ma.rfind("NV", 0) == 0 && ma.size() > 2) {
            try {
                int so = stoi(ma.substr(2));
                if (so > 0) {
                    soList.push_back(so);
                    if (so > maxSo) maxSo = so;
                }
            }
            catch (...) {}
        }
    }

    for (int i = 1; i <= maxSo + 1; i++) {
        bool exist = false;
        for (size_t j = 0; j < soList.size(); j++) {
            if (soList[j] == i) {
                exist = true;
                break;
            }
        }
        if (!exist) return formatMaNV(i);
    }

    return formatMaNV(maxSo + 1);
}

string QuanLyNhanVien::formatMaNV(int soTT) {
    if (soTT < 10) return "NV00" + to_string(soTT);
    else if (soTT < 100) return "NV0" + to_string(soTT);
    else return "NV" + to_string(soTT);
}

MyHashTable<string, NhanVien>& QuanLyNhanVien::getDanhSachNV() {
    return danhSachNV;
}

const MyHashTable<string, NhanVien>& QuanLyNhanVien::getDanhSachNV() const {
    return danhSachNV;
}
