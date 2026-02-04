#include <gtest/gtest.h>
#include "src/util/mathUtil.hpp"

TEST(MathUtilTest, Solve2x2) {
    std::vector<double> A = {2.0, 1.0, 1.0, 3.0};
    std::vector<double> b = {8.0, 13.0};
    auto x = geom::MathUtil::solveLinearSystem(2, A, b, 1e-12);
    ASSERT_EQ(x.size(), 2);
    EXPECT_NEAR(x[0], 2.2, 1e-9);
    EXPECT_NEAR(x[1], 3.6, 1e-9);
}

TEST(MathUtilTest, Solve3x3) {
    std::vector<double> A = {
        1.0, 2.0, 3.0,
        0.0, 1.0, 4.0,
        5.0, 6.0, 0.0
    };
    std::vector<double> b = {14.0, 14.0, 17.0};
    auto x = geom::MathUtil::solveLinearSystem(3, A, b, 1e-12);
    ASSERT_EQ(x.size(), 3);
    EXPECT_NEAR(x[0], 1.0, 1e-9);
    EXPECT_NEAR(x[1], 2.0, 1e-9);
    EXPECT_NEAR(x[2], 3.0, 1e-9);
}

TEST(MathUtilTest, SingularMatrixReturnsEmpty) {
    std::vector<double> A = {1.0, 2.0, 2.0, 4.0};
    std::vector<double> b = {3.0, 6.0};
    auto x = geom::MathUtil::solveLinearSystem(2, A, b, 1e-12);
    EXPECT_EQ(x.size(), 0);
}

TEST(MathUtilTest, Determinant2x2) {
    std::vector<float> M = {2.0f, 1.0f, 1.0f, 3.0f};
    double d = geom::MathUtil::det(2, M, 1e-12);
    EXPECT_NEAR(d, 5.0, 1e-9);
}

TEST(MathUtilTest, Determinant3x3) {
    std::vector<float> M = {
        1.0f, 2.0f, 3.0f,
        0.0f, 1.0f, 4.0f,
        5.0f, 6.0f, 0.0f
    };
    double d = geom::MathUtil::det(3, M, 1e-12);
    EXPECT_NEAR(d, 1.0, 1e-9);
}

