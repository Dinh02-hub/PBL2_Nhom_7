#pragma once

#include <QWidget>
#include <QTableWidget>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QPushButton>
#include <QLineEdit>
#include <QLabel>
#include <QMessageBox>
#include "QuanLyMonAn.h"

class FoodPage : public QWidget
{
    Q_OBJECT

public:
    explicit FoodPage(QuanLyMonAn* qlMA, QWidget *parent = nullptr);

private slots:
    void openAddFoodDialog();
    void openEditFoodDialog(const std::string& maMon);
    void searchFood(const QString& keyword);

private:
    QuanLyMonAn* qlMA;
    QTableWidget* foodTable;
    MyHashTable<string, string> tenAnh;

    void loadFoodData(const QString& filePath);
    void insertMonAnRow(int rowIndex, const MonAn& monAn);
    QString formatGiaMon(int giaMon);

    QWidget* createActionCell(int row);
    QWidget* createSearchBar();
    QWidget* createHeaderWithAddButton();
    void customizeScrollBar(QTableWidget* table);
};
