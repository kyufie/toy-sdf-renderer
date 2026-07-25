#pragma once

#include <array>
#include <cassert>
#include <cstring>
#include <functional>

template <size_t M, typename T> class VecRef;
template <size_t M, typename T> class VecN;

template <size_t M, typename T> class Vec {
  public:
    virtual T &operator[](size_t idx) = 0;
    virtual const T &operator[](size_t idx) const = 0;

    inline void for_each(std::function<void(T)> fn) const {
        for (int i = 0; i < M; i++) {
            fn((*this)[i]);
        }
    }

    inline VecN<M, T> map(std::function<T(T)> fn) const {
        VecN<M, T> newvec;
        for (int i = 0; i < M; i++) {
            newvec[i] = fn((*this)[i]);
        }
        return newvec;
    }

    inline void
    element_wise_transform(const Vec &other,
                           std::function<T(const T &a, const T &b)> f) {
        for (int i = 0; i < M; i++) {
            (*this)[i] = f((*this)[i], other[i]);
        }
    }

    inline void
    element_wise_transform(const T &other,
                           std::function<T(const T &a, const T &b)> f) {
        for (int i = 0; i < M; i++) {
            (*this)[i] = f((*this)[i], other);
        }
    }

    inline Vec &operator/=(const Vec &other) {
        element_wise_transform(other, std::divides());
        return *this;
    }

    inline Vec &operator/=(const T &other) {
        element_wise_transform(other, std::divides());
        return *this;
    }

    inline VecN<M, T> operator/(const Vec &rhs) const {
        VecN<M, T> tmp = *this;
        tmp /= rhs;
        return tmp;
    }

    inline VecN<M, T> operator/(const T rhs) const {
        VecN<M, T> tmp = *this;
        tmp /= rhs;
        return tmp;
    }

    inline Vec &operator*=(const Vec &other) {
        element_wise_transform(other, std::multiplies());
        return *this;
    }

    inline Vec &operator*=(const T &other) {
        element_wise_transform(other, std::multiplies());
        return *this;
    }

    inline VecN<M, T> operator*(const Vec &rhs) const {
        VecN<M, T> tmp = *this;
        tmp *= rhs;
        return tmp;
    }

    inline VecN<M, T> operator*(const T rhs) const {
        VecN<M, T> tmp = *this;
        tmp *= rhs;
        return tmp;
    }

    inline Vec &operator+=(const Vec &other) {
        element_wise_transform(other, std::plus());
        return *this;
    }

    inline Vec &operator+=(const T &other) {
        element_wise_transform(other, std::plus());
        return *this;
    }

    inline VecN<M, T> operator+(const Vec &rhs) const {
        VecN<M, T> tmp = *this;
        tmp += rhs;
        return tmp;
    }

    inline VecN<M, T> operator+(const T rhs) const {
        VecN<M, T> tmp = *this;
        tmp += rhs;
        return tmp;
    }

    inline Vec &operator-=(const Vec &other) {
        element_wise_transform(other, std::minus());
        return *this;
    }

    inline Vec &operator-=(const T &other) {
        element_wise_transform(other, std::minus());
        return *this;
    }

    inline VecN<M, T> operator-(const Vec &rhs) const {
        VecN<M, T> tmp = *this;
        tmp -= rhs;
        return tmp;
    }

    inline VecN<M, T> operator-(const T rhs) const {
        VecN<M, T> tmp = *this;
        tmp -= rhs;
        return tmp;
    }

    inline T &x()
        requires(M >= 1)
    {
        return (*this)[0];
    }

    inline T &y()
        requires(M >= 2)
    {
        return (*this)[1];
    }

    inline T &z()
        requires(M >= 3)
    {
        return (*this)[2];
    }

    inline VecRef<2, T> xx()
        requires(M >= 1)
    {
        return VecRef<2, T>({&(*this)[0], &(*this)[0]});
    }

    inline VecRef<2, T> xy()
        requires(M >= 2)
    {
        return VecRef<2, T>({&(*this)[0], &(*this)[1]});
    }

    inline VecRef<2, T> xz()
        requires(M >= 3)
    {
        return VecRef<2, T>({&(*this)[0], &(*this)[2]});
    }

    inline VecRef<2, T> yx()
        requires(M >= 2)
    {
        return VecRef<2, T>({&(*this)[1], &(*this)[0]});
    }

    inline VecRef<2, T> yy()
        requires(M >= 2)
    {
        return VecRef<2, T>({&(*this)[1], &(*this)[1]});
    }

    inline VecRef<2, T> yz()
        requires(M >= 3)
    {
        return VecRef<2, T>({&(*this)[1], &(*this)[2]});
    }

    inline VecRef<2, T> zx()
        requires(M >= 3)
    {
        return VecRef<2, T>({&(*this)[2], &(*this)[0]});
    }

    inline VecRef<2, T> zy()
        requires(M >= 3)
    {
        return VecRef<2, T>({&(*this)[2], &(*this)[1]});
    }

    inline VecRef<2, T> zz()
        requires(M >= 3)
    {
        return VecRef<2, T>({&(*this)[2], &(*this)[2]});
    }

    inline VecRef<3, T> xxx()
        requires(M >= 1)
    {
        return VecRef<3, T>({&(*this)[0], &(*this)[0], &(*this)[0]});
    }

    inline VecRef<3, T> xxy()
        requires(M >= 2)
    {
        return VecRef<3, T>({&(*this)[0], &(*this)[0], &(*this)[1]});
    }

    inline VecRef<3, T> xxz()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[0], &(*this)[0], &(*this)[2]});
    }

    inline VecRef<3, T> xyx()
        requires(M >= 2)
    {
        return VecRef<3, T>({&(*this)[0], &(*this)[1], &(*this)[0]});
    }

    inline VecRef<3, T> xyy()
        requires(M >= 2)
    {
        return VecRef<3, T>({&(*this)[0], &(*this)[1], &(*this)[1]});
    }

    inline VecRef<3, T> xyz()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[0], &(*this)[1], &(*this)[2]});
    }

    inline VecRef<3, T> xzx()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[0], &(*this)[2], &(*this)[0]});
    }

    inline VecRef<3, T> xzy()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[0], &(*this)[2], &(*this)[1]});
    }

    inline VecRef<3, T> xzz()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[0], &(*this)[2], &(*this)[2]});
    }

    inline VecRef<3, T> yxx()
        requires(M >= 2)
    {
        return VecRef<3, T>({&(*this)[1], &(*this)[0], &(*this)[0]});
    }

    inline VecRef<3, T> yxy()
        requires(M >= 2)
    {
        return VecRef<3, T>({&(*this)[1], &(*this)[0], &(*this)[1]});
    }

    inline VecRef<3, T> yxz()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[1], &(*this)[0], &(*this)[2]});
    }

    inline VecRef<3, T> yyx()
        requires(M >= 2)
    {
        return VecRef<3, T>({&(*this)[1], &(*this)[1], &(*this)[0]});
    }

    inline VecRef<3, T> yyy()
        requires(M >= 2)
    {
        return VecRef<3, T>({&(*this)[1], &(*this)[1], &(*this)[1]});
    }

    inline VecRef<3, T> yyz()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[1], &(*this)[1], &(*this)[2]});
    }

    inline VecRef<3, T> yzx()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[1], &(*this)[2], &(*this)[0]});
    }

    inline VecRef<3, T> yzy()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[1], &(*this)[2], &(*this)[1]});
    }

    inline VecRef<3, T> yzz()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[1], &(*this)[2], &(*this)[2]});
    }

    inline VecRef<3, T> zxx()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[2], &(*this)[0], &(*this)[0]});
    }

    inline VecRef<3, T> zxy()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[2], &(*this)[0], &(*this)[1]});
    }

    inline VecRef<3, T> zxz()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[2], &(*this)[0], &(*this)[2]});
    }

    inline VecRef<3, T> zyx()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[2], &(*this)[1], &(*this)[0]});
    }

    inline VecRef<3, T> zyy()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[2], &(*this)[1], &(*this)[1]});
    }

    inline VecRef<3, T> zyz()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[2], &(*this)[1], &(*this)[2]});
    }

    inline VecRef<3, T> zzx()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[2], &(*this)[2], &(*this)[0]});
    }

    inline VecRef<3, T> zzy()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[2], &(*this)[2], &(*this)[1]});
    }

    inline VecRef<3, T> zzz()
        requires(M >= 3)
    {
        return VecRef<3, T>({&(*this)[2], &(*this)[2], &(*this)[2]});
    }

    inline T x() const
        requires(M >= 1)
    {
        return (*this)[0];
    }

    inline T y() const
        requires(M >= 2)
    {
        return (*this)[1];
    }

    inline T z() const
        requires(M >= 3)
    {
        return (*this)[2];
    }

    inline VecN<2, T> xx() const
        requires(M >= 1)
    {
        return VecN<2, T>({(*this)[0], (*this)[0]});
    }

    inline VecN<2, T> xy() const
        requires(M >= 2)
    {
        return VecN<2, T>({(*this)[0], (*this)[1]});
    }

    inline VecN<2, T> xz() const
        requires(M >= 3)
    {
        return VecN<2, T>({(*this)[0], (*this)[2]});
    }

    inline VecN<2, T> yx() const
        requires(M >= 2)
    {
        return VecN<2, T>({(*this)[1], (*this)[0]});
    }

    inline VecN<2, T> yy() const
        requires(M >= 2)
    {
        return VecN<2, T>({(*this)[1], (*this)[1]});
    }

    inline VecN<2, T> yz() const
        requires(M >= 3)
    {
        return VecN<2, T>({(*this)[1], (*this)[2]});
    }

    inline VecN<2, T> zx() const
        requires(M >= 3)
    {
        return VecN<2, T>({(*this)[2], (*this)[0]});
    }

    inline VecN<2, T> zy() const
        requires(M >= 3)
    {
        return VecN<2, T>({(*this)[2], (*this)[1]});
    }

    inline VecN<2, T> zz() const
        requires(M >= 3)
    {
        return VecN<2, T>({(*this)[2], (*this)[2]});
    }

    inline VecN<3, T> xxx() const
        requires(M >= 1)
    {
        return VecN<3, T>({(*this)[0], (*this)[0], (*this)[0]});
    }

    inline VecN<3, T> xxy() const
        requires(M >= 2)
    {
        return VecN<3, T>({(*this)[0], (*this)[0], (*this)[1]});
    }

    inline VecN<3, T> xxz() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[0], (*this)[0], (*this)[2]});
    }

    inline VecN<3, T> xyx() const
        requires(M >= 2)
    {
        return VecN<3, T>({(*this)[0], (*this)[1], (*this)[0]});
    }

    inline VecN<3, T> xyy() const
        requires(M >= 2)
    {
        return VecN<3, T>({(*this)[0], (*this)[1], (*this)[1]});
    }

    inline VecN<3, T> xyz() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[0], (*this)[1], (*this)[2]});
    }

    inline VecN<3, T> xzx() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[0], (*this)[2], (*this)[0]});
    }

    inline VecN<3, T> xzy() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[0], (*this)[2], (*this)[1]});
    }

    inline VecN<3, T> xzz() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[0], (*this)[2], (*this)[2]});
    }

    inline VecN<3, T> yxx() const
        requires(M >= 2)
    {
        return VecN<3, T>({(*this)[1], (*this)[0], (*this)[0]});
    }

    inline VecN<3, T> yxy() const
        requires(M >= 2)
    {
        return VecN<3, T>({(*this)[1], (*this)[0], (*this)[1]});
    }

    inline VecN<3, T> yxz() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[1], (*this)[0], (*this)[2]});
    }

    inline VecN<3, T> yyx() const
        requires(M >= 2)
    {
        return VecN<3, T>({(*this)[1], (*this)[1], (*this)[0]});
    }

    inline VecN<3, T> yyy() const
        requires(M >= 2)
    {
        return VecN<3, T>({(*this)[1], (*this)[1], (*this)[1]});
    }

    inline VecN<3, T> yyz() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[1], (*this)[1], (*this)[2]});
    }

    inline VecN<3, T> yzx() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[1], (*this)[2], (*this)[0]});
    }

    inline VecN<3, T> yzy() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[1], (*this)[2], (*this)[1]});
    }

    inline VecN<3, T> yzz() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[1], (*this)[2], (*this)[2]});
    }

    inline VecN<3, T> zxx() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[2], (*this)[0], (*this)[0]});
    }

    inline VecN<3, T> zxy() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[2], (*this)[0], (*this)[1]});
    }

    inline VecN<3, T> zxz() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[2], (*this)[0], (*this)[2]});
    }

    inline VecN<3, T> zyx() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[2], (*this)[1], (*this)[0]});
    }

    inline VecN<3, T> zyy() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[2], (*this)[1], (*this)[1]});
    }

    inline VecN<3, T> zyz() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[2], (*this)[1], (*this)[2]});
    }

    inline VecN<3, T> zzx() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[2], (*this)[2], (*this)[0]});
    }

    inline VecN<3, T> zzy() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[2], (*this)[2], (*this)[1]});
    }

    inline VecN<3, T> zzz() const
        requires(M >= 3)
    {
        return VecN<3, T>({(*this)[2], (*this)[2], (*this)[2]});
    }
};

template <size_t N, typename T> class VecRef;

template <size_t M, typename T> class VecN : public Vec<M, T> {
  public:
    std::array<T, M> data;

    VecN() {}

    VecN(T x) { data.fill(x); }

    VecN(const VecRef<M, T> &ref) {
        for (int i = 0; i < M; i++) {
            this->data[i] = *ref.data[i];
        }
    }

    VecN(const Vec<M, T> &init) {
        for (int i = 0; i < M; i++)
            this->data[i] = init[i];
    }

    VecN(const std::array<T, M> &init) : data(init) {}

    inline T &operator[](size_t idx) override { return this->data[idx]; }

    inline const T &operator[](size_t idx) const override {
        return this->data[idx];
    }

    VecN &operator=(const Vec<M, T> &other) {
        for (int i = 0; i < M; i++) {
            (*this)[i] = other[i];
        }
        return *this;
    }
};

template <size_t M, typename T> class VecRef : public Vec<M, T> {
  public:
    std::array<T *, M> data;

    VecRef(std::array<T *, M> &&init) : data(init) {}

    VecRef(Vec<M, T> &init) {
        for (int i = 0; i < M; i++)
            this->data[i] = &init[i];
    }

    inline T &operator[](size_t idx) override { return *this->data[idx]; }

    inline const T &operator[](size_t idx) const override {
        return *this->data[idx];
    }

    VecRef &operator=(const Vec<M, T> &other) {
        for (int i = 0; i < M; i++) {
            (*this)[i] = other[i];
        }
        return *this;
    }
};

using Vec2 = VecN<2, double>;
using Vec3 = VecN<3, double>;
