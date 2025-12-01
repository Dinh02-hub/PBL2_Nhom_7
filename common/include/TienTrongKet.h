#ifndef TIENTRONGKET_H
#define TIENTRONGKET_H

#include <string>
#include <fstream>
#include <ctime>
#include <iostream>

class TienTrongKet {
public:
    static std::string getFilePath();
    static std::string getBackupPath();
    static std::string getCurrentTime();
    static long long docTienMoiNhat();
    static void ghiTien(long long soTien);
};

#endif // TIENTRONGKET_H
