#ifndef DANHMUCMENU_H
#define DANHMUCMENU_H

#include <QWidget>
#include <QPushButton>
#include <QHBoxLayout>
#include <QVector>
#include <QStringList>

class DanhMucMenu : public QWidget {
    Q_OBJECT
public:
    explicit DanhMucMenu(QWidget *parent = nullptr);

    void setDanhMucList(const QStringList &danhMuc);  // nạp các loại món
signals:
    void danhMucDuocChon(int index);  // phát tín hiệu khi nhấn nút

private slots:
    void onButtonClicked();

private:
    QVector<QPushButton*> buttons;
};


#endif // DANHMUCMENU_H
