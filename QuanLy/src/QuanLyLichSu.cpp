#include "QuanLyLichSu.h"
#include "LichSuLoader.h"
#include "FileManagerHoaDon.h"

QuanLyLichSu::QuanLyLichSu() {}

MyVector<LichSuCL>& QuanLyLichSu::getDanhSachCaLam() {
    return danhSachCaLam;
}

const MyVector<LichSuCL>& QuanLyLichSu::getDanhSachCaLam() const {
    return danhSachCaLam;
}

void QuanLyLichSu::loadFromFile() {
    string filePath = LichSuLoader::getCorrectPath() + "LichSuCaLam.csv";
    danhSachCaLam = LichSuLoader::loadLichSuCaLam(filePath);

    if (!qlMonAn) {
        cerr << "ERROR: qlMonAn la nullptr trong QuanLyLichSu" << endl;
        return;
    }

    for (int i = 0; i < danhSachCaLam.size(); ++i) {
        LichSuCL& lichSu = danhSachCaLam[i];
        QL_DSHoaDon* dsCaLam = lichSu.getQLHoaDon();

        if (!dsCaLam) {
            cerr << "ERROR: QL_DSHoaDon la nullptr" << endl;
            continue;
        }

        dsCaLam->setQLMonAn(qlMonAn);
        cout << "[QuanLyLichSu] Da set QuanLyMonAn cho ca lam " << i << endl;

        FileManagerHoaDon::taiHoaDonTheoCa(*dsCaLam, lichSu.getMaNV(),
                                           lichSu.getGioBatDau(),
                                           lichSu.getGioKetThuc());
    }
}

void QuanLyLichSu::themCaLam(const LichSuCL& caLam) {
    // Kiểm tra trùng thời gian bắt đầu
    for (size_t i = 0; i < danhSachCaLam.size(); i++) {
        if (danhSachCaLam[i].getThoiGianBatDau() == caLam.getThoiGianBatDau()) {
            throw std::runtime_error("[QuanLyLichSu] Da ton tai ca lam voi thoi gian nay!");
        }
    }
    danhSachCaLam.push_back(caLam);
}

bool QuanLyLichSu::xoaCaLam(const std::string& thoiGianBatDau) {
    for (size_t i = 0; i < danhSachCaLam.size(); i++) {
        if (danhSachCaLam[i].getThoiGianBatDau() == thoiGianBatDau) {
            danhSachCaLam.erase(danhSachCaLam.begin() + i);
            return true;
        }
    }
    return false;
}

LichSuCL* QuanLyLichSu::timCaLamTheoThoiGian(const std::string& thoiGianBatDau) {
    for (size_t i = 0; i < danhSachCaLam.size(); i++) {
        if (danhSachCaLam[i].getThoiGianBatDau() == thoiGianBatDau) {
            return &danhSachCaLam[i];
        }
    }
    return nullptr;
}

const LichSuCL* QuanLyLichSu::timCaLamTheoThoiGian(const std::string& thoiGianBatDau) const {
    for (size_t i = 0; i < danhSachCaLam.size(); i++) {
        if (danhSachCaLam[i].getThoiGianBatDau() == thoiGianBatDau) {
            return &danhSachCaLam[i];
        }
    }
    return nullptr;
}

MyVector<LichSuCL> QuanLyLichSu::timCaLamTheoNhanVien(const std::string& maNV) const {
    MyVector<LichSuCL> ketQua;
    for (size_t i = 0; i < danhSachCaLam.size(); i++) {
        if (danhSachCaLam[i].getMaNV() == maNV) {
            ketQua.push_back(danhSachCaLam[i]);
        }
    }
    return ketQua;
}

MyVector<LichSuCL> QuanLyLichSu::timCaLamTheoKhoangNgay(const std::string& tuNgay, const std::string& denNgay) const {
    MyVector<LichSuCL> ketQua;
    for (size_t i = 0; i < danhSachCaLam.size(); i++) {
        std::string ngayBatDau = extractDateFromTime(danhSachCaLam[i].getThoiGianBatDau());
        if (isDateInRange(ngayBatDau, tuNgay, denNgay)) {
            ketQua.push_back(danhSachCaLam[i]);
        }
    }
    return ketQua;
}

long long QuanLyLichSu::tinhTongDoanhThu() const {
    long long tong = 0;
    for (size_t i = 0; i < danhSachCaLam.size(); i++) {
        tong += danhSachCaLam[i].getTongDoanhThu();
    }
    return tong;
}

long long QuanLyLichSu::tinhDoanhThuTheoNhanVien(const std::string& maNV) const {
    long long tong = 0;
    for (size_t i = 0; i < danhSachCaLam.size(); i++) {
        if (danhSachCaLam[i].getMaNV() == maNV) {
            tong += danhSachCaLam[i].getTongDoanhThu();
        }
    }
    return tong;
}

long long QuanLyLichSu::tinhDoanhThuTheoKhoangNgay(const std::string& tuNgay, const std::string& denNgay) const {
    long long tong = 0;
    MyVector<LichSuCL> danhSachLoc = timCaLamTheoKhoangNgay(tuNgay, denNgay);
    for (size_t i = 0; i < danhSachLoc.size(); i++) {
        tong += danhSachLoc[i].getTongDoanhThu();
    }
    return tong;
}

size_t QuanLyLichSu::soLuongCaLam() const {
    return danhSachCaLam.size();
}

bool QuanLyLichSu::tonTaiCaLam(const std::string& thoiGianBatDau) const {
    return timCaLamTheoThoiGian(thoiGianBatDau) != nullptr;
}

void QuanLyLichSu::xoaTatCaCaLam() {
    danhSachCaLam.clear();
}

std::string QuanLyLichSu::extractDateFromTime(const std::string& dateTime) const {
    // Định dạng: "HH:mm:ss dd/MM/yyyy" -> trả về "dd/MM/yyyy"
    size_t spacePos = dateTime.find(' ');
    if (spacePos != std::string::npos && spacePos + 1 < dateTime.length()) {
        return dateTime.substr(spacePos + 1);
    }
    return dateTime;
}

bool QuanLyLichSu::isDateInRange(const std::string& date, const std::string& startDate, const std::string& endDate) const {
    // So sánh chuỗi ngày tháng (định dạng dd/MM/yyyy)
    return date >= startDate && date <= endDate;
}
