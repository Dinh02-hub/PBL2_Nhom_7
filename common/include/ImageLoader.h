#pragma once
#include <QString>
#include <QPixmap>
#include <QSize>
#include <QFile>
#include <QTextStream>
#include <QDebug>
#include "MyHashTable.h"
#include "DataLoader.h"

class ImageLoader {
private:
    MyHashTable<std::string, std::string> imageMap; // key: mã món, value: tên ảnh
    ImageLoader() = default;                      // Singleton

    static bool loadSimple(const string& filename, MyHashTable<string, string>& tenAnh);
    static void saveSimple(const string& filename, const MyHashTable<string, string>& tenAnh);

public:
    // Singleton
    static ImageLoader& getInstance() {
        static ImageLoader instance;
        return instance;
    }

    ImageLoader(const ImageLoader&) = delete;
    ImageLoader& operator=(const ImageLoader&) = delete;

    // === CHỨC NĂNG CHÍNH ===
    void loadImageMap(const QString& csvPath);
    void saveImageMap(const QString& csvPath) const;

    std::string getImageName(const std::string& maMon) const;
    void setImageName(const std::string& maMon, const std::string& tenAnh);

    QPixmap getPixmap(const QString& maMon, const QSize& size = QSize(120, 120)) const;

    // Đọc cho MyMyHashTable trong FoodPage
    static void loadForHash(const string& filename, MyHashTable<string, string>& tenAnh);
    static void saveForHash(const string& filename, const MyHashTable<string, string>& tenAnh);
};
