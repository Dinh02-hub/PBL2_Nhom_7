#pragma once
#include <iostream>
#include <string>
#include <list>
#include <QString>
#include "MyVector.h"
using namespace std;

template<typename T>
string numberToString(T value) {
    return to_string(value);
}

template<>
inline string numberToString<bool>(bool value) {
    return value ? "true" : "false";
}

template<>
inline string numberToString<QString>(QString value) {
    return value.toStdString();
}

template <typename Key, typename Value>
class MyHashTable {
private:
    MyVector<list<pair<Key, Value>>> table;
    int capacity;
    int size_ = 0;
    static const double LOAD_FACTOR_THRESHOLD;

    int hashFunction(const Key& key) const {
        // Chuyển key thành string để hash
        string keyStr = toString(key);
        unsigned long hash = 0;
        
        for (char c : keyStr) {
            hash = (hash * 31) + c; 
        }
        return hash % capacity;
    }

    template<typename K = Key>
    string toString(const K& key) const {
        if (key == nullptr) {
            return "";
        }
        return numberToString(key);
    }

    string toString(const string& key) const {
        return key;
    }

    string toString(const char* const& key) const {
        return string(key);
    }

    void checkLoadFactor() {
        if (static_cast<double>(size_) / capacity > LOAD_FACTOR_THRESHOLD) {
            rehash();
        }
    }

    void rehash() {
        int oldCapacity = capacity;
        capacity *= 2;
        MyVector<list<pair<Key, Value>>> newTable(capacity);
        
        for (int i = 0; i < oldCapacity; i++) {
            for (auto it = table[i].begin(); it != table[i].end(); ) {
                string keyStr = toString(it->first);
                unsigned long hash = 0;
                for (char c : keyStr) hash = (hash * 31) + c;
                int newIndex = hash % capacity;
                
                newTable[newIndex].push_back(move(*it));
                it = table[i].erase(it);
            }
        }
        
        table = move(newTable);
    }

public:
    MyHashTable(int cap = 16) : capacity(cap > 0 ? cap : 16) {
        table.resize(capacity);
    }

    // Copy constructor
    MyHashTable(const MyHashTable& other)
        : capacity(other.capacity), size_(other.size_) {
        table.resize(capacity);
        for (int i = 0; i < capacity; i++) {
            table[i] = other.table[i];
        }
    }

    // Move constructor
    MyHashTable(MyHashTable&& other) noexcept
        : table(move(other.table)), capacity(other.capacity), size_(other.size_) {
        other.capacity = 0;
        other.size_ = 0;
    }

    // Copy assignment
    MyHashTable& operator=(const MyHashTable& other) {
        if (this != &other) {
            table.clear();
            capacity = other.capacity;
            size_ = other.size_;
            table.resize(capacity);
            for (int i = 0; i < capacity; i++) {
                table[i] = other.table[i];
            }
        }
        return *this;
    }

    // Move assignment
    MyHashTable& operator=(MyHashTable&& other) noexcept {
        if (this != &other) {
            table = move(other.table);
            capacity = other.capacity;
            size_ = other.size_;
            other.capacity = 0;
            other.size_ = 0;
        }
        return *this;
    }

    // Insert với copy semantics
    void insert(const Key& key, const Value& value) {
        checkLoadFactor();
        
        int index = hashFunction(key);
        auto& list = table[index];

        for (auto it = list.begin(); it != list.end(); ++it) {
            if (it->first == key) {
                it->second = value; 
                return;
            }
        }

        list.push_back({key, value});
        size_++;
    }

    void insert(Key&& key, Value&& value) {
        checkLoadFactor();
        
        int index = hashFunction(key);
        auto& list = table[index];

        for (auto it = list.begin(); it != list.end(); ++it) {
            if (it->first == key) {
                it->second = move(value);
                return;
            }
        }

        list.push_back({move(key), move(value)});
        size_++;
    }

    MyVector<Value> getAllValues() const {
        MyVector<Value> result;
        for (int i = 0; i < capacity; i++) {
            for (const auto& pair : table[i]) {
                result.push_back(pair.second);
            }
        }
        return result;
    }

    // Lấy tất cả keys từ MyHashTable
    MyVector<Key> getAllKeys() const {
        MyVector<Key> result;
        for (int i = 0; i < capacity; i++) {
            for (const auto& pair : table[i]) {
                result.push_back(pair.first);
            }
        }
        return result;
    }


    // Tìm kiếm
    Value* find(const Key& key) {
        int index = hashFunction(key);
        auto& list = table[index];
        
        for (auto it = list.begin(); it != list.end(); ++it) {
            if (it->first == key) {
                return &(it->second);
            }
        }
        return nullptr;
    }

    int count(const Key& key) const {
        int index = hashFunction(key);
        const auto& list = table[index];
        for (const auto& item : list) {
            if (item.first == key) {
                return 1;
            }
        }
        return 0;
    }

    const Value* find(const Key& key) const {
        int index = hashFunction(key);
        const auto& list = table[index];
        
        for (auto it = list.begin(); it != list.end(); ++it) {
            if (it->first == key) {
                return &(it->second);
            }
        }
        return nullptr;
    }

    // Xóa phần tử
    bool remove(const Key& key) {
        int index = hashFunction(key);
        auto& list = table[index];
        
        for (auto it = list.begin(); it != list.end(); ++it) {
            if (it->first == key) {
                list.erase(it);
                size_--;
                return true;
            }
        }
        return false;
    }

    // Thông tin
    int size() const { return size_; }
    int getCapacity() const { return capacity; }
    bool empty() const { return size_ == 0; }
    double getLoadFactor() const { 
        return static_cast<double>(size_) / capacity; 
    }

    // Xóa toàn bộ
    void clear() {
        for (int i = 0; i < capacity; i++) {
            table[i].clear();
        }
        size_ = 0;
    }

    // In thông tin (debug)
    void print() const {
        cout << "MyHashTable (size: " << size_ << "/" << capacity
             << ", load factor: " << getLoadFactor() << ")\n";
        
        for (int i = 0; i < capacity; i++) {
            if (!table[i].empty()) {
                cout << "[" << i << "]: ";
                for (auto it = table[i].begin(); it != table[i].end(); ++it) {
                    cout << "(" << it->first << ", " << it->second << ") ";
                }
                cout << "\n";
            }
        }
    }

    Value& operator[](const Key& key) {
        int index = hashFunction(key);
        auto& list = table[index];

        for (auto it = list.begin(); it != list.end(); ++it) {
            if (it->first == key) {
                return it->second;
            }
        }

        list.push_back({key, Value()});
        size_++;
        checkLoadFactor();
        return list.back().second;
    }

    const Value& operator[](const Key& key) const {
        int index = hashFunction(key);
        const auto& list = table[index];

        for (auto it = list.begin(); it != list.end(); ++it) {
            if (it->first == key) {
                return it->second;
            }
        }
        throw std::out_of_range("Key not found in MyHashTable");
    }


    // Iterator support đơn giản
    class Iterator {
    private:
        MyHashTable* ht;
        int bucketIndex;
        typename list<pair<Key, Value>>::iterator listIt;
        
        void findNext() {
            while (bucketIndex < ht->capacity && listIt == ht->table[bucketIndex].end()) {
                bucketIndex++;
                if (bucketIndex < ht->capacity) {
                    listIt = ht->table[bucketIndex].begin();
                }
            }
        }
        
    public:
        Iterator(MyHashTable* ht, int bucket, typename list<pair<Key, Value>>::iterator it)
            : ht(ht), bucketIndex(bucket), listIt(it) {
            findNext();
        }
        
        pair<Key, Value>& operator*() { return *listIt; }
        pair<Key, Value>* operator->() { return &(*listIt); }
        Iterator& operator++() {
            ++listIt;
            findNext();
            return *this;
        }
        bool operator!=(const Iterator& other) const {
            return listIt != other.listIt;
        }
    };
    
    Iterator begin() {
        return Iterator(this, 0, table[0].begin());
    }
    
    Iterator end() {
        return Iterator(this, capacity, table[capacity-1].end());
    }

    // Const iterator
    class ConstIterator {
    private:
        const MyHashTable* ht;
        int bucketIndex;
        typename list<pair<Key, Value>>::const_iterator listIt;

        void findNext() {
            while (bucketIndex < ht->capacity && listIt == ht->table[bucketIndex].end()) {
                bucketIndex++;
                if (bucketIndex < ht->capacity) {
                    listIt = ht->table[bucketIndex].begin();
                }
            }
        }

    public:
        ConstIterator(const MyHashTable* ht, int bucket, typename list<pair<Key, Value>>::const_iterator it)
            : ht(ht), bucketIndex(bucket), listIt(it) {
            findNext();
        }

        const pair<Key, Value>& operator*() const { return *listIt; }
        const pair<Key, Value>* operator->() const { return &(*listIt); }
        ConstIterator& operator++() {
            ++listIt;
            findNext();
            return *this;
        }
        bool operator!=(const ConstIterator& other) const {
            return listIt != other.listIt;
        }
    };

    ConstIterator begin() const {
        return ConstIterator(this, 0, table[0].begin());
    }

    ConstIterator end() const {
        return ConstIterator(this, capacity, table[capacity-1].end());
    }
};

// Khởi tạo static member
template <typename Key, typename Value>
const double MyHashTable<Key, Value>::LOAD_FACTOR_THRESHOLD = 0.75;
