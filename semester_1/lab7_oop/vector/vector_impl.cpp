#include "vector_impl.h"

#include <iostream>
#include <stdexcept>


Vector::Vector() : data_(nullptr), size_(0), capacity_(0) {
}


Vector::Vector(std::size_t size) : data_(nullptr), size_(size), capacity_(size) {

    if (capacity_ > 0) {
        data_ = new int[capacity_];

        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = 0;
        }
    }
}


Vector::Vector(std::initializer_list<int> list)
    : data_(nullptr), size_(list.size()), capacity_(list.size()) {

    if (capacity_ > 0) {
        data_ = new int[capacity_];

        std::size_t i = 0;

        for (int value : list) {
            data_[i] = value;
            ++i;
        }
    }
}


Vector::Vector(const Vector& other)
    : data_(nullptr), size_(other.size_), capacity_(other.capacity_) {

    if (capacity_ > 0) {
        data_ = new int[capacity_];

        for (std::size_t i = 0; i < size_; ++i) {
            data_[i] = other.data_[i];
        }
    }
}


Vector& Vector::operator=(const Vector& other) {
    if (this != &other) {
        int* newData = nullptr;

        if (other.capacity_ > 0) {
            newData = new int[other.capacity_];

            for (std::size_t i = 0; i < other.size_; ++i) {
                newData[i] = other.data_[i];
            }
        }

        delete[] data_;

        data_ = newData;
        size_ = other.size_;
        capacity_ = other.capacity_;
    }

    return *this;
}


Vector::~Vector() {
    delete[] data_;
}


void Vector::Swap(Vector& other) {
    int* tempData = data_;
    data_ = other.data_;
    other.data_ = tempData;

    std::size_t tempSize = size_;
    size_ = other.size_;
    other.size_ = tempSize;

    std::size_t tempCapacity = capacity_;
    capacity_ = other.capacity_;
    other.capacity_ = tempCapacity;
}


int& Vector::operator[](std::size_t index) {
    return data_[index];
}

const int& Vector::operator[](std::size_t index) const {
    return data_[index];
}


int& Vector::At(std::size_t index) {
    if (index >= size_) {
        throw std::out_of_range("Vector index out of range");
    }

    return data_[index];
}

const int& Vector::At(std::size_t index) const {
    if (index >= size_) {
        throw std::out_of_range("Vector index out of range");
    }

    return data_[index];
}


std::size_t Vector::Size() const {
    return size_;
}

std::size_t Vector::Capacity() const {
    return capacity_;
}


void Vector::PushBack(int value) {
    if (size_ == capacity_) {
        std::size_t newCapacity = (capacity_ == 0) ? 2 : capacity_ * 2;

        Reserve(newCapacity);
    }

    data_[size_] = value;
    ++size_;
}


void Vector::PopBack() {
    if (size_ > 0) {
        --size_;
    }
}


void Vector::Clear() {
    size_ = 0;
}


void Vector::Reserve(std::size_t newCapacity) {
    if (newCapacity <= capacity_) {
        return;
    }

    int* newData = new int[newCapacity];

    for (std::size_t i = 0; i < size_; ++i) {
        newData[i] = data_[i];
    }

    delete[] data_;

    data_ = newData;
    capacity_ = newCapacity;
}


std::ostream& operator<<(std::ostream& out, const Vector& v) {
    out << "[";

    for (std::size_t i = 0; i < v.size_; ++i) {
        out << v.data_[i];

        if (i < v.size_ - 1) {
            out << ", ";
        }
    }

    out << "]";

    return out;
}
