#ifndef RAW_MATRIX
#define RAW_MATRIX

#include "matrix.h"

class RawMatrix : public Matrix<RawMatrix> {
    private:
    double* matrix = nullptr;

    public:
    //RawMatrix(int size);
    RawMatrix(int rows, int cols);
    RawMatrix(const RawMatrix& other);
    RawMatrix& operator=(const RawMatrix& other);
    RawMatrix(RawMatrix&& other) noexcept;
    RawMatrix& operator=(RawMatrix&& other) noexcept;
    ~RawMatrix();

    const double& operator()(int index) const;
    double& operator()(int index);
    const double& operator()(int rows, int cols) const;
    double& operator()(int rows, int cols);
    double* data() noexcept;
    const double* data() const noexcept;

    void Swap(RawMatrix& other) noexcept;
    void SwapMatrix(double* other_matrix);
};

#endif