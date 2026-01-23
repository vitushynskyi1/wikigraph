#ifndef WIKIGRAPH_RUNTIME_STRUCTURES_H
#define WIKIGRAPH_RUNTIME_STRUCTURES_H
#endif
#include <cstdio>

class Vector {
    size_t n;
    float *data;

public:
    explicit Vector(size_t);

    Vector(const Vector &);

    Vector(Vector &&) noexcept;

    Vector &operator=(Vector);

    ~Vector();

    float &operator[](size_t);

    const float &operator[](size_t) const;

    size_t size() const;

    float *raw();

    const float *raw() const;
};

template<typename T>
class Matrix {
protected:
    float *data;

    Matrix(size_t);

public:
    [[nodiscard]] inline size_t idx(const size_t &, const size_t &) const;

    float &operator()(const size_t &, const size_t &);

    const float &operator()(const size_t &, const size_t &) const;

    float &operator[](const size_t &, const size_t &);

    const float &operator[](const size_t &, const size_t &) const;
};

class HorizontalSymmetric final : Matrix<HorizontalSymmetric> {
    size_t n;

    size_t idx_impl(const size_t &, const size_t &) const;

public:
    HorizontalSymmetric(size_t);
};

class VerticalSymmetric final : Matrix<VerticalSymmetric> {
    size_t n;

    size_t idx_impl(const size_t &, const size_t &) const;

public:
    VerticalSymmetric(size_t);
};

class TridiagonalSymmetric final : Matrix<TridiagonalSymmetric> {
    size_t n;

    size_t idx_impl(const size_t &, const size_t &) const;

public:
    TridiagonalSymmetric(size_t);
    float* raw();
};


