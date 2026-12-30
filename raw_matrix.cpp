#include "raw_matrix.h"

RawMatrix::RawMatrix(int rows, int cols) {
    if(rows <= 0 || cols <= 0) return;
    rows_ = rows;
    cols_ = cols;
    matrix = new double[rows_*cols_]();    
}

const double& RawMatrix::operator()(int index) const {
    return matrix[index];
}
double& RawMatrix::operator()(int index) {
    return matrix[index];
}

double& RawMatrix::operator()(int rows, int cols){
    return matrix[rows*cols_ + cols];
}

const double& RawMatrix::operator()(int rows, int cols) const{
    return matrix[rows*cols_ + cols];
}

double* RawMatrix::data() noexcept{
    return matrix;
}

const double* RawMatrix::data() const noexcept{
    return matrix;
}

RawMatrix::RawMatrix(const RawMatrix& other) {
    this->rows_ = other.rows_;
    this->cols_ = other.cols_;
    matrix = new double[rows_ * cols_]();
    std::copy(other.matrix, other.matrix + rows_*cols_, matrix);
}

RawMatrix::RawMatrix(RawMatrix&& other) noexcept {
    this->rows_ = other.rows_;
    this->cols_ = other.cols_;
    matrix = other.matrix;

    other.rows_ = other.cols_ = 0;
    other.matrix = nullptr;
}

RawMatrix& RawMatrix::operator=(const RawMatrix& other){
    if(this == &other) return (*this);
    RawMatrix tmp(other);
    Swap(tmp);
    return (*this);
}

RawMatrix& RawMatrix::operator=(RawMatrix&& other) noexcept{
    if(this == &other) return (*this);
    RawMatrix tmp(std::move(other));
    Swap(tmp);
    return (*this);
}

void RawMatrix::Swap(RawMatrix& other) noexcept{
    std::swap(matrix, other.matrix);
    std::swap(rows_, other.rows_);
    std::swap(cols_, other.cols_);
}

void RawMatrix::SwapMatrix(double* other_matrix) {
    double* tmp = other_matrix;
    other_matrix = matrix;
    matrix = tmp;
}

RawMatrix::~RawMatrix() {
    delete[] matrix;
}