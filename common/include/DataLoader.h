#pragma once
#include "NhanVien.h"
#include "MonAn.h"
#include "MyHashTable.h"
#include <string>
#include <QString>

using namespace std;

class DataLoader {
private:
    static string trim(const string& str);
    static int parseInt(const string& str);
    static double parseDouble(const string& str);
    static void parseCaLam(NhanVien& nv, const string& caLamStr);


    // Hàm hỗ trợ cho nhân viên
    static MyHashTable<string, NhanVien> loadNhanVienInternal(const string& filename);
    static void saveNhanVienInternal(const string& filename, const MyHashTable<string, NhanVien>& dsNV);

    // Hàm hỗ trợ cho món ăn
    static MyHashTable<string, MonAn> loadMonAnInternal(const string& filename);
    static void saveMonAnInternal(const string& filename, const MyHashTable<string, MonAn>& dsMon);

public:

    // Hàm dùng cho logic backup của nhân viên
    static MyHashTable<string, NhanVien> loadNhanVien(const string& filename);
    static void saveNhanVien(const string& filename, const MyHashTable<string, NhanVien>& dsNV);

    // Hàm dùng cho logic backup của món ăn
    static MyHashTable<string, MonAn> loadMonAn(const string& filename);
    static void saveMonAn(const string& filename, const MyHashTable<string, MonAn>& dsMon);

    static bool fileExists(const string& filename);

    static string getCorrectDataPath(const string&);
    static QString getCorrectDataPathQ(const QString &fileName);
    static string removeExtension(const std::string& filename);
};
