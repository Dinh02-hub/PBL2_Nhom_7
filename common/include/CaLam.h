#pragma once
#include <string>
#include <iostream>

using namespace std;

enum class Buoi { SANG, CHIEU, TOI };
enum class Thu { HAI, BA, TU, NAM, SAU, BAY, CN };

class CaLam {
private:
    Buoi buoi;
    Thu thu;

public:
    CaLam();
    CaLam(Buoi b, Thu t);
    ~CaLam();

    Buoi getBuoi() const;
    Thu getThu() const;

    string toString() const;

    bool operator==(const CaLam& other) const;
    bool operator!=(const CaLam& other) const;

    friend ostream& operator<<(ostream& os, const CaLam& ca);
    friend istream& operator>>(istream& is, CaLam& ca);
    
    static string buoiToString(Buoi buoi);
    static string thuToString(Thu thu);
    static Buoi stringToBuoi(const string& str);
    static Thu stringToThu(const string& str);
    
    static CaLam fromString(const string& str);
    
    bool isValid() const;
};