#include "src/cgs.hpp"

#include <Eigen/SparseCore>
#include <gtest/gtest.h>

TEST(CGS, SolvesDense5x5System) {
    using Vec = Eigen::Vector<double, 5>;
    Eigen::Matrix<double, 5, 5> a;
    a << 8, 1, -1, 0, 2,
         2, 10, 1, -1, 0,
         -1, 2, 9, 1, -2,
         1, 0, -1, 7, 1,
         0, -2, 1, 2, 8;
    Vec expected;
    expected << 1, -2, 3, 0, -1;
    Vec x0;
    x0 << -1, 1, 1, 2, 0;
    const Vec b = a * expected;

    const auto x = CGS(a, b, x0, 30, 1e-10);

    EXPECT_LE((a * x - b).norm(), 1e-10);
    EXPECT_LE((x - expected).norm(), 1e-10);
}

TEST(CGS, SolvesSparse5x5System) {
    Eigen::Matrix<double, 5, 5> coefficients;
    coefficients << 5, 1, 0, 0, 0,
                    -1, 6, 2, 0, 0,
                    0, -2, 7, 1, 0,
                    0, 0, 1, 8, -2,
                    0, 0, 0, 2, 9;
    const Eigen::SparseMatrix<double> a = coefficients.sparseView();
    Eigen::VectorXd expected(5);
    expected << 2, -1, 0, 3, -2;
    const Eigen::VectorXd b = a * expected;
    const Eigen::VectorXd x0 = Eigen::VectorXd::Zero(5);

    const auto x = CGS(a, b, x0, 30, 1e-10);

    EXPECT_LE((a * x - b).norm(), 1e-10);
    EXPECT_LE((x - expected).norm(), 1e-10);
}
