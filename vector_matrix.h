#ifndef VECTOR_MATRIX
#define VECTOR_MATRIX

#include "matrix.h"
#include <vector>

class VectorMatrix: public Matrix<VectorMatrix> {
    private:
    std::vector<double> matrix;

    public:
    VectorMatrix(int rows, int cols);
    const double& operator()(int index) const;
    double& operator()(int index);
    double& operator()(int rows, int cols);
    const double& operator()(int rows, int cols) const;
    double* data() noexcept;
    const double* data() const noexcept;


    void Swap(VectorMatrix& other) noexcept;
};

#endif