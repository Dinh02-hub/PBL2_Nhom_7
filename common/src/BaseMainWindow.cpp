#include "BaseMainWindow.h"
#include "DataLoader.h"
#include <iostream>
#include <stdexcept>

using namespace std;

BaseMainWindow::BaseMainWindow()
{
    qlma = new QuanLyMonAn();
    qlHoaDon.setQLMonAn(qlma);

    loadMonAnData();
}

BaseMainWindow::~BaseMainWindow()
{
    delete qlma;
}

void BaseMainWindow::loadMonAnData()
{
    try {
        string filePath = DataLoader::getCorrectDataPathQ("monan.csv").toStdString();
        MyHashTable<std::string, MonAn> danhSachMon = DataLoader::loadMonAn(filePath);

        qlma->getDanhSachMon() = danhSachMon;

        cout << "[BaseMainWindow] Da tai " << danhSachMon.size() << " mon an" << std::endl;

    } catch (const exception& e) {
        cerr << "[ERROR] Khong the tai du lieu mon an: " << e.what() << std::endl;
        throw;
    }
}
