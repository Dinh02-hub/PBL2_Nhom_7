#include <iostream>
#include "HamHoTro.h"
#include <string>
using namespace std;

HamHoTro::HamHoTro()
{

}

HamHoTro::~HamHoTro()
{

}

bool HamHoTro::isPositiveInteger(const string& str)
{
    if (str.empty()) {
        return false;
    }
    for (char c : str) {
        if (c < '0' || c > '9') {
            return false;
        }
    }
    // Đảm bảo số không phải là chuỗi '0' rỗng
    return str.length() > 0 && str !="0";
}

string HamHoTro::chuoiToLower(const string& str)
{
    string ketQua = "";
    for (char c : str) {
        // Kiểm tra nếu ký tự là chữ hoa (từ 'A' đến 'Z')
        if (c >= 'A' && c <= 'Z') {
            // Chuyển thành chữ thường bằng cách cộng thêm khoảng cách
            // giữa 'a' và 'A' trong bảng mã ASCII.
            ketQua += c + ('a' - 'A');
        } else {
            // Nếu không phải chữ hoa, giữ nguyên ký tự
            ketQua += c;
        }
    }
    return ketQua;
}

time_t HamHoTro::stringToTimeT(const string& timeString)
{
    struct tm tm = {}; // Initialize to zeros
    istringstream ss(timeString);

    // Parse the string according to the specific format
    ss >> std::get_time(&tm, "%H:%M:%S %d-%m-%Y");

    // Check if the parsing failed (e.g., wrong format)
    if (ss.fail()) {
        // std::cerr << "Loi: Khong the phan tich chuoi thoi gian: " << timeString << std::endl;
        return -1; // Indicate error
    }

    tm.tm_isdst = -1; // Let the system determine if DST is in effect
    time_t result = mktime(&tm);

    // mktime can also return -1 on error
    if (result == -1) {
        // std::cerr << "Loi: Khong the chuyen doi tm sang time_t cho: " << timeString << std::endl;
    }

    return result;
}

string HamHoTro::formatTime(time_t timestamp) {
    if (timestamp == static_cast<time_t>(-1)) {
        return "[Loi thoi gian]";
    }

    tm *ltm = localtime(&timestamp);

    if (ltm == nullptr) {
        return "[Loi chuyen doi]";
    }

    char buffer[80];

    if (strftime(buffer, sizeof(buffer), "%H:%M:%S  |  %d-%m-%Y", ltm) == 0) {
        return "[Loi dinh dang]";
    }

    return string(buffer);
}

string HamHoTro::formatCurrency(long long amount) {
    string s = to_string(amount); // Chuyển số thành chuỗi
    int n = s.length();
    string result = "";

    for (int i = 0; i < n; ++i) {
        result += s[i];
        if (i < n - 1 && (n - 1 - i) % 3 == 0) {
            result += '.';
        }
    }
    return result;
}

string HamHoTro::slashToDash(const string& dateString) {
    string result = dateString;

    // Tự viết vòng lặp để thay thế
    for (size_t i = 0; i < result.length(); ++i) {
        if (result[i] == '/') {
            result[i] = '-';
        }
    }

    return result;
}
