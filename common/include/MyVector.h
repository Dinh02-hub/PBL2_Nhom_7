#pragma once
#include <iostream>
#include <stdexcept>
using namespace std;

template <typename T>

class MyVector {
private:
    T* data = nullptr;
    size_t size_ = 0;
    size_t capacity_ = 0;
    
    void reallocate(size_t newCapacity) {
        T* newData = new T[newCapacity];
        for (size_t i = 0; i < size_; ++i) {
            newData[i] = data[i];
        }

        delete[] data;
        data = newData;
        capacity_ = newCapacity;
    }

public:
    // ====Constructor
    MyVector() = default;
    ~MyVector() { delete[] data;}

    MyVector(size_t initialCapacity) : size_(0) {
        if (initialCapacity > 0) {
            capacity_ = initialCapacity;
            data = new T[capacity_];
        } else {
            capacity_ = 0;
            data = nullptr;
        }
    }

    MyVector(initializer_list<T> initList) : size_(initList.size()), capacity_(initList.size()) {
        data = new T[capacity_];
        size_t i = 0;
        for (const auto& item : initList) {
            data[i++] = item;
        }
    }
    
    MyVector(const MyVector& other) : size_(other.size_), capacity_(other.size_) {
        data = new T[capacity_];
        for (size_t i = 0; i < size_; i++) {
            data[i] = other.data[i];
        }
    }

    // Mục đích hàm là để move semantics tránh copy tăng tốc độ
    MyVector(MyVector&& other) noexcept {
        data = other.data;
        size_ = other.size_;
        capacity_ = other.capacity_;

        other.data = nullptr;
        other.size_ = 0;
        other.capacity_ = 0;
    }

    // Các hàm chức năng
    void push_back(const T& value) {
        if (size_ >= capacity_) {
            reallocate(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        data[size_++] = value;
    }

    void push_back(T&& value) {
        if (size_ >= capacity_) {
            reallocate (capacity_ == 0 ? 1 : capacity_ * 2);
        }
        data[size_++] = move(value);
    }
    // =======Hàm insert tại vị trí pos=====
    void insert(T* pos, const T& value) {
        if (pos < begin() || pos > end()) {
            throw out_of_range("Iterator out of range");
        }
        
        size_t index = pos - begin();
        
        if (size_ >= capacity_) {
            reallocate(capacity_ == 0 ? 1 : capacity_ * 2);
        }

        for (size_t i = size_; i > index; --i) {
            data[i] = move(data[i - 1]);
        }
        
        data[index] = value;
        ++size_;
    }

    void insert(T* pos, T&& value) {
        if (pos < begin() || pos > end()) {
            throw out_of_range("Iterator out of range");
        }
        
        size_t index = pos - begin();
        
        if (size_ >= capacity_) {
            reallocate(capacity_ == 0 ? 1 : capacity_ * 2);
        }
        
        for (size_t i = size_; i > index; --i) {
            data[i] = move(data[i - 1]);
        }
        
        data[index] = move(value);
        ++size_;
    }

    void pop_back() {
        if (size_ == 0) throw out_of_range("MyVector is empty");
        --size_;
    }

    void clear() {
        size_ = 0;
    }

    size_t size() const { return this->size_; }
    size_t capacity() const { return this-> capacity_; }

    bool empty() const {
        return size_ == 0;
    }

    void reserve(size_t new_capacity) {
        if (new_capacity > capacity_) {
            reallocate(new_capacity);
        }
    }

    // Các hàm đa năng hóa
    T& operator[](size_t index) {
        return data[index];
    }

    const T& operator[](size_t index) const {
        return data[index];
    }

    MyVector& operator=(const MyVector& other) {
        if (this != &other) {
            delete[] data;
            size_ = other.size_;
            capacity_ = other.size_;
            data = new T[capacity_];
            for (size_t i = 0; i < size_; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    MyVector& operator=(MyVector&& other) noexcept {
        if (this != &other) {
            delete[] data;

            data = other.data;
            size_ = other.size_;
            capacity_ = other.capacity_;

            other.data = nullptr;
            other.size_ = 0;
            other.capacity_ = 0;
        } 
        return *this;
    }

    T& at(size_t index) {
        if (index >= size_) throw out_of_range("MyVector index out of range");
        return data[index];
    }
    
    const T& at(size_t index) const {
        if (index >= size_) throw out_of_range("MyVector index out of range");
        return data[index];
    }
    
    // Các hàm di chuyển
    T& front() { 
        if (empty()) throw out_of_range("MyVector is empty");
        return data[0]; 
    }
    
    const T& front() const { 
        if (empty()) throw out_of_range("MyVector is empty");
        return data[0]; 
    }
    
    T& back() { 
        if (empty()) throw out_of_range("MyVector is empty");
        return data[size_ - 1]; 
    }
    
    const T& back() const { 
        if (empty()) throw out_of_range("MyVector is empty");
        return data[size_ - 1]; 
    }
    
    // ====Iterator====
    T* begin() { return data; }
    const T* begin() const { return data; }
    T* end() { return data + size_; }
    const T* end() const { return data + size_; }

    void swap(MyVector& other) {
        T* temp_data = data;
        data = other.data;
        other.data = temp_data;

        size_t temp_size = size_;
        size_ = other.size_;
        other.size_ = temp_size;

        size_t temp_capacity = capacity_;
        capacity_ = other.capacity_;
        other.capacity_ = temp_capacity;
    }    

    // Xóa phần tử tại vị trí pos
    T* erase(T* pos) {
        if (pos < begin() || pos >= end()) {
            throw out_of_range("Iterator out of range");
        }
        
        size_t index = pos - begin();
        for (size_t i = index; i < size_ - 1; ++i) {
            data[i] = move(data[i + 1]);
        }
        --size_;
        
        return begin() + index;
    }

    // Xóa phần tử trong khoảng [first, last)
    T* erase(T* first, T* last) {
        if (first < begin() || last > end() || first > last) {
            throw out_of_range("Iterators out of range");
        }
        
        if (first == last) return first;
        
        size_t numToErase = last - first;
        size_t startIndex = first - begin();
        
        for (size_t i = startIndex; i < size_ - numToErase; ++i) {
            data[i] = move(data[i + numToErase]);
        }
        
        size_ -= numToErase;
        return begin() + startIndex;
    }
    
    void resize(size_t newSize) {
        if (newSize > capacity_) {
            reallocate(newSize);
        }
        size_ = newSize;
    }

};

