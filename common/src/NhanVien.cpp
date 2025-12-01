#include "NhanVien.h"
#include <iostream>
#include <iomanip>
#include <stdexcept>
#include <sstream>
#include <ctime>
using namespace std;

NhanVien::NhanVien(const string& ma, const string& ten, const string& cv,
                   const string& dt, const string& password)
    : MaNV(ma), hoTen(ten), chucVu(cv), sdt(dt), password(password) {}

NhanVien::NhanVien(const NhanVien& other)
    : MaNV(other.MaNV),
    hoTen(other.hoTen),
    chucVu(other.chucVu),
    sdt(other.sdt),
    password(other.password),
    danhSachCaLam(other.danhSachCaLam) {}

NhanVien::NhanVien(NhanVien&& other) noexcept
    : MaNV(move(other.MaNV)),
    hoTen(move(other.hoTen)),
    chucVu(move(other.chucVu)),
    sdt(move(other.sdt)),
    password(other.password),
    danhSachCaLam(move(other.danhSachCaLam)) {}

// Getter methods
const string& NhanVien::getMaNV() const { return MaNV; }
const string& NhanVien::getHoTen() const { return hoTen; }
const string& NhanVien::getChucVu() const { return chucVu; }
const string& NhanVien::getSDT() const { return sdt; }
const string& NhanVien::getPassword() const { return password; }
const MyVector<CaLam>& NhanVien::getDanhSachLam() const { return danhSachCaLam; }

// Setter methods
void NhanVien::setHoTen(const string& ten) { hoTen = ten; }
void NhanVien::setChucVu(const string& cv) { chucVu = cv; }
void NhanVien::setSDT(const string& dt) { sdt = dt; }
void NhanVien::setPassword(const string& password) { this->password = password; }

// Ca lam methods
void NhanVien::themCaLam(const CaLam& ca) {
    for (size_t i = 0; i < danhSachCaLam.size(); i++) {
        if (danhSachCaLam[i] == ca) {
            throw invalid_argument("Ca lam da ton tai: " + ca.toString());
        }
    }
    danhSachCaLam.push_back(ca);
}

void NhanVien::themCaLam(CaLam&& ca) {
    for (size_t i = 0; i < danhSachCaLam.size(); i++) {
        if (danhSachCaLam[i] == ca) {
            throw invalid_argument("Ca lam da ton tai: " + ca.toString());
        }
    }
    danhSachCaLam.push_back(move(ca));
}

void NhanVien::xoaCaLam(int soLuong, const MyVector<int>& chiSoXoa) {
    if (soLuong <= 0 || chiSoXoa.size() == 0) {
        throw invalid_argument("Danh sach chi so ca lam can xoa khong hop le.");
    }

    // Sao chép danh sách chỉ số vào MyVector tạm
    MyVector<int> chiSoSapXep = chiSoXoa;

    // Sắp xếp giảm dần (simple selection/in-place sort) -- không dùng STL
    for (size_t i = 0; i < chiSoSapXep.size(); ++i) {
        for (size_t j = i + 1; j < chiSoSapXep.size(); ++j) {
            if (chiSoSapXep[i] < chiSoSapXep[j]) {
                int tmp = chiSoSapXep[i];
                chiSoSapXep[i] = chiSoSapXep[j];
                chiSoSapXep[j] = tmp;
            }
        }
    }

    int daXoa = 0;
    // Duyệt chiSoSapXep (đã giảm dần): xóa từ lớn xuống nhỏ để tránh lệch chỉ số
    for (size_t k = 0; k < chiSoSapXep.size() && daXoa < soLuong; ++k) {
        int index = chiSoSapXep[k];

        // Kiểm tra hợp lệ
        if (index < 0 || index >= static_cast<int>(danhSachCaLam.size())) {
            cout << " Chi so khong hop le: " << index << endl;
            continue;
        }

        // Xóa phần tử tại vị trí index
        danhSachCaLam.erase(danhSachCaLam.begin() + index);
        ++daXoa;
    }

    if (daXoa == 0) {
        throw invalid_argument("Khong co ca lam nao duoc xoa!");
    } else {
        cout << "Da xoa " << daXoa << " ca lam thanh cong.\n";
    }
}

void NhanVien::clearCaLam() {
    danhSachCaLam.clear();
}

void NhanVien::showCaLam() const {
    cout << "Danh sach ca lam cua nhan vien " << hoTen << ":" << endl;
    if (danhSachCaLam.empty()) {
        cout << "  - Khong co ca lam nao." << endl;
        return;
    }
    for (size_t i = 0; i < danhSachCaLam.size(); i++) {
        cout << "  " << (i + 1) << ". " << danhSachCaLam[i].toString() << endl;
    }
}

bool NhanVien::isValid() const {
    return !MaNV.empty() && !hoTen.empty() && !chucVu.empty() &&
           !sdt.empty() && password != "" &&
           kiemTraSDT(sdt);
}

bool NhanVien::isLamCa(const CaLam& ca) const {
    for (size_t i = 0; i < danhSachCaLam.size(); i++) {
        if (danhSachCaLam[i] == ca) {
            return true;
        }
    }
    return false;
}

bool NhanVien::isTrungLich(const NhanVien& other) const {
    for (size_t i = 0; i < danhSachCaLam.size(); i++) {
        for (size_t j = 0; j < other.danhSachCaLam.size(); j++) {
            if (danhSachCaLam[i] == other.danhSachCaLam[j]) {
                return true;
            }
        }
    }
    return false;
}

bool NhanVien::operator==(const NhanVien& other) const {
    return MaNV == other.MaNV;
}

bool NhanVien::operator!=(const NhanVien& other) const {
    return !(*this == other);
}

NhanVien& NhanVien::operator=(const NhanVien& other) {
    if (this != &other) {
        MaNV = other.MaNV;
        hoTen = other.hoTen;
        chucVu = other.chucVu;
        sdt = other.sdt;
        password = other.password;
        danhSachCaLam = other.danhSachCaLam;
    }
    return *this;
}

NhanVien& NhanVien::operator=(NhanVien&& other) noexcept {
    if (this != &other) {
        MaNV = move(other.MaNV);
        hoTen = move(other.hoTen);
        chucVu = move(other.chucVu);
        sdt = move(other.sdt);
        password = other.password;
        danhSachCaLam = move(other.danhSachCaLam);
    }
    return *this;
}

ostream& operator<<(ostream& os, const NhanVien& nv) {
    os << left << setw(8) << nv.MaNV
       << setw(25) << nv.hoTen
       << setw(15) << nv.chucVu
       << setw(12) << nv.sdt
       << setw(12) << nv.password
       << setw(6) << nv.danhSachCaLam.size() << " ca";

    if (!nv.danhSachCaLam.empty()) {
        os << " (";
        for (size_t i = 0; i < nv.danhSachCaLam.size(); i++) {
            if (i > 0) os << ", ";
            os << nv.danhSachCaLam[i].toString();
        }
        os << ")";
    }

    return os;
}


string NhanVien::getCaLamAsString() const {
    string result;
    for (size_t i = 0; i < danhSachCaLam.size(); i++) {
        if (i > 0) result += " | ";
        result += danhSachCaLam[i].toString();
    }
    return result;
}


bool NhanVien::kiemTraSDT(const string& sdt) {
    if (sdt.length() != 10) return false;

    if (sdt[0] != '0') return false;

    for (size_t i = 0; i < sdt.length();i++) {
        if (!isdigit(sdt[i])) return false;
    }

    string mang = sdt.substr(0, 3);
    string nhaMang[] = {
        // Viettel
        "032", "033", "034", "035", "036", "037", "038", "039", "086",
        // Vinaphone
        "081", "082", "083", "084", "085", "088", "091", "094",
        // Mobifone
        "070", "076", "077", "078", "079", "089", "090", "093",
        // Vietnamobile
        "052", "056", "058", "092",
        // Gmobile
        "059", "099",
        // Itelecom
        "087",
        // Reddi
        "055"
    };

    bool hopLe = false;
    for (const string& m : nhaMang) {
        if (mang == m) {
            hopLe = true;
            break;
        }
    }
    if (!hopLe) {
        cout << "Dau so " << mang << " khong hop le!" << endl;
        cout << "Cac dau so hop le: 032-039, 070, 076-079, 081-085, 086-094, 099" << endl;
        return false;
    }

    return true;
}

string NhanVien::nhapSDT() {
    string sdt;
    cout << "Nhap so dien thoai (10 chu so): ";
    while(true) {
        getline(cin, sdt);

        if (sdt == "ESC" || sdt == "esc" || sdt == "thoat") {
            return "huy";
        }

        if (kiemTraSDT(sdt)) {
            return sdt;
        } else {
            cout << "So dien thoai khong hop le. Vui long nhap lai." << endl;
        }
    }
    return sdt;
}

bool NhanVien::kiemTraMaNV(const string& maNV) {
    if (maNV.empty()) return false;
    if (maNV.length() < 3) {
        cout << "Ma NV phai co it nhat 3 ky tu (VD: NV001)!" << endl;
        return false;
    }

    if (maNV.substr(0, 2) != "NV") {
        cout << "Ma NV phai bat dau la 'NV' ";
            return false;
    }

    string numberPart = maNV.substr(2);
    for (size_t i = 0; i < numberPart.length(); i++) {
        if (!isdigit(numberPart[i])) {
            cout << "Phan sau 'NV' phai la so (VD: NV001)!" << endl;
            return false;
        }
    }

    if (numberPart.length() > 0) {
        int number = stoi(numberPart);
        if (number <= 0) {
            cout << "So thu tu phai lon hon 0 (VD: NV001)!" << endl;
            return false;
        }
    }
    return true;
}
