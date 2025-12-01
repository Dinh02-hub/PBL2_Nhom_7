#include "QL_DSHoaDon.h"
#include "DataLoader.h"
#include "MyHashTable.h"
#include "HamHoTro.h"
#include <iostream>
#include <iomanip>
using namespace std;

QL_DSHoaDon::QL_DSHoaDon()
    : ql_dsMon(nullptr), maNVHienTai("") {}

QL_DSHoaDon::QL_DSHoaDon(QuanLyMonAn* ql_dsmon)
    : ql_dsMon(ql_dsmon) {
    cout << "[QL_DSHoaDon] Khoi tao thanh cong. Quan ly Mon An: "
         << (ql_dsMon ? "Co" : "Khong") << endl;
}

QL_DSHoaDon::~QL_DSHoaDon() {}

QL_DSHoaDon::QL_DSHoaDon(const QL_DSHoaDon& other)
    : dsHoaDon(other.dsHoaDon), ql_dsMon(other.ql_dsMon), maNVHienTai(other.maNVHienTai) {}

HoaDon* QL_DSHoaDon::taoHoaDonMoi() {
    HoaDon* hd = new HoaDon();
    return hd;
}

// Thao tác với hóa đơn

HoaDon* QL_DSHoaDon::timHoaDon(const string& maHD) {
    if (maHD.empty()) {
        cout << "[QL_DSHoaDon] Loi: Ma hoa don rong!" << endl;
        return nullptr;
    }

    HoaDon* found = dsHoaDon.find(maHD);
    if (!found) {
        cout << "[QL_DSHoaDon] Khong tim thay hoa don: " << maHD << endl;
        return nullptr;
    }

    return found;
}

void QL_DSHoaDon::themHoaDonDaXacNhan(const HoaDon& confirmedHoaDon) {
    string maHD = confirmedHoaDon.get_MaHD();
    HoaDon* found = dsHoaDon.find(maHD);

    if (found != nullptr) {
        dsHoaDon.remove(maHD);
        cout << "[QL_DSHoaDon] Da xoa ban sao cu cua HD: " << maHD << endl;
    }

    dsHoaDon.insert(maHD, confirmedHoaDon);
    cout << "[QL_DSHoaDon] Da them/cap nhat HD: " << maHD << " vao danh sach." << endl;
}

bool QL_DSHoaDon::xoaHoaDon(const string& maHD) {
    if (maHD.empty()) {
        cout << "Ma hoa don trong" << endl;
        return false;
    }

    if (!dsHoaDon.count(maHD)) {
        cout << "Khong tim thay hoa don " << maHD << endl;
        return false;
    }

    if (dsHoaDon.remove(maHD)) {
        cout << "Da xoa thanh cong hoa don: " << maHD << endl;
    } else cout << "Khong the xoa hoa don " << maHD << " duoc" << endl;

    return dsHoaDon.remove(maHD);
}

void QL_DSHoaDon::hienThiDanhSach(bool chiHienThiChuaThanhToan) const {
    cout << "\n--- DANH SÁCH HÓA ĐƠN ---\n";
    cout << "-------------------------------------------------------------------------------\n";
    cout << left << setw(18) << "Ma HD"
         << left << setw(22) << "Thoi Gian Tao"
         << right << setw(15) << "Tong Tien"
         << right << setw(20) << "Trang Thai TT" << endl;
    cout << "-------------------------------------------------------------------------------\n";

    int count = 0;

    for (auto it = dsHoaDon.begin(); it != dsHoaDon.end(); ++it) {
        const HoaDon& hd = it->second;

        if (chiHienThiChuaThanhToan && hd.get_PhuongThucThanhToan() != -1)
            continue;

        cout << left << setw(18) << hd.get_MaHD()
             << left << setw(22) << hd.get_thoiGianTao()
             << right << setw(15) << hd.tinhTongTienSauGiam();

        string trangThaiText;
        int pttt = hd.get_PhuongThucThanhToan();
        if (pttt == 0) trangThaiText = "Tien mat";
        else if (pttt == 1) trangThaiText = "Chuyen khoan";
        else trangThaiText = "Chua xac nhan";

        cout << right << setw(20) << trangThaiText << endl;
        count++;
    }

    if (count == 0) {
        cout << (chiHienThiChuaThanhToan ?
                     "(Khong co hoa don nao chua xac nhan)\n" :
                     "(Danh sach hoa don trong)\n");
    }
    cout << "-------------------------------------------------------------------------------\n";
}

// ============================== Thống kê & xử lý logic ==============================
MyVector<HoaDon> QL_DSHoaDon::locHoaDonTrongCa(time_t startTime, time_t endTime) const {
    MyVector<HoaDon> ketQua;

    for (auto it = dsHoaDon.begin(); it != dsHoaDon.end(); ++it) {
        const HoaDon& hd = it->second;
        time_t thoiGianTaoHD = HamHoTro::stringToTimeT(hd.get_thoiGianTao());

        if (thoiGianTaoHD != -1 && thoiGianTaoHD >= startTime && thoiGianTaoHD < endTime)
            ketQua.push_back(hd);
    }

    return ketQua;
}

long long QL_DSHoaDon::tinhTongDoanhThuGrossTrongCa(time_t startTime, time_t endTime) const {
    long long tongDoanhThuGross = 0;

    for (auto it = dsHoaDon.begin(); it != dsHoaDon.end(); ++it) {
        const HoaDon& hd = it->second;
        time_t tgTao = HamHoTro::stringToTimeT(hd.get_thoiGianTao());

        if (tgTao != -1 && tgTao >= startTime && tgTao < endTime && hd.get_PhuongThucThanhToan() != -1)
            tongDoanhThuGross += hd.tinhTongTienTruocGiam();
    }
    return tongDoanhThuGross;
}

long long QL_DSHoaDon::tinhTongGiamGiaTrongCa(time_t startTime, time_t endTime) const {
    long long tongGiamGia = 0;

    for (auto it = dsHoaDon.begin(); it != dsHoaDon.end(); ++it) {
        const HoaDon& hd = it->second;
        time_t tgTao = HamHoTro::stringToTimeT(hd.get_thoiGianTao());

        if (tgTao != -1 && tgTao >= startTime && tgTao < endTime && hd.get_PhuongThucThanhToan() != -1)
            tongGiamGia += hd.tinhTienGiam();
    }
    return tongGiamGia;
}

void QL_DSHoaDon::tinhThongKeThanhToanTrongCa(
    time_t startTime, time_t endTime,
    long long& tienMat, int& countTienMat,
    long long& chuyenKhoan, int& countChuyenKhoan) const
{
    tienMat = chuyenKhoan = 0;
    countTienMat = countChuyenKhoan = 0;

    for (auto it = dsHoaDon.begin(); it != dsHoaDon.end(); ++it) {
        const HoaDon& hd = it->second;
        time_t tgTao = HamHoTro::stringToTimeT(hd.get_thoiGianTao());

        if (tgTao != -1 && tgTao >= startTime && tgTao < endTime && hd.get_PhuongThucThanhToan() != -1) {
            int pttt = hd.get_PhuongThucThanhToan();
            long long tongTien = hd.tinhTongTienSauGiam();

            if (pttt == 0) { tienMat += tongTien; countTienMat++; }
            else if (pttt == 1) { chuyenKhoan += tongTien; countChuyenKhoan++; }
        }
    }
}

MyVector<ThongKeMon> QL_DSHoaDon::tinhThongKeMonBanDuocTrongCa(time_t startTime, time_t endTime) const {
    MyHashTable<string, ThongKeMon> thongKeMon;

    for (auto itHD = dsHoaDon.begin(); itHD != dsHoaDon.end(); ++itHD) {
        const HoaDon& hd = itHD->second;
        time_t tgTao = HamHoTro::stringToTimeT(hd.get_thoiGianTao());

        if (tgTao == -1 || tgTao < startTime || tgTao >= endTime || hd.get_PhuongThucThanhToan() == -1)
            continue;

        const auto& dsMon = hd.get_DSMonDaChon();
        for (auto itMon = dsMon.begin(); itMon != dsMon.end(); ++itMon) {
            const ChiTietHoaDon& cthd = itMon->second;
            const string& maMon = cthd.monAn.get_MaMon();
            int sl = cthd.soLuong;
            long long gia = cthd.monAn.get_GiaMon();
            long long dt = 1LL * sl * gia;

            ThongKeMon* tk = thongKeMon.find(maMon);
            if (tk) {
                tk->tongSoLuong += sl;
                tk->tongDoanhThu += dt;
            } else {
                MonAn* mon = ql_dsMon->timMonTheoMa(maMon);
                if (mon) {
                    ThongKeMon tkMoi;
                    tkMoi.maMon = maMon;
                    tkMoi.tenMon = mon->get_TenMon();
                    tkMoi.tongSoLuong = sl;
                    tkMoi.tongDoanhThu = dt;
                    thongKeMon.insert(maMon, tkMoi);
                }
            }
        }
    }

    MyVector<ThongKeMon> ketQua;
    for (auto it = thongKeMon.begin(); it != thongKeMon.end(); ++it)
        ketQua.push_back(it->second);
    return ketQua;
}

void QL_DSHoaDon::luuDuLieu() {
    FileManagerHoaDon fm;

    // Chỉ lưu những hóa đơn mới
    int soLuongTrongFile = fm.demSoLuongHD();
    int soLuongHienTai = dsHoaDon.size();

    if (soLuongHienTai > soLuongTrongFile) {
        // Có hóa đơn mới, ghi tất cả
        for (auto it = dsHoaDon.begin(); it != dsHoaDon.end(); ++it) {
            fm.ghiHoaDonDayDu(it->second, this->maNVHienTai);
        }
        cout << "[DEBUG] Da luu " << (soLuongHienTai - soLuongTrongFile) << " hoa don moi" << endl;
    }
}

void QL_DSHoaDon::setMaNhanVienHienTai(const string& maNV) {
    this->maNVHienTai = maNV;
}

string QL_DSHoaDon::getMaNhanVienHienTai() const {
    return maNVHienTai;
}

void QL_DSHoaDon::clearCa() {
    dsHoaDon.clear();
    maNVHienTai.clear();
    cout << "[INFO] Da reset toan bo du lieu hoa don va nhan vien hien tai.\n";
}

MyHashTable<string, HoaDon>& QL_DSHoaDon::getDSHoaDon() { return dsHoaDon; }
const MyHashTable<string, HoaDon>& QL_DSHoaDon::getDSHoaDon() const { return dsHoaDon; }
QuanLyMonAn* QL_DSHoaDon::getQLMonAn() { return ql_dsMon; }

QL_DSHoaDon& QL_DSHoaDon::operator=(const QL_DSHoaDon& other) {
    if (this != &other) {

        this->dsHoaDon = other.dsHoaDon;

        this->ql_dsMon = other.ql_dsMon;
        this->maNVHienTai = other.maNVHienTai;
    }
    return *this;
}

void QL_DSHoaDon::setQLMonAn(QuanLyMonAn* qlMon) {
    ql_dsMon = qlMon;
    cout << "[QL_DSHoaDon] Da set QuanLyMonAn: " << (qlMon ? "CO" : "NULL") << endl;
}
