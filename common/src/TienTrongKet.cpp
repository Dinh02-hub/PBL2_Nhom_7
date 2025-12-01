#include "TienTrongKet.h"
using namespace std;

string TienTrongKet::getFilePath() {
    return "C:/Users/Dinh Phuc/CODE-EXERCISE/PBL2/common/Data/TienTrongKet.csv";
}

string TienTrongKet::getBackupPath() {
    return "C:/Users/Dinh Phuc/CODE-EXERCISE/PBL2/common/Data/TienTrongKet.bak";
}

string TienTrongKet::getCurrentTime() {
    time_t now = time(nullptr);
    tm *ltm = localtime(&now);
    char buf[32];
    strftime(buf, sizeof(buf), "%H:%M:%S-%d/%m/%Y", ltm);
    return string(buf);
}

long long TienTrongKet::docTienMoiNhat() {
    string filePath = getFilePath();
    string backupPath = getBackupPath();

    auto docFile = [](const string& path) -> long long {
        ifstream f(path);
        if (!f.is_open()) {
            cerr << "[TienTrongKet] Khong mo duoc file: " << path << "\n";
            return -1;
        }

        string line, last;
        while (getline(f, line)) {
            if (!line.empty()) last = line;
        }
        f.close();

        if (last.empty()) {
            cerr << "[TienTrongKet] File trong: " << path << "\n";
            return -1;
        }

        size_t pos = last.find(';');
        if (pos == string::npos) {
            cerr << "[TienTrongKet] Dong loi dinh dang: " << last << "\n";
            return -1;
        }

        string soTienStr = last.substr(pos + 1);
        try {
            return stoll(soTienStr);
        } catch (...) {
            cerr << "[TienTrongKet] Khong the chuyen tien: " << soTienStr << "\n";
            return -1;
        }
    };

    long long tien = docFile(filePath);
    if (tien >= 0) return tien;

    cerr << "[TienTrongKet] Loi doc file chinh, thu doc backup\n";
    tien = docFile(backupPath);
    if (tien >= 0) {
        cerr << "[TienTrongKet] Da lay tien tu file backup: " << tien << " đ\n";
        // Tự động phục hồi file chính từ backup
        ofstream f(filePath, ios::trunc);
        if (f.is_open()) {
            f << getCurrentTime() << ";" << tien << "\n";
            f.close();
            cerr << "[TienTrongKet] Da phuc hoi file chinh tu backup\n";
        } else {
            cerr << "[TienTrongKet] Khong the phuc hoi file chinh tu backup\n";
        }
        return tien;
    }

    cerr << "[TienTrongKet] Khong doc duoc file chinh lan backup, tra ve 0\n";
    return 0;
}

void TienTrongKet::ghiTien(long long soTien) {
    string filePath = getFilePath();
    string backupPath = getBackupPath();

    ifstream original(filePath);
    ofstream backup(backupPath, ios::trunc);
    if (backup.is_open()) {
        if (original.is_open()) {
            string line;
            while (getline(original, line)) {
                backup << line << "\n";
            }
            cerr << "[TienTrongKet] Da ghi backup vao " << backupPath << "\n";
            original.close();
        } else {
            cerr << "[TienTrongKet] Khong mo duoc file goc de sao luu\n";
        }
        backup.close();
    } else {
        cerr << "[TienTrongKet] Khong the mo file backup de ghi\n";
    }

    ofstream f(filePath, ios::app);
    if (!f.is_open()) {
        cerr << "[TienTrongKet] Khong the ghi file tien ket\n";
        return;
    }

    f << getCurrentTime() << ";" << soTien << "\n";
    f.close();
    cerr << "[TienTrongKet] Ghi thanh cong: " << soTien << " đ\n";
}
