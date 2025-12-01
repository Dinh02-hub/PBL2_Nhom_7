#include "LichSuLoader.h"

MyVector<LichSuCL> LichSuLoader::loadLichSuCaLam(const string& filePath) {
    MyVector<LichSuCL> danhSach = loadSimple(filePath);
    if (!danhSach.empty()) {
        cout << "[Lich Su Loader] Da tai" << danhSach.size() << " ca lam tu file chinh" << endl;
        return danhSach;
    }

    string backupPath = getBackupPath(filePath);
    cout << "[LichSuLoader] File chinh loi: " << backupPath << endl;

    danhSach = loadSimple(backupPath);
    if (!danhSach.empty()) {
        cout << "[LichSuLoader] Da khoi phuc " << danhSach.size() << " ca lam tu backup" << endl;
        saveSimple(filePath, danhSach);
        cout << "[LichSuLoader] Da tu dong khoi phuc file chinh tu backup" << endl;
    } else {
        cout << "[LichSuLoader] Khong doc duoc ca file chinh va backup" << endl;
    }

    return danhSach;
}

void LichSuLoader::saveLichSuCaLam(const string& filePath, const MyVector<LichSuCL>& danhSach) {
    string backupPath = getBackupPath(filePath);
    saveSimple(backupPath, danhSach);
    cout << "[LichSuLoader] Da luu backup: " << backupPath << endl;

    saveSimple(filePath, danhSach);
    cout << "[LichSuLoader] Da luu file chinh: " << filePath << endl;
    cout << "[LichSuLoader] Tong cong da luu " << danhSach.size() << " ca lam (+backup)" << endl;
}

MyVector<LichSuCL> LichSuLoader::loadSimple(const string& filePath) {
    MyVector<LichSuCL> danhSach;

    ifstream file(filePath);
    if (!file.is_open()) {
        cout << "[LichSuLoader] Khong the mo file: " << filePath << endl;
        return danhSach;
    }

    string line;
    int count = 0;

    while (getline(file, line)) {
        if (line.empty()) continue;

        LichSuCL caLam = LichSuCL::fromString(line);
        if (caLam.getThoiGianBatDau() != "") {
            danhSach.push_back(caLam);
            count++;
        } else {
            cout << "[LichSuLoader] Dong loi dinh dang: " << line << endl;
        }
    }

    file.close();
    cout << "[LichSuLoader] Da tai " << count << " ca lam tu: " << filePath << endl;
    return danhSach;
}

void LichSuLoader::saveSimple(const string& filePath, const MyVector<LichSuCL>& danhSach) {
    ofstream file(filePath);
    if (!file.is_open()) {
        cout << "[LichSuLoader] Khong the ghi file: " << filePath << endl;
        return;
    }

    for (size_t i = 0; i < danhSach.size(); i++) {
        file << danhSach[i].toString() << endl;
    }

    file.close();
    cout << "[LichSuLoader] Da ghi " << danhSach.size() << " ca lam vao: " << filePath << endl;
}

string LichSuLoader::getBackupPath(const string& filePath) {
    size_t lastDot = filePath.find_last_of('.');
    if (lastDot == string::npos) {
        return filePath + ".bak";
    }

    string baseName = filePath.substr(0, lastDot);
    return baseName + ".bak";
}

string LichSuLoader::getCorrectPath() {
    return "C:/Users/Dinh Phuc/CODE-EXERCISE/PBL2/common/Data/";
}

