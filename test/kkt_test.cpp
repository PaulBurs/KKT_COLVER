#include "../src/kkt_solver.hpp"

#include <gtest/gtest.h>
#include <array>

TEST(KKTSolver, MatchesAnalyticControlExample) {
    const Eigen::Matrix2d Q = 2 * Eigen::Matrix2d::Identity();
    Eigen::Matrix<double, 3, 2> A;
    A << -1, 0,
          0, -1,
          1, 1;
    const Eigen::Vector3d b(0, 0, 2);

    struct Case {
        double a;
        Eigen::Vector2d x;
        double f;
    };
    const std::array<Case, 4> cases{{
        {-1.0, Eigen::Vector2d(0, 1), 1.0},
        {0.5, Eigen::Vector2d(0.5, 1), 0.0},
        {2.0, Eigen::Vector2d(1.5, 0.5), 0.5},
        {4.0, Eigen::Vector2d(2, 0), 5.0},
    }};
    constexpr double tolerance = 1e-10;

    for (const auto& expected : cases) {
        SCOPED_TRACE(::testing::Message() << "a = " << expected.a);
        const Eigen::Vector2d c(-2 * expected.a, -2);
        const Eigen::Vector2d x = KKT_colver<2>(Q, c, A, b);
        const double f = (x - Eigen::Vector2d(expected.a, 1)).squaredNorm();

        EXPECT_NEAR(x[0], expected.x[0], tolerance);
        EXPECT_NEAR(x[1], expected.x[1], tolerance);
        EXPECT_NEAR(f, expected.f, tolerance);
    }
}
