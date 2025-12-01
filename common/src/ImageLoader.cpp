#include "ImageLoader.h"
#include <QDir>
#include <fstream>
#include <iostream>
#include <string>
using namespace std;

void ImageLoader::loadImageMap(const QString& csvPath) {
    imageMap.clear();

    string stdPath = DataLoader::getCorrectDataPath(csvPath.toStdString());
    QFile file(QString::fromStdString(stdPath));

    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        qWarning() << "[WARN] File anh khong ton tai, se tao moi:" << csvPath;
        QFile newFile(QString::fromStdString(stdPath));
        if (newFile.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&newFile);
            out.setEncoding(QStringConverter::Utf8);
            newFile.close();
        }
        return;
    }

    QTextStream in(&file);
    in.setEncoding(QStringConverter::Utf8);

    int count = 0;
    while (!in.atEnd()) {
        QString line = in.readLine().trimmed();
        if (line.isEmpty()) continue;

        QStringList parts = line.split(';');
        if (parts.size() < 2) continue;

        string ma = parts[0].trimmed().toStdString();
        string tenAnh = (parts.size() >= 2) ? parts[1].trimmed().toStdString() : "";

        if (!ma.empty()) {
            imageMap.insert(ma, tenAnh);
            count++;
        }
    }

    file.close();
    qDebug() << "[INFO] Da nap" << count << "ban ghi anh tu:" << csvPath;
}

void ImageLoader::saveImageMap(const QString& csvPath) const {
    string stdPath = DataLoader::getCorrectDataPath(csvPath.toStdString());
    QFile file(QString::fromStdString(stdPath));

    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        qWarning() << "[ERROR] Khong the mo file de ghi anh:" << csvPath;
        return;
    }

    QTextStream out(&file);
    out.setEncoding(QStringConverter::Utf8);

    for (auto it = imageMap.begin(); it != imageMap.end(); ++it) {
        const string& ma = it->first;
        const string& ten = it->second;
        out << QString::fromStdString(ma) << ";" << QString::fromStdString(ten) << "\n";
    }

    file.close();
    qDebug() << "[INFO] Da luu file anh vao:" << csvPath;
}

string ImageLoader::getImageName(const string& maMon) const {
    const string* value = imageMap.find(maMon);
    if (value) return *value;
    return "";
}

void ImageLoader::setImageName(const string& maMon, const string& tenAnh) {
    imageMap.insert(maMon, tenAnh);
}

QPixmap ImageLoader::getPixmap(const QString& maMon, const QSize& size) const {
    string tenAnh = getImageName(maMon.toStdString());
    if (tenAnh.empty()) return QPixmap();

    // SỬA: Đường dẫn đúng đến thư mục images
    QString qPath;
    if (tenAnh.find('/') == string::npos) {
        qPath = "C:/Users/Dinh Phuc/CODE-EXERCISE/PBL2/DatHang/images/" + QString::fromStdString(tenAnh);
    } else {
        qPath = QString::fromStdString(tenAnh);
    }

    qDebug() << "[DEBUG] Loading image from:" << qPath;

    if (!QFile::exists(qPath)) {
        qWarning() << "[WARN] Anh khong ton tai:" << qPath;

        QDir imageDir("C:/Users/Dinh Phuc/CODE-EXERCISE/PBL2/DatHang/images/");
        if (imageDir.exists()) {
            qDebug() << "[DEBUG] Image directory exists. Files in directory:";
            QStringList imageFiles = imageDir.entryList(QStringList() << "*.jpg" << "*.png" << "*.jpeg", QDir::Files);
            for (const QString& file : imageFiles) {
                qDebug() << "  -" << file;
            }
        } else {
            qDebug() << "[DEBUG] Image directory does NOT exist!";
        }

        return QPixmap();
    }

    QPixmap pix(qPath);
    if (pix.isNull()) {
        qWarning() << "[WARN] Loi load anh:" << qPath;
        return QPixmap();
    }

    qDebug() << "[DEBUG] Image loaded successfully:" << qPath;
    return pix.scaled(size, Qt::KeepAspectRatio, Qt::SmoothTransformation);
}

void ImageLoader::loadForHash(const string& filename, MyHashTable<string, string>& tenAnh) {
    string fullPath = DataLoader::getCorrectDataPath(filename);

    if (loadSimple(filename, tenAnh)) return;


    string backupFile = DataLoader::removeExtension(filename) + ".bak";
    string backupPath = DataLoader::getCorrectDataPath(backupFile);
    cout << "File chinh loi. Thu doc backup: " << backupPath << endl;

    if (loadSimple(backupPath, tenAnh)) {
        cout << "Da khoi phuc " << tenAnh.size() << " anh tu backup" << endl;
        // Tự động khôi phục file chính
        saveSimple(filename, tenAnh);
    } else {
        cout << "Khong doc duoc ca file chinh lan backup" << endl;
    }
}

void ImageLoader::saveForHash(const string& filename, const MyHashTable<string, string>& tenAnh) {
    string backupFile = DataLoader::removeExtension(filename) + ".bak";

    saveSimple(backupFile, tenAnh);

    saveSimple(filename, tenAnh);

    cout << "Da luu " << tenAnh.size() << " anh (+backup)" << endl;
}

bool ImageLoader::loadSimple(const string& filename, MyHashTable<string, string>& tenAnh) {
    string fullPath = DataLoader::getCorrectDataPath(filename);
    ifstream file(fullPath);
    if (!file.is_open()) {
        cout << "[ImageLoader] === Khong mo duoc file: " << fullPath << endl;
        return false;
    }

    string line;
    int count = 0;
    while (getline(file, line)) {
        if (line.empty()) continue;

        size_t pos = line.find(';');
        if (pos == string::npos) {
            cout << "[ImageLoader] === Dong " << line << " loi thieu ';'" << endl;
            continue;
        }

        string maMon = line.substr(0, pos);
        string tenAnhValue = line.substr(pos + 1);

        if (!maMon.empty() && !tenAnhValue.empty()) {
            tenAnh.insert(maMon, tenAnhValue);
            cout << "[ImageLoader] Da tai anh co ma " << maMon << endl;
            count++;
        } else {
            cout << "[ImageLoader] Du lieu rong -Ma: " << maMon << " Anh: '" << tenAnhValue << "'" << endl;
        }
    }

    file.close();
    cout << "[ImageLoader] Doc duoc " << count << "/" << tenAnh.size() << " anh tu " << fullPath << endl;
    return true;
}

void ImageLoader::saveSimple(const string& filename, const MyHashTable<string, string>& tenAnh) {
    string fullPath = DataLoader::getCorrectDataPath(filename);
    ofstream file(fullPath);
    if (!file.is_open()) {
        cout << "[ImageLoader] Khong ghi duoc " << fullPath << endl;
        return;
    }

    int count = 0;
    for (auto it = tenAnh.begin(); it != tenAnh.end(); ++it) {
        file << it->first << ";" << it->second << "\n";
        count++;
    }

    file.close();
    cout << "[ImageLoader] Da ghi duoc " << count << "anh vao " << fullPath << endl;
}
