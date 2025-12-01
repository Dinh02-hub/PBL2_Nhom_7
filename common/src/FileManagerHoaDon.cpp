#include "FileManagerHoaDon.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <ctime>
#include "QL_DSHoaDon.h"

using namespace std;

// ====================== UTILITY ======================

bool FileManagerHoaDon::fileExists(const string& filename) {
    ifstream f(filename);
    return f.good();
}

string FileManagerHoaDon::getDataPath(const string& filename) {
    return "C:/Users/Dinh Phuc/CODE-EXERCISE/PBL2/common/Data/" + filename;
}

int FileManagerHoaDon::demSoLuongHD() {
    string dsPath = getDataPath("DSHoaDon.csv");

    if (!fileExists(dsPath)) {
        return 0;
    }

    int count = 0;
    ifstream dsFile(dsPath);
    if (dsFile.is_open()) {
        string line;
        while (getline(dsFile, line)) {
            if (!line.empty()) {
                count++;
            }
        }
        dsFile.close();
    }

    cout << "[FileManagerHoaDon] So luong hoa don trong file: " << count << endl;
    return count;
}

// =============== GHI FILE HÓA ĐƠN ====================
void FileManagerHoaDon::ghiThemHD(const HoaDon& hoaDon, const string& maNV) {
    string dsPath = getDataPath("DSHoaDon.csv");

    ofstream dsFile(dsPath, ios::app);
    if (!dsFile.is_open()) {
        cout << "[FileManagerHoaDon] Khong the ghi them vao file DSHoaDon.csv" << endl;
        return;
    }
    double phanTramGiam = hoaDon.get_PhanTramGiamGia();
    long long tienGiam = hoaDon.tinhTienGiam();

    dsFile << hoaDon.get_MaHD() << ";"
           << hoaDon.get_thoiGianTao() << ";"
           << phanTramGiam << ";"
           << tienGiam << ";"
           << hoaDon.get_PhuongThucThanhToan() << ";"
           << maNV << "\n";

    dsFile.close();
    cout << "[FileManagerHoaDon] Da ghi them hoa don: "
         << hoaDon.get_MaHD()
         << " - Giam: " << tienGiam
         << " (" << phanTramGiam << "%)" << endl;
}

void FileManagerHoaDon::ghiThemChiTietHD(const HoaDon& hoaDon) {
    string ctPath = getDataPath("ChiTietHoaDon.csv");

    ofstream ctFile(ctPath, ios::app);
    if (!ctFile.is_open()) {
        cout << "[FileManagerHoaDon] Khong the ghi them vao file ChiTietHoaDon.csv" << endl;
        return;
    }

    const auto& dsMon = hoaDon.get_DSMonDaChon();
    for (auto ctIt = dsMon.begin(); ctIt != dsMon.end(); ++ctIt) {
        ctFile << hoaDon.get_MaHD() << ";"
               << ctIt->second.monAn.get_MaMon() << ";"
               << ctIt->second.soLuong << ";"
               << (ctIt->second.monAn.get_GiaMon() * ctIt->second.soLuong) << "\n";
    }

    ctFile.close();
    cout << "[FileManagerHoaDon] Da ghi them " << dsMon.size()
         << " chi tiet hoa don: " << hoaDon.get_MaHD() << endl;
}

// ====================== GHI FILE BACKUP (.bak) ======================

void FileManagerHoaDon::ghiBackupHD(const HoaDon& hoaDon, const string& maNV) {
    string backupPath = getDataPath("DSHoaDon.bak");

    ofstream backupFile(backupPath, ios::app);
    if (!backupFile.is_open()) {
        cout << "[FileManagerHoaDon] Khong the ghi vao file DSHoaDon.bak" << endl;
        return;
    }

    long long tongTien = hoaDon.tinhTongTienTruocGiam();
    double phanTramGiam = hoaDon.get_PhanTramGiamGia();
    long long tienGiam = static_cast<long long>(tongTien * (phanTramGiam / 100.0));

    // Giữ nguyên format giống hệt DSHoaDon.csv, không thêm timestamp
    backupFile << hoaDon.get_MaHD() << ";"
               << hoaDon.get_thoiGianTao() << ";"
               << phanTramGiam << ";"
               << tienGiam << ";"
               << hoaDon.get_PhuongThucThanhToan() << ";"
               << maNV << "\n";

    backupFile.close();
    cout << "[BACKUP] Da ghi backup hoa don: "
         << hoaDon.get_MaHD()
         << " - Giam: " << tienGiam
         << " (" << phanTramGiam << "%)" << endl;
}

void FileManagerHoaDon::ghiBackupChiTietHD(const HoaDon& hoaDon) {
    string backupPath = getDataPath("ChiTietHoaDon.bak");

    ofstream backupFile(backupPath, ios::app);
    if (!backupFile.is_open()) {
        cout << "[FileManagerHoaDon] Khong the ghi backup vao file ChiTietHoaDon.bak" << endl;
        return;
    }

    const auto& dsMon = hoaDon.get_DSMonDaChon();
    for (auto ctIt = dsMon.begin(); ctIt != dsMon.end(); ++ctIt) {
        backupFile << hoaDon.get_MaHD() << ";"
                   << ctIt->second.monAn.get_MaMon() << ";"
                   << ctIt->second.soLuong << ";"
                   << (ctIt->second.monAn.get_GiaMon() * ctIt->second.soLuong) << "\n";
    }

    backupFile.close();
    cout << "[BACKUP] Da ghi backup " << dsMon.size()
         << " chi tiet hoa don: " << hoaDon.get_MaHD() << endl;
}

void FileManagerHoaDon::ghiHoaDonDayDu(const HoaDon& hoaDon, const string& maNV) {
    // Ghi file chính
    ghiThemHD(hoaDon, maNV);
    ghiThemChiTietHD(hoaDon);

    // Ghi backup
    ghiBackupHD(hoaDon, maNV);
    ghiBackupChiTietHD(hoaDon);

    cout << "[FileManagerHoaDon] Da ghi day du hoa don: " << hoaDon.get_MaHD() << endl;
}


// ====================== ĐỌC DỮ LIỆU ======================
// Đọc hóa đơn theo 1 ca cụ thể (lọc theo mã NV và ngày)
void FileManagerHoaDon::taiHoaDonTheoCa(QL_DSHoaDon& qlHoaDon,
                                        const string& maNV,
                                        const string& gioBatDau,
                                        const string& gioKetThuc) {
    string dsHoaDonPath = getDataPath("DSHoaDon.csv");
    if (!fileExists(dsHoaDonPath)) {
        cout << "[FileManagerHoaDon] File DSHoaDon.csv khong ton tai" << endl;
        return;
    }

    ifstream fileDS(dsHoaDonPath);
    if (!fileDS.is_open()) {
        cerr << "ERROR: Khong the mo file DSHoaDon.csv" << endl;
        return;
    }

    if (!qlHoaDon.getQLMonAn()) {
        cerr << "ERROR: QuanLyMonAn chua duoc khoi tao" << endl;
        fileDS.close();
        return;
    }

    // Parse thời gian ca với cache
    time_t tsBatDau = TimestampCache::getInstance().parse(gioBatDau);
    time_t tsKetThuc = TimestampCache::getInstance().parse(gioKetThuc);

    if (tsBatDau == -1 || tsKetThuc == -1) {
        cerr << "ERROR: Khong the parse thoi gian ca lam" << endl;
        fileDS.close();
        return;
    }

    bool caQuaNuaDem = (tsKetThuc < tsBatDau);
    qlHoaDon.setMaNhanVienHienTai(maNV);

    MyVector<string> danhSachMaHDCanDoc;
    string line;
    int count = 0;

    while (getline(fileDS, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string maHD, thoiGian, phanTramStr, giamTrucTiepStr, phuongThucStr, maNVFromFile;

        if (!getline(ss, maHD, ';')) continue;
        if (!getline(ss, thoiGian, ';')) continue;
        getline(ss, phanTramStr, ';');
        getline(ss, giamTrucTiepStr, ';');
        getline(ss, phuongThucStr, ';');
        if (!getline(ss, maNVFromFile, ';')) continue;

        if (maNVFromFile != maNV) continue;

        // Parse timestamp với cache - NHANH HƠN
        time_t tsHD = TimestampCache::getInstance().parse(thoiGian);
        if (tsHD == -1) continue;

        // So sánh timestamp
        bool trongCa = caQuaNuaDem ?
                           (tsHD >= tsBatDau || tsHD <= tsKetThuc) :
                           (tsHD >= tsBatDau && tsHD <= tsKetThuc);

        if (trongCa) {
            try {
                HoaDon hoaDon;
                hoaDon.set_maHD(maHD);
                hoaDon.set_thoiGianTao(thoiGian);
                hoaDon.set_PhanTramGiamGia(stod(phanTramStr));
                hoaDon.set_GiamGiaTrucTiep(stoll(giamTrucTiepStr));
                hoaDon.set_PhuongThucThanhToan(stoi(phuongThucStr));

                qlHoaDon.themHoaDonDaXacNhan(hoaDon);
                danhSachMaHDCanDoc.push_back(maHD);
                count++;
            }
            catch (const exception& e) {
                cerr << "ERROR: Loi hoa don " << maHD << ": " << e.what() << endl;
            }
        }
    }

    fileDS.close();

    if (count > 0) {
        docChiTietHoaDon(qlHoaDon, danhSachMaHDCanDoc);
        cout << "[FileManagerHoaDon] Hoan thanh: " << count << " hoa don" << endl;
    } else {
        cout << "[FileManagerHoaDon] Khong co hoa don trong ca: "
             << gioBatDau << " -> " << gioKetThuc << endl;
    }
}

void FileManagerHoaDon::docChiTietHoaDon(QL_DSHoaDon& qlHoaDon, const MyVector<string>& danhSachMaHD) {
    string ctPath = getDataPath("ChiTietHoaDon.csv");
    if (!fileExists(ctPath)) {
        cout << "[FileManagerHoaDon] File ChiTietHoaDon.csv khong ton tai: " << ctPath << endl;
        return;
    }

    ifstream file(ctPath);
    if (!file.is_open()) {
        cout << "[FileManagerHoaDon] Khong the mo file: " << ctPath << endl;
        return;
    }

    string line;
    int countMon = 0;

    while (getline(file, line)) {
        if (line.empty()) continue;

        stringstream ss(line);
        string maHD, maMon, soLuongStr, thanhTienStr;

        if (!getline(ss, maHD, ';') || maHD.empty()) continue;

        // Chỉ đọc nếu mã HD có trong danh sách
        bool found = false;
        for (const auto& ma : danhSachMaHD) {
            if (ma == maHD) {
                found = true;
                break;
            }
        }
        if (!found) continue;

        if (!getline(ss, maMon, ';')) continue;
        if (!getline(ss, soLuongStr, ';')) continue;
        if (!getline(ss, thanhTienStr, ';')) continue;

        HoaDon* hd = qlHoaDon.timHoaDon(maHD);
        if (!hd) continue;

        try {
            int soLuong = stoi(soLuongStr);
            QuanLyMonAn* qlMon = qlHoaDon.getQLMonAn();
            if (!qlMon) {
                cerr << "[FileManagerHoaDon] LOI: QuanLyMonAn la NULL!" << endl;
                continue;
            }

            MonAn* monAn = qlMon->timMonTheoMa(maMon);
            if (!monAn)  {
                cerr << "WARNING: MonAn " << maMon << " khong tim thay!" << endl;
                continue;
            }

            hd->themMonVoiSoLuong(*monAn, soLuong);
            countMon++;
        }
        catch (const exception& e) {
            cerr << "ERROR: Loi them mon " << maMon << " vao HD " << maHD
                 << ": " << e.what() << endl;
        }
    }

    file.close();
    cout << "[FileManagerHoaDon] Da doc " << countMon << " chi tiet mon an tu ChiTietHoaDon.csv" << endl;
}

