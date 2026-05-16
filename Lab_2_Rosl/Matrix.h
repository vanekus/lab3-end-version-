#pragma once
#include "ArraySequence.h"   // MutableArraySequence
#include <stdexcept>
#include <cmath>
#include <iostream>

template <typename T>
class Matrix {
private:
    int rows;
    int cols;
    MutableArraySequence<T>* data;   // одномерный массив длины rows * cols

    // Вспомогательная функция для линейного индекса
    int index(int i, int j) const {
        return i * cols + j;
    }

public:
    // Конструктор rows × cols, заполненный T(0)
    Matrix(int r, int c) : rows(r), cols(c), data(new MutableArraySequence<T>(r * c)) {
        // MutableArraySequence<T>(size) уже заполняет массив значениями T()
        for (int i = 0; i < r * c; ++i)
            data->Set(i, T(0));
    }

    // Деструктор
    ~Matrix() {
        delete data;
    }

    // Запрет копирования
    Matrix(const Matrix&) = delete;
    Matrix& operator=(const Matrix&) = delete;

    // Перемещение
    Matrix(Matrix&& other) noexcept : rows(other.rows), cols(other.cols), data(other.data) {
        other.data = nullptr;
        other.rows = 0;
        other.cols = 0;
    }
    Matrix& operator=(Matrix&& other) noexcept {
        if (this != &other) {
            delete data;
            rows = other.rows; cols = other.cols; data = other.data;
            other.data = nullptr; other.rows = 0; other.cols = 0;
        }
        return *this;
    }

    // Доступ к элементу (неконстантный)
    T& At(int i, int j) {
        if (i < 0 || i >= rows || j < 0 || j >= cols)
            throw std::out_of_range("Matrix index out of range");
        return const_cast<T&>(data->Get(index(i, j)));
    }

    // Константный доступ
    const T& At(int i, int j) const {
        if (i < 0 || i >= rows || j < 0 || j >= cols)
            throw std::out_of_range("Matrix index out of range");
        return data->Get(index(i, j));
    }

    int Rows() const { return rows; }
    int Cols() const { return cols; }

    // Сложение матриц
    Matrix<T> operator+(const Matrix<T>& other) const {
        if (rows != other.rows || cols != other.cols)
            throw std::invalid_argument("Matrix dimensions must agree");
        Matrix<T> result(rows, cols);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                result.At(i, j) = At(i, j) + other.At(i, j);
        return result;
    }

    // Умножение на скаляр
    Matrix<T> operator*(T scalar) const {
        Matrix<T> result(rows, cols);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                result.At(i, j) = At(i, j) * scalar;
        return result;
    }

    // Матричное умножение
    Matrix<T> operator*(const Matrix<T>& other) const {
        if (cols != other.rows)
            throw std::invalid_argument("Matrix multiplication dimensions mismatch");
        Matrix<T> result(rows, other.cols);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < other.cols; ++j) {
                T sum = T(0);
                for (int k = 0; k < cols; ++k)
                    sum += At(i, k) * other.At(k, j);
                result.At(i, j) = sum;
            }
        return result;
    }

    // Транспонирование
    Matrix<T> Transpose() const {
        Matrix<T> result(cols, rows);
        for (int i = 0; i < rows; ++i)
            for (int j = 0; j < cols; ++j)
                result.At(j, i) = At(i, j);
        return result;
    }

    // Норма Фробениуса
    double Norm() const {
        T sum = T(0);
        int total = rows * cols;
        for (int k = 0; k < total; ++k)
            sum += data->Get(k) * data->Get(k);
        return std::sqrt(sum);
    }

    // Вывод
    void Print(std::ostream& os = std::cout) const {
        for (int i = 0; i < rows; ++i) {
            for (int j = 0; j < cols; ++j) {
                os << At(i, j);
                if (j < cols - 1) os << " ";
            }
            os << "\n";
        }
    }
};