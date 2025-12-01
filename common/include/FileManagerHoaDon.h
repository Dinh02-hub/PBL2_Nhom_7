#ifndef FILEMANAGERHOADON_H
#define FILEMANAGERHOADON_H

#include <string>
#include <fstream>
#include <QDir>
#include <QFileInfo>
#include "HoaDon.h"
#include "QuanLyMonAn.h"
#include "MyHashTable.h"
using namespace std;

class QL_DSHoaDon;

class FileManagerHoaDon {
public:
    static int demSoLuongHD();

    // ===== GHI FILE =====
    static void ghiThemHD(const HoaDon& hoaDon, const string& maNV);
    static void ghiThemChiTietHD(const HoaDon& hoaDon);

    static void ghiBackupHD(const HoaDon& hoaDon, const string& maNV);
    static void ghiBackupChiTietHD(const HoaDon& hoaDon);

    static void ghiHoaDonDayDu(const HoaDon& hoaDon, const string& maNV);

    // ===== ĐỌC FILE =====
    static void docChiTietHoaDon(QL_DSHoaDon& qlHoaDon, const MyVector<string>& danhSachMaHD);
    static void taiHoaDonTheoCa(QL_DSHoaDon& qlHoaDon,
                         const std::string& maNV,
                         const std::string& thoiGianBatDau,
                         const std::string& thoiGianKetThuc);

private:
    static bool fileExists(const string& filename);
    static string getDataPath(const string& filename);

};

class TimestampCache {
private:
    MyHashTable<string, time_t> cache;

    TimestampCache() : cache(256) {}  // Private constructor

public:
    // Singleton pattern - khắc phục warning non-POD static
    static TimestampCache& getInstance() {
        static TimestampCache instance;  // Khởi tạo lần đầu gọi, thread-safe từ C++11
        return instance;
    }

    // Xóa copy constructor và assignment
    TimestampCache(const TimestampCache&) = delete;
    TimestampCache& operator=(const TimestampCache&) = delete;

    time_t parse(const string& timeStr) {
        // Kiểm tra cache trước
        time_t* cached = cache.find(timeStr);
        if (cached != nullptr) {
            return *cached;
        }

        // Parse nếu chưa có
        int hour, minute, second, day, month, year;
        if (sscanf(timeStr.c_str(), "%d:%d:%d %d-%d-%d",
                   &hour, &minute, &second, &day, &month, &year) != 6) {
            cache.insert(timeStr, (time_t)-1);
            return -1;
        }

        if (hour > 23 || minute > 59 || second > 59 ||
            day < 1 || day > 31 || month < 1 || month > 12) {
            cache.insert(timeStr, (time_t)-1);
            return -1;
        }

        struct tm tm = {};
        tm.tm_hour = hour;
        tm.tm_min = minute;
        tm.tm_sec = second;
        tm.tm_mday = day;
        tm.tm_mon = month - 1;
        tm.tm_year = year - 1900;
        tm.tm_isdst = -1;

        time_t result = mktime(&tm);
        cache.insert(timeStr, result);
        return result;
    }

    void clear() { cache.clear(); }
};

#endif
