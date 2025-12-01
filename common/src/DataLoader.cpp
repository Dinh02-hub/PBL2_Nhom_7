#include "DataLoader.h"
#include "MyHashTable.h"
#include <iostream>
#include <fstream>
#include <sstream>
#include <cstdio>
#include <QCoreApplication>
#include <QDir>
using namespace std;

// ===== HÀM UTILITY =====
string DataLoader::trim(const string& str) {
    size_t start = str.find_first_not_of(" \t\n\r\f\v");
    if (start == string::npos) return "";
    size_t end = str.find_last_not_of(" \t\n\r\f\v");
    return str.substr(start, end - start + 1);
}

int DataLoader::parseInt(const string& str) {
    try {
        return stoi(str);
    } catch (...) {
        int result = 0;
        for (char c : str) {
            if (c >= '0' && c <= '9') {
                result = result * 10 + (c - '0');
            }
        }
        return result;
    }
}

double DataLoader::parseDouble(const string& str) {
    double result = 0.0;
    bool afterDecimal = false;
    double decimalPlace = 1.0;
    
    for (char c : str) {
        if (c >= '0' && c <= '9') {
            if (afterDecimal) {
                decimalPlace *= 10.0;
                result += (c - '0') / decimalPlace;
            } else {
                result = result * 10.0 + (c - '0');
            }
        } else if (c == '.') {
            afterDecimal = true;
        }
    }
    return result;
}

void DataLoader::parseCaLam(NhanVien& nv, const string& caLamStr) {
    if (caLamStr.empty()) return;
    
    stringstream caStream(caLamStr);
    string caItem;
    
    while (getline(caStream, caItem, '|')) {
        caItem = trim(caItem);
        if (caItem.empty()) continue;

        try {
            CaLam ca = CaLam::fromString(caItem);
            nv.themCaLam(ca);
        } catch (const exception& e) {
            cerr << "Loi chuyen doi ca lam: '" << caItem << "' - " << e.what() << endl;
        }
    }
}

string DataLoader::removeExtension(const string& filename) {
    size_t lastDot = filename.find_last_of(".");
    if (lastDot != string::npos) {
        return filename.substr(0, lastDot);
    }
    return filename;
}

// ====================================================== PHẦN ĐỌC FILE CHO NHÂN VIÊN ============================================
MyHashTable<string, NhanVien> DataLoader::loadNhanVienInternal(const string& filename) {
    MyHashTable<string, NhanVien> result(100);

    string filePath = getCorrectDataPath(filename);
    ifstream in(filePath);

    if (!in.is_open()) {
        cout << "[DataLoader] Khong tim thay file " << filePath << endl;
        return result;
    }

    string line;
    int count = 0;

    while (getline(in, line)) {
        if (line.empty()) continue;

        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) continue;

        stringstream ss(line);
        string ma, ten, chucVu, sdt, password, caLamStr;

        if (getline(ss, ma, ';') && getline(ss, ten, ';') &&
            getline(ss, chucVu, ';') && getline(ss, sdt, ';') &&
            getline(ss, password, ';')) {

            getline(ss, caLamStr);

            try {
                // Kiểm tra dữ liệu hợp lệ
                if (ma.empty() || ten.empty() || chucVu.empty() || sdt.empty() ||
                    password.empty()) {
                    continue;
                }

                NhanVien nv(ma, ten, chucVu, sdt, password);

                // Xử lý ca làm việc
                if (!caLamStr.empty()) {
                    parseCaLam(nv, caLamStr);
                }

                // THÊM TRỰC TIẾP VÀO MyHashTable - O(1)
                result.insert(ma, nv);
                count++;

            } catch (const exception& e) {
                cerr << "[DataLoader] Loi xu ly dong: " << line << " - " << e.what() << endl;
            }
        }
    }

    in.close();
    cout << "Da tai " << count << " nhan vien VAO MyHashTable tu file " << filePath << endl;
    return result;
}

void DataLoader::saveNhanVienInternal(const string& filename, const MyHashTable<string, NhanVien>& danhSachNV) {
    string filePath = getCorrectDataPath(filename);

    ofstream out(filePath);
    if (!out.is_open()) {
        cerr << "Khong the mo file: " << filePath << endl;
        return;
    }

    MyVector<NhanVien> allNV = danhSachNV.getAllValues();

    for (size_t i = 0; i < allNV.size(); i++) {
        const NhanVien& nv = allNV[i];
        out << nv.getMaNV() << ";" << nv.getHoTen() << ";" << nv.getChucVu() << ";"
            << nv.getSDT() << ";" << nv.getPassword() << ";";

        const auto& caLams = nv.getDanhSachLam();
        for (size_t j = 0; j < caLams.size(); j++) {
            if (j > 0) out << " | ";
            out << caLams[j].toString();
        }
        out << "\n";
    }

    out.close();
    cout << "[DataLoader] Da luu " << allNV.size() << " nhan vien vao file: " << filePath << endl;
}

// HÀM HỖ TRỢ ĐỌC FILE (PUBLIC) CHO NHÂN VIÊN
MyHashTable<string, NhanVien> DataLoader::loadNhanVien(const string& filename) {
    string filePath = getCorrectDataPath(filename);
    string filenameWithoutExt = removeExtension(filename);
    string backupFilename = getCorrectDataPath(filenameWithoutExt + ".bak");

    cout << "[DataLoader] Dang thu tai file chinh: " << filePath << endl;
    MyHashTable<string, NhanVien> danhSachNV = loadNhanVienInternal(filePath);

    if (!danhSachNV.empty()) {
        return danhSachNV;
    }

    cout << "[DataLoader] File chinh loi/trong. Dang thu khoi phuc tu: " << backupFilename << endl;

    MyHashTable<string, NhanVien> backupNV = loadNhanVienInternal(backupFilename);

    if (!backupNV.empty()) {
        cout << "[DataLoader] Khoi phuc thanh cong tu file backup. Dang ghi de file chinh." << endl;
        saveNhanVienInternal(filePath, backupNV);

        return backupNV;
    }

    cout << "Khong the tai du lieu tu ca file chinh lan backup." << endl;
    return MyHashTable<string, NhanVien>();
}

void DataLoader::saveNhanVien(const string& filename, const MyHashTable<string, NhanVien>& danhSachNV) {
    string filePath = getCorrectDataPath(filename);
    string filenameWithoutExt = removeExtension(filename);
    string backupFilename = getCorrectDataPath(filenameWithoutExt + ".bak");
    string tempFilename = getCorrectDataPath(filenameWithoutExt + ".tmp");

    cout << "DEBUG: filename = " << filePath << endl;
    cout << "DEBUG: backupFilename = " << backupFilename << endl;
    cout << "DEBUG: tempFilename = " << tempFilename << endl;

    saveNhanVienInternal(tempFilename, danhSachNV);

    if (remove(backupFilename.c_str()) != 0 && errno != ENOENT) {
        cerr << "Loi: Khong the xoa file backup cu: " << backupFilename << endl;
    }

    if (fileExists(filePath)) {
        if (rename(filePath.c_str(), backupFilename.c_str()) != 0) {
            cerr << "Loi: Khong the doi ten file chinh thanh file backup: " << filePath << endl;
            return;
        }
    }

    if (rename(tempFilename.c_str(), filePath.c_str()) != 0) {
        cerr << "Loi: Khong the doi ten file tam thanh file chinh: " << tempFilename << endl;

        // Thử cách khác: copy file
        ifstream src(tempFilename, ios::binary);
        ofstream dst(filePath, ios::binary);
        if (src && dst) {
            dst << src.rdbuf();
            cout << "Da su dung phuong phap copy de luu file." << endl;
        } else {
            cerr << "Loi copy file." << endl;
        }
        return;
    }
    cout << "Da luu du lieu an toan va cap nhat file backup." << endl;
}


// ====================================================== PHẦN ĐỌC FILE CHO MÓN ĂN ============================================
MyHashTable<string, MonAn> DataLoader::loadMonAnInternal(const string& filename) {
    MyHashTable<string, MonAn> result(100);
    string filePath = getCorrectDataPath(filename);
    ifstream in(filePath);

    if (!in.is_open()) {
        cout << "Khong tim thay file " << filePath << endl;
        return result;
    }

    string line;
    int count = 0;

    while (getline(in, line)) {
        if (line.empty()) continue;

        // Xử lý ký tự \r (Windows)
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }
        if (line.empty()) continue;

        stringstream ss(line);
        string maMon, tenMon, loaiMon, giaStr;
        maMon = trim(maMon);
        tenMon = trim(tenMon);
        loaiMon = trim(loaiMon);
        giaStr = trim(giaStr);

        if (getline(ss, maMon, ';') && getline(ss, tenMon, ';') &&
            getline(ss, loaiMon, ';') && getline(ss, giaStr, ';')) {

            try {
                int giaMon = parseInt(giaStr);

                // Kiểm tra dữ liệu hợp lệ
                if (maMon.empty() || tenMon.empty() || loaiMon.empty() || giaMon < 0) {
                    continue;
                }

                // Tạo món ăn
                MonAn mon(maMon, tenMon, loaiMon, giaMon);
                result.insert(maMon, mon);
                count++;

            } catch (const exception& e) {
                cerr << "Loi xu ly dong: " << line << " - " << e.what() << endl;
            }
        }
    }

    in.close();
    cout << "Da tai " << count << " mon an tu file " << filePath << endl;
    return result;
}

void DataLoader::saveMonAnInternal(const string& filename, const MyHashTable<string, MonAn>& dsMon) {
    string filePath = getCorrectDataPath(filename);

    ofstream out(filePath);
    if (!out.is_open()) {
        cerr << "Khong the mo file: " << filePath << endl;
        return;
    }

    MyVector<MonAn> allMon = dsMon.getAllValues();
    for (size_t i = 0; i < allMon.size(); i++) {
        const MonAn& mon = allMon[i];
        out << mon.get_MaMon() << ";"
            << mon.get_TenMon() << ";"
            << mon.get_LoaiMon() << ";"
            << mon.get_GiaMon() << "\n";
    }

    out.close();
    cout << "Da luu " << dsMon.size() << " mon an vao file: " << filePath << endl;
}

// ===== HÀM PUBLIC CHO MÓN ĂN =====
MyHashTable<string, MonAn> DataLoader::loadMonAn(const string& filename) {
    string filePath = getCorrectDataPath(filename);
    string filenameWithoutExt = removeExtension(filename);
    string backupFilename = getCorrectDataPath(filenameWithoutExt + ".bak");

    cout << "Dang thu tai file chinh: " << filePath << endl;
    MyHashTable<string, MonAn> dsMon = loadMonAnInternal(filePath);

    if (!dsMon.empty()) {
        return dsMon;
    }

    cout << "File chinh loi/trong. Dang thu khoi phuc tu: " << backupFilename << endl;
    MyHashTable<string, MonAn> backupMon = loadMonAnInternal(backupFilename);

    if (!backupMon.empty()) {
        cout << "Khoi phuc thanh cong tu file backup. Dang ghi de file chinh." << endl;
        saveMonAnInternal(filePath, backupMon);
        return backupMon;
    }

    cout << "Khong the tai du lieu tu ca file chinh lan backup." << endl;
    return MyHashTable<string, MonAn>(100);
}

void DataLoader::saveMonAn(const string& filename, const MyHashTable<string, MonAn>& dsMon) {
    string filePath = getCorrectDataPath(filename);
    string filenameWithoutExt = removeExtension(filename);
    string backupFilename = getCorrectDataPath(filenameWithoutExt + ".bak");
    string tempFilename = getCorrectDataPath(filenameWithoutExt + ".tmp");

    cout << "DEBUG: filename = " << filePath << endl;
    cout << "DEBUG: backupFilename = " << backupFilename << endl;
    cout << "DEBUG: tempFilename = " << tempFilename << endl;

    saveMonAnInternal(tempFilename, dsMon);

    if (remove(backupFilename.c_str()) != 0 && errno != ENOENT) {
        cerr << "Loi: Khong the xoa file backup cu: " << backupFilename << endl;
    }

    if (fileExists(filePath)) {
        if (rename(filePath.c_str(), backupFilename.c_str()) != 0) {
            cerr << "Loi: Khong the doi ten file chinh thanh file backup: " << filePath << endl;
            return;
        }
    }

    if (rename(tempFilename.c_str(), filePath.c_str()) != 0) {
        cerr << "Loi: Khong the doi ten file tam thanh file chinh: " << tempFilename << endl;

        ifstream src(tempFilename, ios::binary);
        ofstream dst(filePath, ios::binary);
        if (src && dst) {
            dst << src.rdbuf();
            cout << "Da su dung phuong phap copy de luu file." << endl;
        } else {
            cerr << "Loi copy file." << endl;
        }
        return;
    }
    cout << "Da luu du lieu mon an an toan va cap nhat file backup." << endl;
}

bool DataLoader::fileExists(const string& filename) {
    string filePath = filename;
    ifstream file(filePath);
    return file.good();
}

string DataLoader::getCorrectDataPath(const string& filename) {
    string basePath = "C:/Users/Dinh Phuc/CODE-EXERCISE/PBL2/common/Data/";

    size_t lastSlash = filename.find_last_of("/\\");
    string fileNameOnly = (lastSlash != string::npos) ?
                              filename.substr(lastSlash + 1) : filename;

    string fullPath = basePath + fileNameOnly;

    cout << "DataLoader: Duong dan co dinh:" << fullPath << endl;

    ifstream test(fullPath);
    if (test.good()) {
        cout << "DataLoader: File ton tai" << endl;
        return fullPath;
    } else {
        cout << "DataLoader: File KHONG ton tai:" << fullPath << endl;
        return fullPath;
    }
}

QString DataLoader::getCorrectDataPathQ(const QString &fileName)
{
    return QString::fromStdString(getCorrectDataPath(fileName.toStdString()));
}
