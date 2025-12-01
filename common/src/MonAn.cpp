#include <iostream>
#include "MonAn.h"

MonAn::MonAn(string ma, string ten, string loai, int gia)
    : MaMon(ma), TenMon(ten), LoaiMon(loai), GiaMon(gia)
{

}

MonAn::~MonAn()
{

}

void MonAn::Show()
{
    cout << this->MaMon << "\t" << this->TenMon << "\t" << this->LoaiMon << "\t" << this->GiaMon << endl;
}

string MonAn::get_MaMon() const
{
    return this->MaMon;
}

string MonAn::get_TenMon() const
{
    return this->TenMon;
}

string MonAn::get_LoaiMon() const
{
    return this->LoaiMon;
}

int MonAn::get_GiaMon() const
{
    return this->GiaMon;
}

void MonAn::set_MaMon(string ma)
{ 
    this->MaMon = ma;
}

void MonAn::set_TenMon(string ten)
{
    this->TenMon = ten;
}

void MonAn::set_LoaiMon(string loai)
{
    this->LoaiMon = loai;
}

void MonAn::set_GiaMon(int gia)
{
    this->GiaMon = gia;
}