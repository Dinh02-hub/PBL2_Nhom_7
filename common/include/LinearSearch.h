#pragma once
#include "Vector.h"
#include "List.h"
using namespace std;

template <typename T>
class LinearSearch {
public:
    // Tìm kiếm đơn giản trong Vector - trả về con trỏ
    static T* findInVector(Vector<T>& vec, bool (*condition)(const T&)) {
        for (size_t i = 0; i < vec.size(); i++) {
            if (condition(vec[i])) {
                return &vec[i];
            }
        }
        return nullptr;
    }

    // Tìm kiếm đơn giản trong List - trả về con trỏ  
    static T* findInList(List<T>& list, bool (*condition)(const T&)) {
        for (auto it = list.begin(); it != list.end(); ++it) {
            if (condition(*it)) {
                return &(*it);
            }
        }
        return nullptr;
    }

    // Tìm tất cả trong Vector - trả về Vector con trỏ
    static Vector<T*> findAllInVector(Vector<T>& vec, bool (*condition)(const T&)) {
        Vector<T*> results;
        for (size_t i = 0; i < vec.size(); i++) {
            if (condition(vec[i])) {
                results.push_back(&vec[i]);
            }
        }
        return results;
    }

    // Tìm tất cả trong List - trả về Vector con trỏ
    static Vector<T*> findAllInList(List<T>& list, bool (*condition)(const T&)) {
        Vector<T*> results;
        for (auto it = list.begin(); it != list.end(); ++it) {
            if (condition(*it)) {
                results.push_back(&(*it));
            }
        }
        return results;
    }

    // Hàm utility: chuyển string sang chữ thường (TỰ VIẾT)
    static string toLower(const string& str) {
        string result = str;
        for (size_t i = 0; i < result.length(); i++) {
            char c = result[i];
            if (c >= 'A' && c <= 'Z') {
                result[i] = c + ('a' - 'A'); // Chuyển thành chữ thường
            }
        }
        return result;
    }

    // Kiểm tra string có chứa substring không (TỰ VIẾT)
    static bool containsIgnoreCase(const string& str, const string& substring) {
        if (substring.empty()) return true;
        if (str.empty()) return false;
        
        string strLower = toLower(str);
        string subLower = toLower(substring);
        
        // Tự implement find
        for (size_t i = 0; i <= strLower.length() - subLower.length(); i++) {
            bool found = true;
            for (size_t j = 0; j < subLower.length(); j++) {
                if (strLower[i + j] != subLower[j]) {
                    found = false;
                    break;
                }
            }
            if (found) return true;
        }
        return false;
    }

    // Đếm số lượng phần tử thỏa điều kiện
    static int countIf(Vector<T>& vec, bool (*condition)(const T&)) {
        int count = 0;
        for (size_t i = 0; i < vec.size(); i++) {
            if (condition(vec[i])) {
                count++;
            }
        }
        return count;
    }

    static int countIf(List<T>& list, bool (*condition)(const T&)) {
        int count = 0;
        for (auto it = list.begin(); it != list.end(); ++it) {
            if (condition(*it)) {
                count++;
            }
        }
        return count;
    }
};
