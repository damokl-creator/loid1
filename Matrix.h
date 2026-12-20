#pragma once
#include <vector>
#include <string>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include "Generator.h"

namespace miit::algebra
{
    /**
     * @brief Шаблонный класс матрицы
     * @param T Тип элементов
     */
    template <typename T>
    class Matrix
    {
    private:
        std::vector<std::vector<T>> data;
        size_t rows;
        size_t cols;

    public:
        Matrix() : rows(0), cols(0) {}

        Matrix(const size_t r, const size_t c)
            : rows(r), cols(c), data(r, std::vector<T>(c)) {}

        ~Matrix() = default;
        Matrix(const Matrix&) = default;
        Matrix(Matrix&&) noexcept = default;
        Matrix& operator=(const Matrix&) = default;
        Matrix& operator=(Matrix&&) noexcept = default;

        std::vector<T>& operator[](const size_t r)
        {
            if (r >= rows)
                throw std::out_of_range("Индекс строки выходит за границы матрицы!");
            return data[r];
        }

        const std::vector<T>& operator[](const size_t r) const
        {
            if (r >= rows)
                throw std::out_of_range("Индекс строки выходит за границы матрицы!");
            return data[r];
        }

        size_t getRows() const { return rows; }
        size_t getCols() const { return cols; }

        void fill(const Generator& generator)
        {
            for (size_t i = 0; i < rows; ++i)
                for (size_t j = 0; j < cols; ++j)
                    data[i][j] = static_cast<T>(generator.generate());
        }

        std::string toString() const
        {
            std::ostringstream oss;
            for (size_t i = 0; i < rows; ++i) {
                for (size_t j = 0; j < cols; ++j)
                    oss << data[i][j] << "\t";
                oss << "\n";
            }
            return oss.str();
        }

        void insertRow(const size_t index, const std::vector<T>& row)
        {
            if (index > rows)
                throw std::out_of_range("Индекс вставки выходит за границы матрицы");
            data.insert(data.begin() + index, row);
            rows++;
        }

        std::vector<T> getRow(const size_t index) const
        {
            if (index >= rows)
                throw std::out_of_range("Индекс строки выходит за границы матрицы");
            return data[index];
        }

        friend std::ostream& operator<<(std::ostream& os, const Matrix<T>& matrix)
        {
            os << matrix.toString();
            return os;
        }

        friend std::istream& operator>>(std::istream& is, Matrix<T>& matrix)
        {
            for (size_t i = 0; i < matrix.rows; ++i)
                for (size_t j = 0; j < matrix.cols; ++j)
                    is >> matrix.data[i][j];
            return is;
        }
    };
}
