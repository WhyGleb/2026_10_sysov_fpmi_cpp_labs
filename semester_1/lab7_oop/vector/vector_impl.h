#pragma once
#include <cstdint>
#include <cstddef>
#include <initializer_list>
#include <algorithm>
#include <stdexcept>
#include <iostream>

class Vector {
public:
    Vector();
    Vector(const int64_t n);
    Vector(const Vector& other);
    Vector(std::initializer_list<int> list);
    Vector& operator=(const Vector& other);
    ~Vector();
    void Swap(Vector& other);
    int& operator[](int64_t index);
    const int& operator[](int64_t index) const;
    int& At(int64_t index);
    const int& At(int64_t index) const;
    int64_t Size() const;
    int64_t Capacity() const;
    void PushBack(const int& x);
    void PopBack();
    void Clear();
    void Reserve(const int64_t& n);
    friend std::ostream& operator<<(std::ostream& out, const Vector& v);

private:
    int* ptr_;
	
    int64_t size_;
    int64_t capacity_;
};
