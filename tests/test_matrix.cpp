#include <gtest/gtest.h>
#include "vector_matrix.h"
#include "raw_matrix.h"

TEST(BaseMatrix, EqMatrix) {
    RawMatrix a(2, 2);
    a(0,0) = 1; a(1,0) = 3;
    a(0,1) = 2; a(1,1) = 4;
    RawMatrix b(2, 2);
    b(0,0) = 1; b(1,0) = 3;
    b(0,1) = 2; b(1,1) = 4;

    VectorMatrix v_a(2, 2);
    v_a(0,0) = 1; v_a(1,0) = 3;
    v_a(0,1) = 2; v_a(1,1) = 4;
    VectorMatrix v_b(2, 2);
    v_b(0,0) = 1; v_b(1,0) = 3;
    v_b(0,1) = 2; v_b(1,1) = 4;


    EXPECT_EQ(a.EqMatrix(b), true);
    EXPECT_EQ(v_a.EqMatrix(v_b), true);
    EXPECT_EQ(v_a.EqMatrix(b), true);
}

TEST(BaseMatrix, Set_Resize) {
    RawMatrix a(2, 2);
    a(0,0) = 1; a(1,0) = 3;
    a(0,1) = 2; a(1,1) = 4;

    a.SetRows(3);
    a.SetCols(3);
    a(2,0) = 5;
    a(2,2) = 6;

    EXPECT_DOUBLE_EQ(a(2,0), 5);
    EXPECT_DOUBLE_EQ(a(2,2), 6);
}

TEST(BaseMatrix, Sum_Sub) {
        RawMatrix a(2, 2);
    a(0,0) = 1; a(1,0) = 3;
    a(0,1) = 2; a(1,1) = 4;
    RawMatrix b(2, 2);
    b(0,0) = 1; b(1,0) = 3;
    b(0,1) = 2; b(1,1) = 4;

    VectorMatrix v_a(2, 2);
    v_a(0,0) = 1; v_a(1,0) = 3;
    v_a(0,1) = 2; v_a(1,1) = 4;
    VectorMatrix v_b(2, 2);
    v_b(0,0) = 1; v_b(1,0) = 3;
    v_b(0,1) = 2; v_b(1,1) = 4;

    a.SumMatrix(b);
    v_a.SumMatrix(v_b);
    v_b.SumMatrix(b);

    EXPECT_DOUBLE_EQ(a(3), 8);
    EXPECT_DOUBLE_EQ(v_a(1), 4);
    EXPECT_DOUBLE_EQ(v_b(2), 6);

    a.SubMatrix(b);
    v_a.SubMatrix(v_b);
    v_b.SubMatrix(b);
    
    EXPECT_DOUBLE_EQ(a(3), 4);
    EXPECT_DOUBLE_EQ(v_a(1), 0);
    EXPECT_DOUBLE_EQ(v_b(2), 3);
}

TEST(BaseMatrix, MulNum) {
    RawMatrix b(2, 2);
    b(0,0) = 1; b(1,0) = 3;
    b(0,1) = 2; b(1,1) = 4;

    VectorMatrix v_b(2, 2);
    v_b(0,0) = 1; v_b(1,0) = 3;
    v_b(0,1) = 2; v_b(1,1) = 4;

    double num = 3;

    b.MulNumber(num);
    v_b.MulNumber(num);

    EXPECT_DOUBLE_EQ(b(3), 12);
    EXPECT_DOUBLE_EQ(v_b(2), 9);
}

TEST(BaseMatrix, MulMatrix) {
    RawMatrix b(2, 2);
    b(0,0) = 1; b(1,0) = 3;
    b(0,1) = 2; b(1,1) = 4;

    VectorMatrix v_b(2, 2);
    v_b(0,0) = 1; v_b(1,0) = 3;
    v_b(0,1) = 2; v_b(1,1) = 4;

    b.MulMatrix(v_b);

    EXPECT_DOUBLE_EQ(b(2), 15);
}

TEST(BaseMatrix, OperatorsInsane) {
    RawMatrix b(2, 2);
    b(0,0) = 1; b(1,0) = 3;
    b(0,1) = 2; b(1,1) = 4;

    VectorMatrix v_b(2, 2);
    v_b(0,0) = 1; v_b(1,0) = 3;
    v_b(0,1) = 2; v_b(1,1) = 4;
    
    b+= v_b;
    EXPECT_DOUBLE_EQ(b(2), 6);
    b-= v_b;
    EXPECT_DOUBLE_EQ(b(2), 3);
    v_b*=b;
    EXPECT_DOUBLE_EQ(v_b(2), 15);
    b*=(double)2;
    EXPECT_DOUBLE_EQ(b(2), 6);
}

TEST(BaseMatrix, Transponse) {
    RawMatrix b(2, 2);
    b(0,0) = 1; b(1,0) = 3;
    b(0,1) = 2; b(1,1) = 4;

    VectorMatrix v_b(2, 2);
    v_b(0,0) = 1; v_b(1,0) = 3;
    v_b(0,1) = 2; v_b(1,1) = 4;

    RawMatrix b_t = b.Transponse();
    v_b.TransponseSq();

    EXPECT_DOUBLE_EQ(b_t(1), 3);
    EXPECT_DOUBLE_EQ(v_b(1), 3);
}

TEST(BaseMatrix, Determinant){
    RawMatrix b(2, 2);
    b(0,0) = 1; b(1,0) = 3;
    b(0,1) = 2; b(1,1) = 4;

    double det = b.Determinant();

    EXPECT_DOUBLE_EQ(det, -2);
}

TEST(BaseMatrix, Inverse) {
    RawMatrix b(2, 2);
    b(0,0) = 1; b(1,0) = 3;
    b(0,1) = 2; b(1,1) = 4;

    RawMatrix i_b = b.InverseMatrix();
    RawMatrix a = b * i_b;
    EXPECT_DOUBLE_EQ(a(0), 1);
    EXPECT_DOUBLE_EQ(i_b(0), -2);
}

TEST(BaseMatrix, Complement) {
    RawMatrix b(2, 2);
    b(0,0) = 1; b(1,0) = 3;
    b(0,1) = 2; b(1,1) = 4;

    VectorMatrix a(3, 3);
    a(0,0) = 1; a(1,0) = 0; a(2,0) = 5;
    a(0,1) = 2; a(1,1) = 4; a(2,1) = 2;
    a(0,2) = 3; a(1,2) = 2; a(2,2) = 1;

    RawMatrix c_b = b.Complement();
    VectorMatrix c_a = a.Complement();
    EXPECT_DOUBLE_EQ(c_b(0), 4);
    EXPECT_DOUBLE_EQ(c_a(4), -14);
}

TEST(RawMatrixGroup, Skobki) {
    RawMatrix matrix(2,2);
    matrix(0,0) = 1.0;

    EXPECT_DOUBLE_EQ(matrix(0, 0), 1.0);
}

TEST(RawMatrixGroup, Ravno) {
    RawMatrix matrixA(2,2);
    matrixA(0,0) = 1.0;
    RawMatrix matrixB(2,2);
    matrixB = matrixA;

    EXPECT_DOUBLE_EQ(matrixB(0, 0), 1.0);
}

TEST(RawMatrixGroup, Copy) {
    RawMatrix matrixA(2,2);
    matrixA(0,0) = 1.0;
    RawMatrix matrixB(matrixA);

    EXPECT_DOUBLE_EQ(matrixB(0, 0), 1.0);
}

TEST(VectorMatrixGroup, Skobki) {
    VectorMatrix matrix(2,2);
    matrix(0,0) = 1.0;

    EXPECT_DOUBLE_EQ(matrix(0, 0), 1.0);
}

TEST(VecMatrixGroup, Swap) {
    VectorMatrix matrixA(2,2);
    matrixA(0,0) = 1.0;
    VectorMatrix matrixB = matrixA;

    EXPECT_DOUBLE_EQ(matrixB(0, 0), 1.0);
}

TEST(VectorMatrixGroup, Gets) {
    VectorMatrix matrix(2,2);
    matrix(0,0) = 1.0;

    EXPECT_DOUBLE_EQ(matrix.GetCols(), 2);
    EXPECT_DOUBLE_EQ(matrix.GetRows(), 2);
}

TEST(Func, bool_ravno) {
    RawMatrix a(2, 2);
    a(0,0) = 1; a(1,0) = 3;
    a(0,1) = 2; a(1,1) = 4;

    VectorMatrix v_b(2, 2);
    v_b(0,0) = 1; v_b(1,0) = 3;
    v_b(0,1) = 2; v_b(1,1) = 4;

    EXPECT_EQ(a == v_b, true);
}

TEST(Operators, plus) {
    RawMatrix a(2, 2);
    a(0,0) = 1; a(1,0) = 3;
    a(0,1) = 2; a(1,1) = 4;

    VectorMatrix v_b(2, 2);
    v_b(0,0) = 1; v_b(1,0) = 3;
    v_b(0,1) = 2; v_b(1,1) = 4;

    RawMatrix b = a + v_b;
    VectorMatrix v_a = v_b + b;

    EXPECT_DOUBLE_EQ(b(2), 6);
    EXPECT_DOUBLE_EQ(v_a(1), 6);
}

TEST(Operators, minus) {
    RawMatrix a(2, 2);
    a(0,0) = 1; a(1,0) = 3;
    a(0,1) = 2; a(1,1) = 4;

    VectorMatrix v_b(2, 2);
    v_b(0,0) = 1; v_b(1,0) = 3;
    v_b(0,1) = 2; v_b(1,1) = 4;

    RawMatrix b = a - v_b;
    VectorMatrix v_a = v_b - b;

    EXPECT_DOUBLE_EQ(b(2), 0);
    EXPECT_DOUBLE_EQ(v_a(1), 2);
}

TEST(Operators, mul) {
    RawMatrix a(2, 2);
    a(0,0) = 1; a(1,0) = 3;
    a(0,1) = 2; a(1,1) = 4;

    VectorMatrix v_b(2, 2);
    v_b(0,0) = 1; v_b(1,0) = 3;
    v_b(0,1) = 2; v_b(1,1) = 4;

    double num = 4;

    RawMatrix b = a * v_b;
    VectorMatrix v_a = v_b * b;
    VectorMatrix a_b = v_b * num;

    EXPECT_DOUBLE_EQ(b(2), 15);
    EXPECT_DOUBLE_EQ(v_a(1), 54);
    EXPECT_DOUBLE_EQ(a_b(3), 16);
}
// ==================== Краевые случаи и полные проверки ====================

TEST(EdgeCases, EqMatrixFalseAndTolerance) {
    RawMatrix a(2, 2);
    a(0, 0) = 1.0; a(0, 1) = 2.0;
    a(1, 0) = 3.0; a(1, 1) = 4.0;

    RawMatrix diff_val = a;
    diff_val(1, 1) = 4.001;
    EXPECT_FALSE(a.EqMatrix(diff_val));

    RawMatrix diff_size(2, 3);
    EXPECT_FALSE(a.EqMatrix(diff_size));

    // Проверка на точность сравнения double (обычно eps ~ 1e-7)
    VectorMatrix almost_same(2, 2);
    almost_same(0, 0) = 1.0 + 1e-9; almost_same(0, 1) = 2.0;
    almost_same(1, 0) = 3.0;        almost_same(1, 1) = 4.0 - 1e-9;
    EXPECT_TRUE(a.EqMatrix(almost_same));
}

TEST(EdgeCases, Matrix1x1) {
    RawMatrix r(1, 1);
    r(0, 0) = 5.0;

    VectorMatrix v(1, 1);
    v(0, 0) = 5.0;

    EXPECT_DOUBLE_EQ(r.Determinant(), 5.0);
    EXPECT_DOUBLE_EQ(v.Determinant(), 5.0);

    RawMatrix r_comp = r.Complement();
    VectorMatrix v_comp = v.Complement();
    EXPECT_DOUBLE_EQ(r_comp(0, 0), 1.0);
    EXPECT_DOUBLE_EQ(v_comp(0, 0), 1.0);

    RawMatrix r_inv = r.InverseMatrix();
    VectorMatrix v_inv = v.InverseMatrix();
    EXPECT_NEAR(r_inv(0, 0), 0.2, 1e-7);
    EXPECT_NEAR(v_inv(0, 0), 0.2, 1e-7);

    RawMatrix r_t = r.Transponse();
    EXPECT_DOUBLE_EQ(r_t(0, 0), 5.0);
}

TEST(EdgeCases, Complement2x2AllElements) {
    // Проверяет размер 2x2 и ВСЕ знаки (d, -c; -b, a)
    RawMatrix m(2, 2);
    m(0, 0) = 1; m(0, 1) = 2;
    m(1, 0) = 3; m(1, 1) = 4;

    RawMatrix c_r = m.Complement();
    EXPECT_DOUBLE_EQ(c_r(0, 0),  4.0);
    EXPECT_DOUBLE_EQ(c_r(0, 1), -3.0);
    EXPECT_DOUBLE_EQ(c_r(1, 0), -2.0);
    EXPECT_DOUBLE_EQ(c_r(1, 1),  1.0);

    VectorMatrix vm(2, 2);
    vm(0, 0) = 1; vm(0, 1) = 2;
    vm(1, 0) = 3; vm(1, 1) = 4;

    VectorMatrix c_v = vm.Complement();
    EXPECT_TRUE(c_r.EqMatrix(c_v));
}

TEST(EdgeCases, Matrix3x3FullCheck) {
    // Та же матрица 3x3, что и в BaseMatrix.Complement, но проверяем все 9 элементов
    VectorMatrix a(3, 3);
    a(0, 0) = 1; a(0, 1) = 2; a(0, 2) = 3;
    a(1, 0) = 0; a(1, 1) = 4; a(1, 2) = 2;
    a(2, 0) = 5; a(2, 1) = 2; a(2, 2) = 1;

    EXPECT_NEAR(a.Determinant(), -40.0, 1e-7);

    VectorMatrix c = a.Complement();
    EXPECT_NEAR(c(0, 0),   0.0, 1e-7);
    EXPECT_NEAR(c(0, 1),  10.0, 1e-7);
    EXPECT_NEAR(c(0, 2), -20.0, 1e-7);
    EXPECT_NEAR(c(1, 0),   4.0, 1e-7);
    EXPECT_NEAR(c(1, 1), -14.0, 1e-7);
    EXPECT_NEAR(c(1, 2),   8.0, 1e-7);
    EXPECT_NEAR(c(2, 0),  -8.0, 1e-7);
    EXPECT_NEAR(c(2, 1),  -2.0, 1e-7);
    EXPECT_NEAR(c(2, 2),   4.0, 1e-7);

    // Проверка A * A^-1 == E
    VectorMatrix inv = a.InverseMatrix();
    VectorMatrix id = a * inv;
    for (int i = 0; i < 3; ++i) {
        for (int j = 0; j < 3; ++j) {
            EXPECT_NEAR(id(i, j), (i == j) ? 1.0 : 0.0, 1e-7);
        }
    }
}

TEST(EdgeCases, DeterminantNeedsRowSwap) {
    // На главной диагонали есть нули — тест на выбор пивота и смену знака det
    RawMatrix p(3, 3);
    p(0, 0) = 0; p(0, 1) = 2; p(0, 2) = 1;
    p(1, 0) = 1; p(1, 1) = 0; p(1, 2) = 3;
    p(2, 0) = 4; p(2, 1) = 5; p(2, 2) = 6;

    EXPECT_NEAR(p.Determinant(), 17.0, 1e-7);
}

TEST(EdgeCases, Matrix4x4EvenSizeCheckerboard) {
    // Чётный размер 4x4: ловит ошибки в шахматном порядке знаков и stride минора
    RawMatrix a(4, 4);
    a(0, 0) = 1; a(0, 1) = 0; a(0, 2) = 2; a(0, 3) = -1;
    a(1, 0) = 3; a(1, 1) = 0; a(1, 2) = 0; a(1, 3) =  5;
    a(2, 0) = 2; a(2, 1) = 1; a(2, 2) = 4; a(2, 3) = -3;
    a(3, 0) = 1; a(3, 1) = 0; a(3, 2) = 5; a(3, 3) =  0;

    EXPECT_NEAR(a.Determinant(), 30.0, 1e-7);

    RawMatrix c = a.Complement();
    RawMatrix expected_c(4, 4);
    expected_c(0, 0) =  25; expected_c(0, 1) = -75; expected_c(0, 2) = -5; expected_c(0, 3) = -15;
    expected_c(1, 0) =   5; expected_c(1, 1) =   3; expected_c(1, 2) = -1; expected_c(1, 3) =   3;
    expected_c(2, 0) =   0; expected_c(2, 1) =  30; expected_c(2, 2) =  0; expected_c(2, 3) =   0;
    expected_c(3, 0) = -10; expected_c(3, 1) =   6; expected_c(3, 2) =  8; expected_c(3, 3) =   6;

    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            EXPECT_NEAR(c(i, j), expected_c(i, j), 1e-7);
        }
    }

    RawMatrix inv = a.InverseMatrix();
    RawMatrix id = a * inv;
    for (int i = 0; i < 4; ++i) {
        for (int j = 0; j < 4; ++j) {
            EXPECT_NEAR(id(i, j), (i == j) ? 1.0 : 0.0, 1e-7);
        }
    }
}

TEST(EdgeCases, SingularAndZeroMatrix) {
    // Вырожденная матрица: строки линейно зависимы
    RawMatrix s(3, 3);
    s(0, 0) = 1; s(0, 1) = 2; s(0, 2) = 3;
    s(1, 0) = 4; s(1, 1) = 5; s(1, 2) = 6;
    s(2, 0) = 7; s(2, 1) = 8; s(2, 2) = 9;

    EXPECT_NEAR(s.Determinant(), 0.0, 1e-7);
    EXPECT_THROW(s.InverseMatrix(), std::exception);

    // Нулевая матрица
    VectorMatrix z(3, 3);
    EXPECT_NEAR(z.Determinant(), 0.0, 1e-7);
    EXPECT_THROW(z.InverseMatrix(), std::exception);
}

TEST(EdgeCases, NonSquareMultiplyAndTranspose) {
    // 2x3 * 3x2 -> 2x2
    RawMatrix a(2, 3);
    a(0, 0) = 1; a(0, 1) = 2; a(0, 2) = 3;
    a(1, 0) = 4; a(1, 1) = 5; a(1, 2) = 6;

    VectorMatrix b(3, 2);
    b(0, 0) = 7;  b(0, 1) = 8;
    b(1, 0) = 9;  b(1, 1) = 10;
    b(2, 0) = 11; b(2, 1) = 12;

    RawMatrix res = a * b;
    EXPECT_EQ(res.GetRows(), 2);
    EXPECT_EQ(res.GetCols(), 2);
    EXPECT_DOUBLE_EQ(res(0, 0), 58.0);
    EXPECT_DOUBLE_EQ(res(0, 1), 64.0);
    EXPECT_DOUBLE_EQ(res(1, 0), 139.0);
    EXPECT_DOUBLE_EQ(res(1, 1), 154.0);

    // Транспонирование 2x3 -> 3x2
    RawMatrix at = a.Transponse();
    EXPECT_EQ(at.GetRows(), 3);
    EXPECT_EQ(at.GetCols(), 2);
    EXPECT_DOUBLE_EQ(at(0, 1), 4.0);
    EXPECT_DOUBLE_EQ(at(2, 0), 3.0);
    EXPECT_DOUBLE_EQ(at(2, 1), 6.0);

    // Ошибки для неквадратной матрицы
    EXPECT_THROW(a.Determinant(), std::invalid_argument);
    EXPECT_THROW(a.Complement(), std::invalid_argument);
    EXPECT_THROW(a.InverseMatrix(), std::exception);
}

TEST(EdgeCases, DimensionMismatchThrows) {
    RawMatrix a(2, 2);
    VectorMatrix b(2, 3);

    EXPECT_THROW(a.SumMatrix(b), std::exception);
    EXPECT_THROW(a.SubMatrix(b), std::exception);
    EXPECT_THROW(b.MulMatrix(a), std::exception); // 2x3 * 2x2 нельзя
}

TEST(EdgeCases, ResizeShrinkAndGrow) {
    VectorMatrix m(3, 3);
    m(0, 0) = 1; m(0, 1) = 2; m(0, 2) = 3;
    m(1, 0) = 4; m(1, 1) = 5; m(1, 2) = 6;
    m(2, 0) = 7; m(2, 1) = 8; m(2, 2) = 9;

    // Уменьшаем: должны сохраниться старые значения
    m.SetRows(2);
    m.SetCols(2);
    EXPECT_EQ(m.GetRows(), 2);
    EXPECT_EQ(m.GetCols(), 2);
    EXPECT_DOUBLE_EQ(m(0, 0), 1.0);
    EXPECT_DOUBLE_EQ(m(0, 1), 2.0);
    EXPECT_DOUBLE_EQ(m(1, 0), 4.0);
    EXPECT_DOUBLE_EQ(m(1, 1), 5.0);

    // Увеличиваем обратно: старые сохранены, новые = 0
    m.SetRows(3);
    m.SetCols(3);
    EXPECT_DOUBLE_EQ(m(1, 1), 5.0);
    EXPECT_DOUBLE_EQ(m(2, 2), 0.0);
}