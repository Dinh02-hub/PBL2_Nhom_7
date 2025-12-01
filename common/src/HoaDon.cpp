#include "HoaDon.h"
#include <QDebug>
#include <filesystem>
#include "HamHoTro.h"

HoaDon::HoaDon() {
    this->maHD = taoMaHD();

    time_t now = time(0);
    tm *ltm = localtime(&now);
    char buffer[80];
    strftime(buffer, sizeof(buffer), "%H:%M:%S %d-%m-%Y", ltm);
    this->thoiGianTao = string(buffer);

    this->phanTramGiamGia = 0.0;
    this->giamGiaTrucTiep = 0;
    this->phuongThucThanhToan = -1;
}

HoaDon::~HoaDon(){
}

string HoaDon::taoMaHD() {
    // Sử dụng timestamp để đảm bảo mã là duy nhất
    long long timestamp = static_cast<long long>(time(0));
    stringstream ss;
    ss << "HD" << timestamp; // Ví dụ: HD1678886400
    return ss.str();
}

// === CÁC PHƯƠNG THỨC PUBLIC ===
void HoaDon::themMonVoiSoLuong(const MonAn& mon, int soLuong) {
    if (soLuong <= 0) {
        cout << "-> Loi: So luong them vao phai lon hon 0.\n";
        return;
    }

    const string& maMon = mon.get_MaMon();
    ChiTietHoaDon* item = dsMonDaChon.find(maMon);

    if (item != nullptr) {
        item->soLuong += soLuong;
        cout << "[DEBUG] Cap nhat mon: " << maMon << " so luong: " << item->soLuong << endl;
    } else {
        ChiTietHoaDon newItem;
        newItem.monAn = mon;
        newItem.soLuong = soLuong;
        dsMonDaChon.insert(maMon, newItem);
    }
}

void HoaDon::thayDoiSoLuong(const string& maMon, int soLuongMoi) {
    if (soLuongMoi < 0) {
        cout << "-> Loi: So luong moi khong the am.\n";
        return;
    }

    ChiTietHoaDon* item = dsMonDaChon.find(maMon); // TÌM KIẾM O(1)

    if (item != nullptr) {
        if (soLuongMoi == 0) {
            dsMonDaChon.remove(maMon); // SỬA: Dùng remove(Key) thay vì erase(Iterator)
            cout << "-> Da xoa mon " << maMon << " khoi hoa don.\n";
        } else {
            item->soLuong = soLuongMoi;
            cout << "-> Da cap nhat so luong mon " << maMon << " thanh " << soLuongMoi << ".\n";
        }
    } else {
        cout << "-> Loi: Khong tim thay mon " << maMon << " trong hoa don.\n";
    }
}


void HoaDon::xoaMon(const string& maMon) {
    if (dsMonDaChon.remove(maMon)) { // Xóa O(1)
        cout << "-> Da xoa mon " << maMon << " khoi hoa don.\n";
    } else {
        cout << "-> Loi: Khong tim thay mon " << maMon << " trong hoa don de xoa.\n";
    }
}

long long HoaDon::tinhTongTienTruocGiam() const {
    long long tong = 0;
    for (auto it = dsMonDaChon.begin(); it != dsMonDaChon.end(); ++it) {
        if (it->second.soLuong > 0) {
            tong += 1LL * it->second.monAn.get_GiaMon() * it->second.soLuong;
        }
    }
    return tong;
}

long long HoaDon::tinhTienGiam() const {
    // Ưu tiên giảm giá trực tiếp (nếu có)
    if (giamGiaTrucTiep > 0) {
        return giamGiaTrucTiep;
    }
    // Nếu không, tính theo phần trăm
    return static_cast<long long>(tinhTongTienTruocGiam() * phanTramGiamGia);
}

long long HoaDon::tinhTongTienSauGiam() const {
    long long tongTruoc = tinhTongTienTruocGiam();
    long long tienGiam = tinhTienGiam();

    long long tongSau = tongTruoc - tienGiam;
    if (tongSau < 0)
        tongSau = 0;

    return tongSau;
}

void HoaDon::inHoaDonRaFileTXT(const string& tenFile, const string& maNV) const {
    // --- Đường dẫn tuyệt đối ---
    string folderPath = "C:/Users/Dinh Phuc/CODE-EXERCISE/PBL2/InHD/";
    filesystem::create_directories(folderPath); // tạo thư mục nếu chưa có

    string filePath = folderPath + tenFile + ".txt";

    ofstream outFile(filePath);
    if (!outFile.is_open()) {
        cerr << "[Loi] Khong the mo file de ghi hoa don: " << filePath << endl;
        return;
    }

    // --- Nội dung hóa đơn ---
    outFile << "-------------------------------------------------------------\n";
    outFile << "                     HOA DON THANH TOAN                      \n";
    outFile << "Ma HD: " << this->maHD
            << "       Thoi gian: " << this->thoiGianTao << "\n";
    outFile << "Ma NV: " << maNV << endl;
    outFile << "-------------------------------------------------------------\n";

    outFile << left << setw(8) << "Ma"
            << left << setw(20) << "Ten Mon"
            << right << setw(10) << "So Luong"
            << right << setw(13) << "Thanh Tien" << endl;
    outFile << "-------------------------------------------------------------\n";

    if (dsMonDaChon.empty()) {
        outFile << "(Hoa don chua co mon nao)\n";
    } else {
        // Sửa ở đây: dùng iterator và lấy it->second
        for (auto it = dsMonDaChon.begin(); it != dsMonDaChon.end(); ++it) {
            const ChiTietHoaDon& item = it->second;
            outFile << left << setw(8) << item.monAn.get_MaMon()
                    << left << setw(20) << item.monAn.get_TenMon()
                    << right << setw(10) << item.soLuong
                    << right << setw(13)
                    << HamHoTro::formatCurrency(
                           static_cast<long long>(item.monAn.get_GiaMon()) * item.soLuong)
                    << endl;
        }
    }

    outFile << "-------------------------------------------------------------\n";
    long long tongTruocGiam = tinhTongTienTruocGiam();
    outFile << left << setw(48) << "Tong tien hang:" << right << setw(12)
            << HamHoTro::formatCurrency(tongTruocGiam) << endl;

    if (phanTramGiamGia > 0) {
        long long tienGiam = tinhTienGiam();
        outFile << left << setw(48)
                << ("Giam gia (" + to_string(static_cast<int>(phanTramGiamGia * 100)) + "%):")
                << right << setw(12) << "- " + HamHoTro::formatCurrency(tienGiam) << endl;
    } else if (giamGiaTrucTiep > 0) {
        long long tienGiam = tinhTienGiam();
        outFile << left << setw(48) << "Giam gia:" << right << setw(12)
                << "- " + HamHoTro::formatCurrency(tienGiam) << endl;
    }

    outFile << "=============================================================\n";
    outFile << left << setw(48) << "THANH TOAN:"
            << right << setw(12) << HamHoTro::formatCurrency(tinhTongTienSauGiam()) << endl;
    outFile << "-------------------------------------------------------------\n";

    // --- Thêm dòng địa chỉ nhà hàng ---
    outFile << "\nDia chi nha hang cua Phuc va Lam\n";

    outFile.close();
    cout << "[SUCCESS] Da in hoa don ra file: " << filePath << endl;
}

// === GETTERS ===
string HoaDon::get_MaHD() const {
    return this->maHD;
}

string HoaDon::get_thoiGianTao() const {
    return this->thoiGianTao;
}

double HoaDon::get_PhanTramGiamGia() const{
    return this->phanTramGiamGia;
}

int HoaDon::get_PhuongThucThanhToan() const {
    return this->phuongThucThanhToan;
}

const MyHashTable<string, ChiTietHoaDon>& HoaDon::get_DSMonDaChon() const {
    return this->dsMonDaChon;
}

long long HoaDon::get_GiamGiaTrucTiep() const {
    return this->giamGiaTrucTiep;
}

// === SETTERS & GÁN ===
void HoaDon::set_maHD(const string& MaHD){
    this->maHD = MaHD;
}

void HoaDon::set_thoiGianTao(const string& TG){
    this->thoiGianTao = TG;
}

void HoaDon::set_PhanTramGiamGia(double phanTram) {
    if (phanTram >= 0.0 && phanTram <= 1.0) {
        this->phanTramGiamGia = phanTram;
        this->giamGiaTrucTiep = 0; // Đảm bảo chỉ dùng 1 loại giảm giá
    } else {
        qDebug() << "Loi: Phan tram giam gia khong hop le.";
    }
}

void HoaDon::set_GiamGiaTrucTiep(long long giamGia) {
    if (giamGia >= 0) {
        this->giamGiaTrucTiep = giamGia;
        this->phanTramGiamGia = 0.0; // Đảm bảo chỉ dùng 1 loại giảm giá
    } else {
        qDebug() << "Loi: Giam gia truc tiep khong hop le.";
    }
}

void HoaDon::set_PhuongThucThanhToan(int method) {
    if (method > -1 && method <= 1) {
        this->phuongThucThanhToan = method;
    } else {
        cout << "Phuong thuc thanh toan khong hop le" << endl;
    }
}

HoaDon::HoaDon(const HoaDon& other)
    : maHD(other.maHD),
    thoiGianTao(other.thoiGianTao),
    dsMonDaChon(other.dsMonDaChon),
    phanTramGiamGia(other.phanTramGiamGia),
    giamGiaTrucTiep(other.giamGiaTrucTiep),
    phuongThucThanhToan(other.phuongThucThanhToan)
{}

HoaDon& HoaDon::operator=(const HoaDon& other) {
    if (this != &other) {
        maHD = other.maHD;
        thoiGianTao = other.thoiGianTao;
        dsMonDaChon = other.dsMonDaChon;
        phanTramGiamGia = other.phanTramGiamGia;
        giamGiaTrucTiep = other.giamGiaTrucTiep;
        phuongThucThanhToan = other.phuongThucThanhToan;
    }
    return *this;
}
