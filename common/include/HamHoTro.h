#pragma once
#include <iostream>
#include <ctime>
#include <sstream>
#include <iomanip>
using namespace std;

class HamHoTro
{
public:
    HamHoTro();
    ~HamHoTro();
    static bool isPositiveInteger(const string& str);
    static string chuoiToLower(const string& str);
    static time_t stringToTimeT(const string& timeString);
    static string formatTime(time_t timestamp);
    static string formatCurrency(long long amount);
    static string slashToDash(const string& dateString);
};
