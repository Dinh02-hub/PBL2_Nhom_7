#include "LichSuCL.h"

// Constructor mặc định
LichSuCL::LichSuCL()
    : thoiGianBatDau(""), thoiGianKetThuc(""), maNV(""), tongDoanhThu(0), qlHoaDon(nullptr) {
    qlHoaDon = new QL_DSHoaDon();
}

// Constructor có tham số
LichSuCL::LichSuCL(const string& startTime, const string& endTime,

                   const string& employeeID, long long revenue)
    : thoiGianBatDau(startTime), thoiGianKetThuc(endTime),
    maNV(employeeID), tongDoanhThu(revenue) {

    qlHoaDon = new QL_DSHoaDon();
    if (qlHoaDon) {
        qlHoaDon->setMaNhanVienHienTai(maNV);
    }
}

LichSuCL::~LichSuCL() {
    if (qlHoaDon) {
        delete qlHoaDon;
        qlHoaDon = nullptr;
    }
}

LichSuCL::LichSuCL(const LichSuCL& other)
    : thoiGianBatDau(other.thoiGianBatDau),
    thoiGianKetThuc(other.thoiGianKetThuc),
    maNV(other.maNV),
    tongDoanhThu(other.tongDoanhThu)
{
    if (other.qlHoaDon) {
        qlHoaDon = new QL_DSHoaDon(*(other.qlHoaDon));
    } else {
        qlHoaDon = nullptr;
    }
}

LichSuCL& LichSuCL::operator=(const LichSuCL& other) {
    if (this != &other) {
        delete qlHoaDon;

        thoiGianBatDau = other.thoiGianBatDau;
        thoiGianKetThuc = other.thoiGianKetThuc;
        maNV = other.maNV;
        tongDoanhThu = other.tongDoanhThu;

        if (other.qlHoaDon) {
            qlHoaDon = new QL_DSHoaDon(*(other.qlHoaDon));
        } else {
            qlHoaDon = nullptr;
        }
    }
    return *this;
}

// Getter methods

string LichSuCL::getThoiGianBatDau() const { return thoiGianBatDau;

}

string LichSuCL::getThoiGianKetThuc() const { return thoiGianKetThuc; }

string LichSuCL::getMaNV() const { return maNV; }

long long LichSuCL::getTongDoanhThu() const { return tongDoanhThu; }

QL_DSHoaDon* LichSuCL::getQLHoaDon() const {
    if (!qlHoaDon) {
        // Debug loi
        std::cerr << "WARNING: qlHoaDon is null for ca lam: " << maNV << " - " << thoiGianBatDau << std::endl;
    }
    return qlHoaDon;

}

// Setter methods

void LichSuCL::setThoiGianBatDau(const string& startTime) { thoiGianBatDau = startTime; }

void LichSuCL::setThoiGianKetThuc(const string& endTime) { thoiGianKetThuc = endTime; }

void LichSuCL::setMaNV(const string& employeeID) { maNV = employeeID; }

void LichSuCL::setTongDoanhThu(long long revenue) { tongDoanhThu = revenue; }

// Chuyển đổi sang chuỗi để lưu file
string LichSuCL::toString() const { return thoiGianBatDau + ";" + thoiGianKetThuc + ";" + maNV + ";" + to_string(tongDoanhThu); }

LichSuCL LichSuCL::fromString(const string& data) {
    LichSuCL lichSu;

    size_t pos1 = data.find(';');
    if (pos1 == string::npos) return lichSu;
    lichSu.thoiGianBatDau = data.substr(0, pos1);

    size_t pos2 = data.find(';', pos1 + 1);
    if (pos2 == string::npos) return lichSu;
    lichSu.thoiGianKetThuc = data.substr(pos1 + 1, pos2 - pos1 - 1);

    size_t pos3 = data.find(';', pos2 + 1);
    if (pos3 == string::npos) return lichSu;
    lichSu.maNV = data.substr(pos2 + 1, pos3 - pos2 - 1);

    string revenueStr = data.substr(pos3 + 1);

    try {
        lichSu.tongDoanhThu = stoll(revenueStr);
    } catch (const exception& e) {
        lichSu.tongDoanhThu = 0;
    }

    // KIEM TRA DINH DANG NGAY
    cout << "LichSuCL: Thoi gian bat dau tu file: " << lichSu.thoiGianBatDau << endl;

    return lichSu;
}

string LichSuCL::getNgay() const {
    size_t pos = thoiGianBatDau.find(' ');
    if (pos != string::npos) {
        return thoiGianBatDau.substr(pos + 1);
    }
    return "";
}

std::string LichSuCL::getGioBatDau() const {
    return thoiGianBatDau;
}

std::string LichSuCL::getGioKetThuc() const {
    return thoiGianKetThuc;
}

void LichSuCL::setQLMonAn(QuanLyMonAn* qlMonAn) {
    if (qlHoaDon) {
        qlHoaDon->setQLMonAn(qlMonAn);
    }
}
