#ifndef THEMONAN_H
#define THEMONAN_H

#include <QWidget>
#include <QString>

#include "MonAn.h"

class TheMonAn : public QWidget {
    Q_OBJECT

public:
    explicit TheMonAn(const MonAn& mon, QWidget* parent = nullptr);

signals:
    void themMonAn(const MonAn& monAn);

private:
    void setupUI();
    QPixmap createPlaceholderImage();

    MonAn monAn;
};

#endif // THEMONAN_H
