#include "src/kkt_solver.hpp"

#include <Eigen/QR>
#include <array>
#include <cmath>
#include <iomanip>
#include <iostream>
#include <sstream>
#include <vector>

int main() {
    const Eigen::Matrix2d Q = 2 * Eigen::Matrix2d::Identity();
    Eigen::Matrix<double, 3, 2> A;
    A << -1, 0,
          0, -1,
          1, 1;
    const Eigen::Vector3d b(0, 0, 2);
    const std::array<double, 4> parameters{-1, 0.5, 2, 4};
    const std::array<const char*, 3> names{"x1 = 0", "x2 = 0", "x1 + x2 = 2"};
    constexpr double tolerance = 1e-10;
    constexpr double step = 0.5;
    constexpr int steps = 4;
    std::array<std::array<char, steps + 1>, steps + 1> plot{};

    const auto clean_zero = [](double value) {
        return std::abs(value) < tolerance ? 0.0 : value;
    };

    std::ostringstream out;
    out << "\nКонтрольный пример ККТ\n"
        << "Порядок множителей λ = (x1 ≥ 0, x2 ≥ 0, x1 + x2 ≤ 2)\n"
        << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < parameters.size(); ++i) {
        const double a = parameters[i];
        const Eigen::Vector2d c(-2 * a, -2);
        const Eigen::Vector2d x = KKT_colver<2>(Q, c, A, b);
        const double f = (x - Eigen::Vector2d(a, 1)).squaredNorm();

        const Eigen::Vector3d slack = b - A * x;
        std::vector<int> active(A.rows());
        for (Eigen::Index row = 0; row < A.rows(); ++row) {
            active[row] = std::abs(slack[row]) <= tolerance;
        }

        Eigen::Vector3d lambda = Eigen::Vector3d::Zero();
        const auto A_I_transpose = select_columns(A.transpose(), active);
        if (A_I_transpose.cols() > 0) {
            const Eigen::VectorXd lambda_I =
                A_I_transpose.colPivHouseholderQr().solve(-(Q * x + c));
            for (Eigen::Index row = 0, j = 0; row < A.rows(); ++row) {
                if (active[row]) {
                    lambda[row] = lambda_I[j++];
                }
            }
        }

        const char label = static_cast<char>('A' + i);
        out << label << "  a = " << a
            << "  x* = (" << clean_zero(x[0]) << ", " << clean_zero(x[1]) << ')'
            << "  f(x*) = " << f << "  активные = {";
        const char* separator = "";
        for (Eigen::Index row = 0; row < A.rows(); ++row) {
            if (active[row]) {
                out << separator << names[row];
                separator = ", ";
            }
        }
        out << "}  λ = (" << clean_zero(lambda[0]) << ", " << clean_zero(lambda[1])
            << ", " << clean_zero(lambda[2]) << ")\n";

        const long col = std::lround(x[0] / step);
        const long row = std::lround(x[1] / step);
        if (row >= 0 && col >= 0 && row + col <= steps) {
            plot[row][col] = label;
        }
    }

    std::cout << out.str() << '\n';
}
