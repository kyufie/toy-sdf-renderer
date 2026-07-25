#pragma once

#include <algorithm>
#include <cmath>

#include "matrix.hpp"
#include "vector.hpp"

template <size_t N, typename T> inline double length(const VecN<N, T> &vec) {
    double sum = 0;
    vec.for_each([&sum](double e) mutable { sum += e * e; });
    return std::sqrt(sum);
}

template <size_t N, typename T> inline double length(const VecRef<N, T> &vec) {
    double sum = 0;
    vec.for_each([&sum](double e) mutable { sum += e * e; });
    return std::sqrt(sum);
}

template <size_t N, typename T>
inline double dot(const Vec<N, T> &a, const Vec<N, T> &b) {
    double sum = 0;
    for (int i = 0; i < N; i++)
        sum += a[i] * b[i];
    return sum;
}

template <size_t N, typename T> VecN<N, T> normalize(const VecN<N, T> &vec) {
    return vec / length(vec);
}

template <size_t N, typename T>
VecRef<N, T> normalize(const VecRef<N, T> &vec) {
    return vec / length(vec);
}

template <size_t N, typename T> VecN<N, T> abs(const VecN<N, T> &vec) {
    return vec.map([](T e) { return std::abs(e); });
}

template <size_t N, typename T> VecRef<N, T> abs(const VecRef<N, T> &vec) {
    return vec.map([](T e) { return std::abs(e); });
}

template <size_t N, typename T> VecN<N, T> sin(const VecN<N, T> &vec) {
    return vec.map([](T e) { return std::sin(e); });
}

template <size_t N, typename T> VecRef<N, T> sin(const VecRef<N, T> &vec) {
    return vec.map([](T e) { return std::sin(e); });
}

template <size_t N, typename T> VecN<N, T> max(const VecN<N, T> &x, const T y) {
    return x.map([y](T e) { return std::max(e, y); });
}

template <size_t N, typename T>
VecRef<N, T> max(const VecRef<N, T> &x, const T y) {
    return x.map([y](T e) { return std::max(e, y); });
}

inline double fract(double x) { return x - std::floor(x); }

template <size_t N, typename T> VecN<N, T> fract(const VecN<N, T> &x) {
    return x.map([](T e) { return fract(e); });
}

template <size_t N, typename T> VecN<N, T> fract(const VecRef<N, T> &x) {
    return x.map([](T e) { return fract(e); });
}

template <size_t N, typename T> VecN<N, T> floor(const VecN<N, T> &x) {
    return x.map([](T e) { return floor(e); });
}

template <size_t N, typename T> VecN<N, T> floor(const VecRef<N, T> &x) {
    return x.map([](T e) { return floor(e); });
}

template <size_t M, typename T>
Matrix<T, M, 1> to_matrix(const Vec<M, T> &vec) {
    Matrix<T, M, 1> mat;
    for (int i = 0; i < M; i++) {
        mat.get(i, 0) = vec[i];
    }
    return mat;
}

template <size_t M, typename T> VecN<M, T> to_vec(const Matrix<T, M, 1> &mat) {
    VecN<M, T> vec;
    for (int i = 0; i < M; i++) {
        vec[i] = mat.get(i, 0);
    }
    return vec;
}

template <size_t M, size_t N, typename T>
VecN<M, T> matmul(const Matrix<T, M, N> &mat, const Vec<N, T> &vec) {
    Matrix<T, N, 1> tmp = to_matrix(vec);
    return to_vec(mat * tmp);
}
