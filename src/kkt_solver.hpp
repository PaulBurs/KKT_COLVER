#pragma once

#include "cgs.hpp"
#include "support.hpp"

#include <algorithm>
#include <cstddef>
#include <stdexcept>

template <int n, typename QMat, typename CVec, typename AMat, typename BVec>
Eigen::Vector<double, n> KKT_colver(const QMat& Q, const CVec& c, const AMat& A, const BVec& b) {
    using Mat = Eigen::Matrix<double, Eigen::Dynamic, Eigen::Dynamic>;
    using Vec = Eigen::Vector<double, Eigen::Dynamic>;
    

    const Eigen::Index m = A.rows();
    const std::size_t mask_count = std::size_t{1} << m;
    const double epsilon = 1e-10;

    Mat q = Q.template cast<double>();
    q = (0.5 * q + 0.5 * q.transpose()).eval();
    const Vec linear = c.template cast<double>();
    const Mat constraints = A.template cast<double>();
    const Vec bounds = b.template cast<double>();

    for (std::size_t i = 0; i < mask_count; ++i) {
        const auto mask = make_mask(m, i);
        const auto A_I_transpose = select_columns(constraints.transpose(), mask);
        const auto b_I = select_elements(bounds, mask);
        const Eigen::Index k = b_I.size();

        Mat K = Mat::Zero(n + k, n + k);
        K.topLeftCorner(n, n) = q;
        K.topRightCorner(n, k) = A_I_transpose;
        K.bottomLeftCorner(k, n) = A_I_transpose.transpose();

        Vec r(n + k);
        r.head(n) = -linear;
        r.tail(k) = b_I;

        const Vec z0 = Vec::Zero(n + k);
        const auto iter = static_cast<std::size_t>(std::max<Eigen::Index>(20, 8 * (n + k)));
        const Vec z = CGS(K, r, z0, iter, epsilon);

        if ((K * z - r).norm() <= epsilon && is_kkt_feasible(z, mask, constraints, bounds, epsilon)) {
            const Eigen::Vector<double, n> x = z.head(n).template cast<double>();
            if (x.allFinite()) {
                return x;
            }
        }
    }
    throw std::runtime_error("No feasible KKT solution found");
}
