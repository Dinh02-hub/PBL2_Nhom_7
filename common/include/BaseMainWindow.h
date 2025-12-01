#ifndef BASEMAINWINDOW_H
#define BASEMAINWINDOW_H

#include <string>
#include "QuanLyMonAn.h"
#include "QL_DSHoaDon.h"

class BaseMainWindow
{
protected:
    QuanLyMonAn* qlma;
    QL_DSHoaDon qlHoaDon;

public:
    explicit BaseMainWindow();
    virtual ~BaseMainWindow();

    void loadMonAnData();
};


#endif //BASEMAINWINDOW_H
