#pragma once

#include <Eigen/Core>
#include <algorithm>
#include <cmath>
#include <cstddef>
#include <vector>

template <typename Derived, typename Mask>
Eigen::Matrix<typename Derived::Scalar, Derived::RowsAtCompileTime, Eigen::Dynamic>
select_columns(const Eigen::MatrixBase<Derived>& a, const Mask& mask) {
    std::vector<Eigen::Index> columns;
    for (Eigen::Index column = 0; column < a.cols(); ++column) {
        const auto bit = mask[column];
        if (bit == 1) {
            columns.push_back(column);
        }
    }
    return a(Eigen::seqN(0, a.rows()), columns);
}

template <typename Derived, typename Mask>
Eigen::Vector<typename Derived::Scalar, Eigen::Dynamic>
select_elements(const Eigen::MatrixBase<Derived>& b, const Mask& mask) {
    std::vector<Eigen::Index> elements;
    for (Eigen::Index index = 0; index < b.size(); ++index) {
        const auto bit = mask[index];
        if (bit == 1) {
            elements.push_back(index);
        }
    }
    return b(elements);
}

inline std::vector<int> make_mask(const std::size_t n, std::size_t i) {
    std::vector<int> mask(n);
    for (std::size_t index = n; index > 0; --index) {
        mask[index - 1] = static_cast<int>(i & 1);
        i >>= 1;
    }
    return mask;
}

template <typename Vec, typename Mask, typename Mat, typename BVec>
bool is_kkt_feasible(const Vec& z, const Mask& mask, const Mat& A, const BVec& b,
                     typename Vec::Scalar epsilon) {
    using Scalar = typename Vec::Scalar;
    const Eigen::Index n = A.cols();
    const auto lambda = z.tail(z.size() - n);
    if (!z.allFinite() || (lambda.array() < -epsilon).any()) {
        return false;
    }

    const Eigen::Vector<Scalar, Eigen::Dynamic> Ax = A * z.head(n);
    for (Eigen::Index row = 0; row < A.rows(); ++row) {
        const Scalar residual = Ax[row] - b[row];
        const Scalar tolerance = epsilon * std::max({Scalar(1), std::abs(Ax[row]), std::abs(b[row])});
        if (!std::isfinite(residual) || residual > tolerance
            || (mask[row] == 1 && residual < -tolerance)) {
            return false;
        }
    }
    return true;
}
