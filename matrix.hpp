#pragma once

#include <cassert>
#include <cstddef>
#include <cstring>
#include <sstream>
#include <string>

template <typename T, size_t M, size_t N> class Matrix {
  public:
    size_t rows;
    size_t cols;

    Matrix() : rows(M), cols(N) {}

    Matrix(const T (&arr)[M][N]) : rows(M), cols(N) {
        memcpy(this->data, arr, sizeof(T) * M * N);
    }

    // TODO: Override subscript operator
    T &get(size_t row, size_t col) {
        assert(row < this->rows);
        assert(col < this->cols);
        return this->data[row][col];
    }

    const T &get(size_t row, size_t col) const {
        assert(row < this->rows);
        assert(col < this->cols);
        return this->data[row][col];
    }

    template <size_t P>
    Matrix<T, M, P> operator*(const Matrix<T, N, P> &other) const {
        Matrix<T, M, P> res;
        for (int row = 0; row < this->rows; row++) {
            for (int col = 0; col < other.cols; col++) {
                T sum{};
                // Multiply row and column
                for (int i = 0; i < this->cols; i++) {
                    sum += this->get(row, i) * other.get(i, col);
                }
                res.get(row, col) = sum;
            }
        }

        return res;
    }

    std::string to_str() const {
        std::stringstream ss;
        for (int i = 0; i < this->rows; i++) {
            for (int j = 0; j < this->cols; j++) {
                ss << this->get(i, j) << '\t';
            }
            ss << std::endl;
        }
        return ss.str();
    }

  private:
    T data[M][N];
};
