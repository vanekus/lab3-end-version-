#pragma once
#include "ArraySequence.h"
#include <stdexcept>
#include <cmath>
#include <iostream>

template <typename T>
class Vector {
private:
    MutableArraySequence<T>* data;

public:
    explicit Vector(int dimension) : data(new MutableArraySequence<T>(dimension)) {
        for (int i = 0; i < dimension; ++i)
            data->Set(i, T(0));
    }

    explicit Vector(Sequence<T>* seq) {
        data = dynamic_cast<MutableArraySequence<T>*>(seq);
        if (!data) {
            data = new MutableArraySequence<T>();
            for (int i = 0; i < seq->GetLength(); ++i)
                data->Append(seq->Get(i));
            delete seq;
        }
    }

    ~Vector() { delete data; }

    Vector(const Vector&) = delete;
    Vector& operator=(const Vector&) = delete;

    Vector(Vector&& other) noexcept : data(other.data) {
        other.data = nullptr;
    }

    Vector& operator=(Vector&& other) noexcept {
        if (this != &other) {
            delete data;
            data = other.data;
            other.data = nullptr;
        }
        return *this;
    }

    T& operator[](int index) {
        if (index < 0 || index >= data->GetLength())
            throw std::out_of_range("Vector index out of range");
        return const_cast<T&>(data->Get(index));
    }

    const T& operator[](int index) const {
        if (index < 0 || index >= data->GetLength())
            throw std::out_of_range("Vector index out of range");
        return data->Get(index);
    }

    int Size() const { return data->GetLength(); }

    Vector<T> operator+(const Vector<T>& other) const {
        if (Size() != other.Size())
            throw std::invalid_argument("Vectors must have same dimension");
        Vector<T> result(Size());
        for (int i = 0; i < Size(); ++i)
            result[i] = (*this)[i] + other[i];
        return result;
    }

    Vector<T> operator*(T scalar) const {
        Vector<T> result(Size());
        for (int i = 0; i < Size(); ++i)
            result[i] = (*this)[i] * scalar;
        return result;
    }

    T dot(const Vector<T>& other) const {
        if (Size() != other.Size())
            throw std::invalid_argument("Vectors must have same dimension");
        T sum = T(0);
        for (int i = 0; i < Size(); ++i)
            sum += (*this)[i] * other[i];
        return sum;
    }

    double norm() const {
    return std::sqrt(dot(*this));
}

    void Print(std::ostream& os = std::cout) const {
        os << "[";
        for (int i = 0; i < Size(); ++i) {
            os << (*this)[i];
            if (i < Size() - 1) os << ", ";
        }
        os << "]";
    }
};