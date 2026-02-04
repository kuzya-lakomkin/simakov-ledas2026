#include <gtest/gtest.h>
#include "src/segment3d.hpp"
#include "src/vector3d.hpp"

TEST(Segment3DTest, Intersection) {
    geom::Vector3D a_start(0.0f, 0.0f, 0.0f);
    geom::Vector3D a_end(1.0f, 0.0f, 0.0f);
    geom::Segment3D segA(a_start, a_end);

    geom::Vector3D b_start(0.5f, -1.0f, 0.0f);
    geom::Vector3D b_end(0.5f,  1.0f, 0.0f);
    geom::Segment3D segB(b_start, b_end);

    geom::Vector3D inter = segA.intersect(segB);
    ASSERT_TRUE(inter.isValid());
    EXPECT_NEAR(inter.getX(), 0.5, 1e-6);
    EXPECT_NEAR(inter.getY(), 0.0, 1e-6);
    EXPECT_NEAR(inter.getZ(), 0.0, 1e-6);
}

TEST(Segment3DTest, NonCollinearParallelNoIntersection) {
    geom::Segment3D a({0,0,0},{1,0,0});
    geom::Segment3D b({0,1,0},{1,1,0});
    auto inter = a.intersect(b);
    EXPECT_FALSE(inter.isValid());
}

TEST(Segment3DTest, CollinearOverlapping) {
    geom::Segment3D a({0,0,0},{2,0,0});
    geom::Segment3D b({1,0,0},{3,0,0});
    auto inter = a.intersect(b);
    ASSERT_TRUE(inter.isValid());
    EXPECT_NEAR(inter.getX(), 1.0, 1e-6);
}

TEST(Segment3DTest, CollinearTouchAtEndpoint) {
    geom::Segment3D a({0,0,0},{1,0,0});
    geom::Segment3D b({1,0,0},{2,0,0});
    auto inter = a.intersect(b);
    ASSERT_TRUE(inter.isValid());
    EXPECT_NEAR(inter.getX(), 1.0, 1e-6);
}

TEST(Segment3DTest, CollinearNonOverlapping) {
    geom::Segment3D a({0,0,0},{1,0,0});
    geom::Segment3D b({2,0,0},{3,0,0});
    auto inter = a.intersect(b);
    EXPECT_FALSE(inter.isValid());
}

TEST(Segment3DTest, DegeneratePointOnSegment) {
    geom::Segment3D a({0,0,0},{1,0,0});
    geom::Segment3D b({0.5f,0,0},{0.5f,0,0});
    auto inter = a.intersect(b);
    ASSERT_TRUE(inter.isValid());
    EXPECT_NEAR(inter.getX(), 0.5, 1e-6);
}

TEST(Segment3DTest, DegeneratePointNotOnSegment) {
    geom::Segment3D a({0,0,0},{1,0,0});
    geom::Segment3D b({2.0f,0,0},{2.0f,0,0});
    auto inter = a.intersect(b);
    EXPECT_FALSE(inter.isValid());
}

TEST(Segment3DTest, BothDegenerateSamePoint) {
    geom::Segment3D a({1.0f,2.0f,3.0f},{1.0f,2.0f,3.0f});
    geom::Segment3D b({1.0f,2.0f,3.0f},{1.0f,2.0f,3.0f});
    auto inter = a.intersect(b);
    ASSERT_TRUE(inter.isValid());
    EXPECT_NEAR(inter.getX(), 1.0, 1e-6);
    EXPECT_NEAR(inter.getY(), 2.0, 1e-6);
    EXPECT_NEAR(inter.getZ(), 3.0, 1e-6);
}

TEST(Segment3DTest, SkewSegmentsNoIntersection) {
    geom::Segment3D a({0,0,0},{1,0,0});
    geom::Segment3D b({0,0,1},{0,1,1});
    auto inter = a.intersect(b);
    EXPECT_FALSE(inter.isValid());
}

TEST(Segment3DTest, Interior3DIntersection) {
    geom::Segment3D a({0,0,0},{1,1,1});
    geom::Segment3D b({0,1,0},{1,0,1});
    auto inter = a.intersect(b, 1e-12);
    ASSERT_TRUE(inter.isValid());
    EXPECT_NEAR(inter.getX(), 0.5, 1e-9);
    EXPECT_NEAR(inter.getY(), 0.5, 1e-9);
    EXPECT_NEAR(inter.getZ(), 0.5, 1e-9);
}

TEST(Segment3DTest, NearMissRespectsEps) {
    double offset = 1e-5;
    geom::Segment3D a({0,0,0},{1,0,0});
    geom::Segment3D b({0.5f,static_cast<float>(offset),0},{0.5f,1.0f,0});
    auto inter = a.intersect(b, 1e-6);
    EXPECT_FALSE(inter.isValid());
}
