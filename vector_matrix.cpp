#include "vector_matrix.h"

VectorMatrix::VectorMatrix(int rows, int cols) : matrix(rows*cols, 0.0){
    if(rows == 0 || cols == 0) return;
    rows_ = rows;
    cols_ = cols;
}

const double& VectorMatrix::operator()(int index) const {
    return matrix[index];
}
double& VectorMatrix::operator()(int index) {
    return matrix[index];
}

double& VectorMatrix::operator()(int rows, int cols){
    return matrix[rows*cols_ + cols];
}

const double& VectorMatrix::operator()(int rows, int cols) const{
    return matrix[rows*cols_ + cols];
}

double* VectorMatrix::data() noexcept {
    return matrix.data();
}
const double* VectorMatrix::data() const noexcept{
    return matrix.data();
}

void VectorMatrix::Swap(VectorMatrix& other) noexcept{
    std::swap(cols_, other.cols_);
    std::swap(rows_, other.rows_);
    matrix.swap(other.matrix);
}