#pragma once
#include <iostream>
using namespace std;

class MonAn
{
    private:
    string MaMon;
    string TenMon;
    string LoaiMon;
    int GiaMon;

    public:
    MonAn(string = "", string = "", string = "", int = 0);
    ~MonAn();
    void Show();

    string get_MaMon() const;
    string get_TenMon() const;
    string get_LoaiMon() const;
    int get_GiaMon() const;

    void set_MaMon(string);
    void set_TenMon(string);
    void set_LoaiMon(string);
    void set_GiaMon(int);
};