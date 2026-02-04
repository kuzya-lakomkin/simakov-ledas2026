#include <gtest/gtest.h>
#include "src/vector3d.hpp"

TEST(Vector3DTest, GettersAndLength) {
    geom::Vector3D v(1.0f, -2.0f, 3.5f);
    EXPECT_FLOAT_EQ(v.getX(), 1.0f);
    EXPECT_FLOAT_EQ(v.getY(), -2.0f);
    EXPECT_FLOAT_EQ(v.getZ(), 3.5f);
    EXPECT_FLOAT_EQ(v.lengthSqr(), 1.0f*1.0f + 4.0f + 3.5f*3.5f);
}

TEST(Vector3DTest, IsValid) {
    EXPECT_TRUE(geom::ZERO_VECTOR3D.isValid());
    EXPECT_FALSE(geom::INVALID_VECTOR3D.isValid());
}

TEST(Vector3DTest, AddSubtractScaleOperators) {
    geom::Vector3D v1(1.0f, 2.0f, 3.0f);
    geom::Vector3D v2(0.5f, -1.0f, 2.0f);
    auto added = v1.add(v2);
    EXPECT_FLOAT_EQ(added.getX(), 1.5f);
    EXPECT_FLOAT_EQ(added.getY(), 1.0f);
    EXPECT_FLOAT_EQ(added.getZ(), 5.0f);

    auto sub = v1.substract(v2);
    EXPECT_FLOAT_EQ(sub.getX(), 0.5f);
    EXPECT_FLOAT_EQ(sub.getY(), 3.0f);
    EXPECT_FLOAT_EQ(sub.getZ(), 1.0f);

    auto scaled = v1.scale(2.0f);
    EXPECT_FLOAT_EQ(scaled.getX(), 2.0f);
    EXPECT_FLOAT_EQ(scaled.getY(), 4.0f);
    EXPECT_FLOAT_EQ(scaled.getZ(), 6.0f);

    auto mul1 = v1 * 0.5f;
    auto mul2 = 0.5f * v1;
    EXPECT_FLOAT_EQ(mul1.getX(), 0.5f);
    EXPECT_FLOAT_EQ(mul2.getX(), 0.5f);
}

TEST(Vector3DTest, OperatorsPlusMinus) {
    geom::Vector3D a(1.0f, 2.0f, 3.0f);
    geom::Vector3D b(0.5f, 0.5f, 0.5f);
    auto c = a + b;
    auto d = a - b;
    EXPECT_FLOAT_EQ(c.getX(), 1.5f);
    EXPECT_FLOAT_EQ(d.getX(), 0.5f);
}

TEST(Vector3DTest, DistAndCollinearity) {
    geom::Vector3D p1(0.0f, 0.0f, 0.0f);
    geom::Vector3D p2(0.0f, 3.0f, 4.0f);
    EXPECT_FLOAT_EQ(p1.distSqr(p2), 3.0f*3.0f + 4.0f*4.0f);

    geom::Vector3D u(1.0f, 1.0f, 1.0f);
    geom::Vector3D v(2.0f, 2.0f, 2.0f);
    EXPECT_TRUE(u.isCollinear(v, 1e-9f));
    geom::Vector3D w(1.0f, 0.0f, 0.0f);
    EXPECT_FALSE(u.isCollinear(w, 1e-9f));
}

TEST(Vector3DTest, CrossProduct) {
    geom::Vector3D i(1.0f, 0.0f, 0.0f);
    geom::Vector3D j(0.0f, 1.0f, 0.0f);
    geom::Vector3D k = i.cross(j);
    EXPECT_FLOAT_EQ(k.getX(), 0.0f);
    EXPECT_FLOAT_EQ(k.getY(), 0.0f);
    EXPECT_FLOAT_EQ(k.getZ(), 1.0f);
}
