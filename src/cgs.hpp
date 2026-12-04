#pragma once

#include <Eigen/Core>

template <typename Vec, typename Mat>
Vec CGS(const Mat& A, const Vec& b, const Vec& x_0, const std::size_t iter, double epsilon) {
    Vec x = x_0;
    Vec r = b - A * x;
    using Scalar = typename Vec::Scalar;
    Vec rt = r;
    const Vec ar = A * r;
    const Scalar first = r.dot(ar);

    if (std::abs(first) < 1e-12) {
        rt += (first < 0 ? Scalar(-1) : Scalar(1)) * ar;
    }
    Vec d = r;
    Vec u = r;

    for (std::size_t i = 0; i < iter; ++i) {
        const Vec ad = A * d;
        const auto denominator = rt.dot(ad);
        if (std::abs(denominator) < 1e-12) {
            break;
        }

        const auto alpha = rt.dot(r) / denominator;
        const Vec q = u - alpha * ad;
        x += alpha * (u + q);
        const Vec tmp_r = r;
        r -= alpha * (A * (u + q));

        if (r.norm() < epsilon) {
            return x;
        }

        const auto beta = rt.dot(r) / rt.dot(tmp_r);
        u = r + beta * q;
        d = u + beta * (q + beta * d);
    }
    return x;
}
