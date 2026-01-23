#include <cstdlib>
#include <algorithm>
#include <cassert>
#include <cstring>

class Vector {
    size_t n;
    float *data;

public:
    explicit Vector(size_t n_) : n(n_), data(static_cast<float *>(_aligned_malloc(n * sizeof(float), 64))) {
        assert(data);
        std::memset(data, 0, n);
    }

    Vector(const Vector &other) : Vector(other.n) {
        std::copy(other.data, other.data + n, data);
    }

    Vector(Vector &&other) noexcept : n(other.n), data(other.data) {
        other.n = 0;
        other.data = nullptr;
    }

    Vector &operator=(Vector other) {
        swap(*this, other);
        return *this;
    }

    friend void swap(Vector &a, Vector &b) noexcept {
        std::swap(a.n, b.n);
        std::swap(a.data, b.data);
    }

    ~Vector() {
        _aligned_free(data);
    }

    float &operator[](size_t i) {
        return data[i];
    }

    const float &operator[](size_t i) const {
        return data[i];
    }

    size_t size() const { return n; }
    float *raw() { return data; }
    const float *raw() const { return data; }
};

/*for the purpose of achieving higher memory locality,
 *some matrices are implemented in vertical and horizontal variants.
 *Vertical variants are ment to store columns as continuous memory,
 *while horizontal - rows*/

template<typename T>
class Matrix {
protected:
    float *data;
    Matrix(size_t n) : data(static_cast<float*>(_aligned_malloc(sizeof(float)*n, 64))) {};
    Matrix() = default;

public:
    [[nodiscard]] inline size_t idx(const size_t &i, const size_t &j) const {
        return static_cast<T *>(this)->idx_impl(i, j);
    }

    //retrieve element
    float &operator()(const size_t &i, const size_t &j) {
        return data[idx(i, j)];
    }

    const float &operator()(const size_t &i, const size_t &j) const {
        return data[idx(i, j)];
    }

    //retrieve element from transpose
    float &operator[](const size_t &i, const size_t &j) {
        return data[idx(j, i)];
    }

    const float &operator[](const size_t &i, const size_t &j) const {
        return data[idx(j, i)];
    }
};

class HorizontalSymmetric final : Matrix<HorizontalSymmetric> {
    size_t n;

    size_t idx_impl(const size_t &i, const size_t &j) {
        return (i - 1) * i / 2 + (j - 1);
    }

    class Matrix;

    friend inline size_t idx(const size_t &i, const size_t &j);

public:
    HorizontalSymmetric(size_t n_) : Matrix<HorizontalSymmetric>(n_ * (n_ + 1) / 2), n(n_) {
        assert(data);
    }
};

class VerticalSymmetric final : Matrix<VerticalSymmetric> {
    size_t n;

    size_t idx_impl(const size_t &i, const size_t &j) {
        return n * (j - 1) - (j - 2) * (j - 1) / 2 + i - j;
    }

    class Matrix;

    friend inline size_t idx(const size_t &i, const size_t &j);

public:
    VerticalSymmetric(size_t n_) : Matrix<VerticalSymmetric>(), n(n_) {
        data = static_cast<float *>(_aligned_malloc(n * (n + 1) / 2 * sizeof(float), 64));
        assert(data);
    }
};

/*following two matrices were ment to store factors of QR-factorization
 *of Tridiagonal Symmetric Matrix and Tridiagonal matrix itself.
 * Due to the structure of Tridiagonal matrix and
 * it's QR factors (Q is Upper-Hessenberg, R has only main, first and second superdiagonals),
 * there is a possibility to perform QR iteration tridiagonal T via reduced Householder reflectors only
 * storing 2 matrices in memory.
 */

//upper triangular with possible non-zero values on first subdiagonal
// class UpperHessenberg final : Matrix<UpperHessenberg> {
//     size_t n;
//
//     size_t idx_impl(const size_t &i, const size_t &j) const {
//         assert(true);
//     }
//
// public:
//     UpperHessenberg(size_t n_) : n(n_) {
//         data = static_cast<float *>(_aligned_malloc(sizeof(float) * (n - 1 + n * (n + 1) / 2), 64));
//     }
//
//     float *raw() {
//         return data;
//     }
// };

class TridiagonalSymmetric final : Matrix<TridiagonalSymmetric> {
    size_t n;
public:
    TridiagonalSymmetric(size_t n_) : Matrix( (n_<<1) - 1), n(n_) {
        assert(data);
    }

    float* raw() {
        return data;
    }

    TridiagonalSymmetric(TridiagonalSymmetric &&other) noexcept : n(other.n) {
        data = other.data;
        other.n = 0;
        other.data = nullptr;
    }
};
