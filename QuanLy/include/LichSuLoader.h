#ifndef LICHSULOADER_H
#define LICHSULOADER_H

#include <iostream>
#include <fstream>
#include <string>
#include <sstream>
#include "MyHashTable.h"
#include "MyVector.h"
#include "LichSuCL.h"

class LichSuLoader {
private:
    static MyVector<LichSuCL> loadSimple(const string& filePath);
    static void saveSimple(const string& filePath, const MyVector<LichSuCL>& danhSach);
    static string getBackupPath(const string& filePath);

public:
    static MyVector<LichSuCL> loadLichSuCaLam(const string& filePath);
    static void saveLichSuCaLam(const string& filePath, const MyVector<LichSuCL>& danhSach);
    static string getCorrectPath();
};

#endif // LICHSULOADER_H
