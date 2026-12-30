#ifndef MATRIX
#define MATRIX

#include <stdexcept>
#include <concepts>
#include <algorithm>
#include <cmath>

template <typename Derived>
class Matrix {
    protected:
    int rows_ = 0;
    int cols_ = 0;
    ~Matrix() noexcept = default;

    private:
    Matrix() noexcept = default;
    friend Derived;

    public:
    Derived& Self() noexcept{
        return static_cast<Derived&>(*this);
    }

    const Derived& Self() const noexcept{
        return static_cast<const Derived&>(*this);
    }

    int GetRows(){ return rows_;}
    int GetCols(){ return cols_;}
    int GetRows() const noexcept{ return rows_;}
    int GetCols() const noexcept{ return cols_;}

    void SetRows(int rows){
        if(rows <= 0) throw std::invalid_argument("error size");
        Self().Resize(rows, cols_);
    }

    void SetCols(int cols){
        if(cols <= 0) throw std::invalid_argument("error size");
        Self().Resize(rows_, cols);
    }

    template <typename OtherDerived>
    bool EqMatrix(const Matrix<OtherDerived>& other) const noexcept{
        if (cols_ !=  other.GetCols() ||
            rows_ != other.GetRows()) return false;
        
        bool res = true;
        for(int i = 0; i < cols_ * rows_; i++) {
            res &= ((std::fabs(other.Self()(i)) - std::fabs(Self()(i))) < 1e-7);
        }
        return res;
    }

    void Resize(int rows, int cols){
        if(rows <= 0 || cols <= 0 || (rows == rows_ && cols == cols_)) return;
        Derived buf(rows, cols);
        int max_rows = rows_  ^ ((rows ^ rows_) & (-(rows < rows_)));
        int max_cols = cols_ ^ ((cols ^ cols_) & (-(cols < cols_)));

        for(int i = 0; i < max_rows; i++) {
            for(int j = 0; j < max_cols; j++) {
                buf(i,j) = Self()(i,j);
            }
        }
        
        Self().Swap(buf);
    }

    template <typename OtherDerived>
    void SumMatrix(const Matrix<OtherDerived>& other) {
        if(rows_ != other.GetRows() || cols_ != other.GetCols()) throw std::invalid_argument("Error size");

        for(int i = 0; i < rows_ * cols_; i++) {
            Self()(i) += other.Self()(i);
        }
    }

    template <typename OtherDerived>
    void SubMatrix(const Matrix<OtherDerived>& other) {
        if(rows_ != other.GetRows() || cols_ != other.GetCols()) throw std::invalid_argument("Error size");

        for(int i = 0; i < rows_ * cols_; i++) {
            Self()(i) -= other.Self()(i);
        }
    }

    void MulNumber(const double num){
        for(int i = 0; i < rows_*cols_; i++) {
            Self()(i)*= num;
        }
    }

    template<typename OtherDerived>
    void MulMatrix(const Matrix<OtherDerived>& other){
        if(cols_ != other.GetRows()) throw std::invalid_argument("Error size");

        Derived buf(rows_, other.GetCols());

        for(int i = 0; i < buf.GetRows(); i++) {
            for(int k = 0; k < other.GetRows(); k++) {
                double tmp = Self()(i,k);
                for(int j = 0; j < buf.GetCols(); j++ ) {
                    buf.Self()(i,j) += tmp * other.Self()(k,j);
                }
            }
        }
        
        Self() = std::move(buf);
        //Self().Swap(buf);
    }

    Derived Transponse() {
        Derived res(cols_, rows_);

        for(int i = 0; i < rows_; i++) {
            for(int j = 0; j < cols_; j++) {
                res(j, i) = Self()(i, j);
            }
        }

        return res;
    }

    void TransponseSq() {
        if(rows_ != cols_) return;

        for(int i = 0; i < rows_; i++) {
            for(int j = i+1; j < cols_ ; j++)  {
                std::swap(Self()(i,j), Self()(j, i));
            }
        }
    }

    template<typename OtherDerived>
    Derived& operator+=(const Matrix<OtherDerived>& rhs) {
        Self().SumMatrix(rhs);
        return Self();
    }

    template<typename OtherDerived>
    Derived& operator-=(const Matrix<OtherDerived>& rhs) {
        Self().SubMatrix(rhs);
        return Self();
    }
    
    template<typename OtherDerived>
    Derived& operator*=(const Matrix<OtherDerived>& rhs) {
        Self().MulMatrix(rhs);
        return Self();
    }
    
    Derived& operator*=(const double num) {
        Self().MulNumber(num);
        return Self();
    }

    double Determinant(){
        if(rows_ != cols_) throw std::invalid_argument("matrix not squared");
        if(rows_ == 1) return Self()(0);

        Derived tmp(Self());
        double det = 1.0;

        for(int i = 0; i < rows_; i++) {
            int idx_pivot = i;
            for(int j = i; j < rows_; j++) {
                if(std::fabs(tmp(j, i)) > std::fabs(tmp(idx_pivot,i))) idx_pivot = j;
            }

            if(std::fabs(tmp(idx_pivot,i)) < 1e-7) return 0.0;

            if(idx_pivot != i) {
                std::swap_ranges(&tmp(i,i), &tmp(i,0) + rows_, &tmp(idx_pivot, i));
                det = -det;
            }

            for (int k = i + 1; k < rows_; k++) {
                if (std::fabs(tmp(k, i)) < 1e-7) continue;
                double f = tmp(k, i) / tmp(i, i);
                for (int j = i; j < rows_; j++) {
                    tmp(k, j) -= tmp(i, j) * f;
                }
            }

            det*=tmp(i,i);
        }

        return det;
    }

    Derived InverseMatrix() const {
        if(rows_  != cols_) throw std::invalid_argument("matrix not squared");

        Derived buf(Self());
        Derived inv(rows_, cols_);
        for(int i = 0; i < rows_; i++) {
            inv(i,i) = 1;
        }

        for(int i = 0; i < rows_; i++) {
            int idx_pivot = i;
            for(int j = i; j < rows_; j++) {
                if(std::fabs(buf(j, i)) > std::fabs(buf(idx_pivot,i))) idx_pivot = j;
            }

            if(std::fabs(buf(idx_pivot,i)) < 1e-7) throw std::invalid_argument("singular matrix");

            if(idx_pivot != i) {
                std::swap_ranges(&buf(i,i), &buf(i,0) + rows_, &buf(idx_pivot, i));
                std::swap_ranges(&inv(i,0), &inv(i,0) + rows_, &inv(idx_pivot, 0));
            }

            double pivot = buf(i,i);
            for(int j = i; j < rows_; j++) {
                buf(i,j) /= pivot;
            }

            for(int j = 0; j < rows_; j++) {
                inv(i,j) /= pivot;
            }

            for(int j = 0; j < rows_; j++) {
                if(i == j || std::abs(buf(j,i)) < 1e-7) continue;
                double factor = buf(j,i);

                for(int r = i; r < rows_; r++) {
                    buf(j,r) -= buf(i,r) * factor;
                }

                for(int r = 0; r < rows_; r++) {
                    inv(j,r) -= inv(i,r) * factor;
                }
            }

        }
        return inv; 
    }

    Derived Complement() const{
        if(rows_ != cols_) throw std::invalid_argument("matrix not squared");
        if(rows_ == 1) 
        {   Derived cmpl(1,1);
            cmpl(0) = 1;
            return cmpl;
        }

        if(rows_ == 2) 
        {   Derived cmpl(2,2);
            cmpl(0) = Self()(3);
            cmpl(1) = -Self()(2);
            cmpl(2) = -Self()(1);
            cmpl(3) = Self()(0);
            return cmpl;
        }
        
        Derived minor(rows_ - 1, cols_ - 1);
        Derived cmpl(rows_,cols_);

        for(int i = 0; i < rows_ * cols_; i++) {
            int col = i % rows_;
            for(int j = 0, r = 0; j < rows_; j++) {
                if(j == i/rows_) continue;
                std::copy_n(Self().data() + (j * cols_), col,
                            minor.data() + (minor.GetCols() * r));
                std::copy_n(Self().data() + (j * cols_ + (col + 1)), cols_ - (col + 1),
                            minor.data() + (minor.GetCols() * r + col));
                r++;
            }
            
            double sing = (i / rows_ + col) % 2 ? -1.0 : 1.0;
            cmpl(i) = minor.Determinant() * sing;
        }
        return cmpl;
    }
};

template<typename T>
concept IsMatrix = std::derived_from<T, Matrix<T>>;

template <typename LhsValue, typename RhsValue>
bool operator==(const Matrix<LhsValue>& lhs, const Matrix<RhsValue>& rhs) {
    return lhs.EqMatrix(rhs);
}

template <IsMatrix LhsValue, IsMatrix RhsValue>
LhsValue operator+(LhsValue lhs, const RhsValue& rhs){   
    lhs += rhs;
    return lhs;
}

template <IsMatrix LhsValue, IsMatrix RhsValue>
LhsValue operator-(LhsValue lhs, const RhsValue& rhs){   
    lhs -= rhs;
    return lhs;
}

template <IsMatrix LhsValue, IsMatrix RhsValue>
LhsValue operator*(const LhsValue& lhs, const RhsValue& rhs){   
    if(lhs.GetCols() != rhs.GetRows()) throw std::invalid_argument("Size error");

    LhsValue buf(lhs.GetRows(), rhs.GetCols());

    for(int i = 0; i < buf.GetRows(); i++) {
        for(int k = 0; k < lhs.GetCols(); k++) {
            double tmp = lhs.Self()(i,k);
            for(int j = 0; j < buf.GetCols(); j++ ) {
                buf.Self()(i,j) += tmp * rhs.Self()(k,j);
            }
        }
    }
    return buf;
}

template<IsMatrix LhsValue>
LhsValue operator*(LhsValue lhs, double rhs) {
    lhs*=rhs;
    return lhs;
}

template<IsMatrix LhsValue>
LhsValue operator*(double lhs, LhsValue rhs) {
    rhs*=lhs;
    return rhs;
}

#endif