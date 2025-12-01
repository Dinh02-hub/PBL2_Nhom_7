#include "CaLam.h"
#include <iostream>
#include <cctype>
#include <stdexcept>
using namespace std;

namespace {
    string toLower(const string& str) {
        string result;
        result.reserve(str.size());
        for (unsigned char ch : str) {
            result += static_cast<char>(tolower(ch));
        }
        return result;
    }

    string trim(const string& str) {
        if (str.empty()) return string();
        int start = 0;
        int end = str.size() -1;

        while (start < str.size() && isspace(static_cast<unsigned char>(str[start]))) start++;
        while (end > start && isspace(static_cast<unsigned char>(str[end]))) end--;

        return str.substr(start, end - start + 1);
    }
}

CaLam::CaLam() : buoi(Buoi::SANG), thu(Thu::HAI) {}

CaLam::CaLam(Buoi b, Thu t) : buoi(b), thu(t) {}

CaLam::~CaLam() {}

Buoi CaLam::getBuoi() const {
    return buoi;
}

Thu CaLam::getThu() const {
    return thu;
}

string CaLam::toString() const {
    return thuToString(thu) + "-" + buoiToString(buoi);
}

bool CaLam::operator==(const CaLam& other) const {
    return buoi == other.buoi && thu == other.thu;
}

bool CaLam::operator!=(const CaLam& other) const {
    return buoi != other.buoi || thu != other.thu;
}

ostream& operator<<(ostream& os, const CaLam& ca) {
    os << ca.toString();
    return os;
}

istream& operator>>(istream& is, CaLam& ca) {
    while (true) {
        cout << "Nhap ca lam (VD: Thu 2 Sang): ";
        string input;
        if (!(is >> ws)) return is;

        getline(is, input);

        try {
            ca = CaLam::fromString(input);
            break; 
        } catch (const exception& e) {
            cout << "Loi: " << e.what() << ". Vui long nhap lai.\n";
            if (is.eof()) return is; 
        }
    }
    return is;
}

// Các hàm chuyển đổi 
string CaLam::buoiToString(Buoi buoi) {
    switch (buoi) {
        case Buoi::SANG: return "Sang";
        case Buoi::CHIEU: return "Chieu";
        case Buoi::TOI: return "Toi";
        default: return "Unknown";
    }
}

string CaLam::thuToString(Thu thu) {
    switch(thu) {
        case Thu::HAI: return "Thu 2";
        case Thu::BA: return "Thu 3";
        case Thu::TU: return "Thu 4";
        case Thu::NAM: return "Thu 5";
        case Thu::SAU: return "Thu 6";
        case Thu::BAY: return "Thu 7";
        case Thu::CN: return "Chu Nhat";
        default: return "Unknown";
    }
}

Buoi CaLam::stringToBuoi(const string& str) {
    string s = toLower(trim(str));

    if (s == "sang" || s == "sáng") return Buoi::SANG;
    if (s == "chieu" || s == "chiều") return Buoi::CHIEU;
    if (s == "toi" || s == "tối") return Buoi::TOI;
    
    throw invalid_argument(string("Buoi khong hop le") + str);
}

Thu CaLam::stringToThu(const string& str) {
    string s = toLower(trim(str));
    if (s == "hai" || s == "thu hai" || s == "2" || s == "thu 2") return Thu::HAI;
    if (s == "ba"  || s == "thu ba"  || s == "3" || s == "thu 3") return Thu::BA;
    if (s == "tu"  || s == "thu tu"  || s == "4" || s == "thu 4") return Thu::TU;
    if (s == "nam" || s == "thu nam" || s == "5" || s == "thu 5") return Thu::NAM;
    if (s == "sau" || s == "thu sau" || s == "6" || s == "thu 6") return Thu::SAU;
    if (s == "bay" || s == "thu bay" || s == "7" || s == "thu 7") return Thu::BAY;
    if (s == "cn" || s == "chu nhat" || s == "chủ nhật" || s == "chu nhat") return Thu::CN;

    throw std::invalid_argument(std::string("Thu khong hop le: ") + str);
}

// Hàm tách buổi từ file csv
CaLam CaLam::fromString(const string& str) {
    string s = trim(str);
    if (str.empty()) throw invalid_argument("Dinh dang ca lam rong\n");

    // Thay thế dấu gạch ngang bằng khoảng trắng để chuẩn hóa
    string normalized = s;
    for (char& c : normalized) {
        if (c == '-') c = ' ';
    }

    string t1, t2, t3;
    int tokCount = 0;
    {
        size_t i = 0, n = normalized.size();
        auto getNext = [&](string& out) -> bool {
            while (i < n && isspace(static_cast<unsigned char>(normalized[i]))) i++;
            if (i >= n) return false;
            int start = i;
            while (i < n && !isspace(static_cast<unsigned char>(normalized[i]))) i++;
            out = normalized.substr(start, i - start);
            return true;
        };
        if (getNext(t1)) ++tokCount;
        if (getNext(t2)) ++tokCount;
        if (getNext(t3)) ++tokCount;
    }

    auto tryMake = [&](const string& thuStr, const string& buoiStr, CaLam& out) {
        try {
            Thu t = stringToThu(thuStr);
            Buoi b = stringToBuoi(buoiStr);
            out = CaLam(b, t);
            return true;
        } catch(...) {
            return false;
        }
    };
    
    CaLam result;
    if (tokCount == 2) {
        // Trường hợp (t1->buoi, t2->thu) hoặc (t1->thu, t2->buoi)
        if (tryMake(t2, t1, result)) return result;
        if (tryMake(t1, t2, result)) return result;
        throw invalid_argument("Khong the phan tich ca lam: " + s);
    }

    // tokCount = 3
    if (tokCount == 3) {
        string thuSt = t1 + " " + t2;
        if (tryMake(thuSt, t3, result)) return result;
        
        thuSt = t2 + " " + t3;
        if (tryMake(thuSt, t1, result)) return result;
    }
    
    throw invalid_argument("Khong the phan tich ca lam: " + s); 
}

bool CaLam::isValid() const {
    bool buoi_ok = (buoi == Buoi::SANG || buoi == Buoi::CHIEU || buoi == Buoi::TOI);
    bool thu_ok = (thu == Thu::HAI || thu == Thu::BA || thu == Thu::TU ||
                   thu == Thu::NAM || thu == Thu::SAU || thu == Thu::BAY || thu == Thu::CN);
    return buoi_ok && thu_ok;
}
