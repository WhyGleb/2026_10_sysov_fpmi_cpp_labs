
#include "vector_impl.h"

Vector::Vector() : ptr_(nullptr), size_(0), capacity_(0) {
}
Vector::Vector(const int64_t n) {
    ptr_ = new int[n]{}; // new int[0]
    size_ = n;
    capacity_ = n;
}
Vector::Vector(const Vector& other) {
    size_ = other.size_;
    capacity_ = other.capacity_;
    ptr_ = new int[capacity_];
    for (int64_t i = 0; i < size_; i++) {
        ptr_[i] = other.ptr_[i];
    }
}
Vector::Vector(std::initializer_list<int> list) {
    size_ = list.size();
    capacity_ = list.size();
    ptr_ = new int[capacity_];
    std::copy(list.begin(), list.end(), ptr_);
}
Vector& Vector::operator=(const Vector& other) {
    if (ptr_ == other.ptr_) {
        return *this;
    }
    size_ = other.size_;
    capacity_ = other.capacity_;
    delete[] ptr_;
    ptr_ = new int[capacity_];
    for (int64_t i = 0; i < size_; i++) {
        ptr_[i] = other.ptr_[i];
    }
    return *this;
}
Vector::~Vector() {
    delete[] ptr_;
    ptr_ = nullptr;
}
void Vector::Swap(Vector& other) {
    std::swap(ptr_, other.ptr_);
    std::swap(size_, other.size_);
    std::swap(capacity_, other.capacity_);
}
int& Vector::operator[](int64_t index) {
    return ptr_[index];
}
const int& Vector::operator[](int64_t index) const {
    return ptr_[index];
}
int& Vector::At(int64_t index) {
    if (index >= size_) {
        throw std::out_of_range("За границами вектора");
    }
    return ptr_[index];
}
const int& Vector::At(int64_t index) const {
    if (index >= size_) {
        throw std::out_of_range("За границами вектора");
    }
    return ptr_[index];
}
int64_t Vector::Size() const {
    return size_;
}
int64_t Vector::Capacity() const {
    return capacity_;
}
void Vector::PushBack(const int& x) {

	// if (size_ == capacity_) {
	// 	Reserve(capacity_ == 0 ? 1 : 2 * capacity_);
	// }
	// ptr_[size_] = x;
	// ++size_;

    if (size_ < capacity_) {
        ptr_[size_] = x;
        size_++;
        return;
    }
    if (capacity_ == 0) {
        delete[] ptr_;
        ptr_ = new int[1];
        ptr_[0] = x;
        size_ = 1;
        capacity_ = 1;
        return;
    }
    int* temp = new int[2 * capacity_];
    for (int64_t i = 0; i < size_; i++) {
        temp[i] = ptr_[i];
    }
    temp[size_] = x;
    delete[] ptr_;
    ptr_ = temp;
    temp = nullptr;
    size_++;
    capacity_ *= 2;
}
void Vector::PopBack() {
    if (size_ == 0) {
        return;
    }
    int* temp = new int[capacity_];
    for (int64_t i = 0; i < size_ - 1; i++) {
        temp[i] = ptr_[i];
    }
    size_--;
    delete[] ptr_;
    ptr_ = temp;
    temp = nullptr;
}
void Vector::Clear() {
    delete[] ptr_;
    ptr_ = new int[capacity_];
    size_ = 0;
}
void Vector::Reserve(const int64_t& n) {
    if (capacity_ >= n) {
        return;
    }
    int* temp = new int[n];
    capacity_ = n;
    for (int64_t i = 0; i < size_; i++) {
        temp[i] = ptr_[i];
    }
    delete[] ptr_;
    ptr_ = temp;
    temp = nullptr;
    capacity_ = n;
}
std::ostream& operator<<(std::ostream& out, const Vector& v) {
    if (v.size_ == 0) {
        out << "[]";
    }
    if (v.size_ == 1) {
        out << "[" << v.ptr_[0] << "]";
    }
    if (v.size_ > 1) {
        out << "[";
        for (int64_t i = 0; i < v.size_ - 1; i++) {
            out << v.ptr_[i] << ", ";
        }
        out << v.ptr_[v.size_ - 1] << "]";
    }
    return out;
}
