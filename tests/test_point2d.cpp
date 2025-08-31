#include <gtest/gtest.h>
#include <print>

#include "geometry.hpp"

using namespace geometry;

TEST(Point2D, DefaultCtor) {
    Point2D point;

    ASSERT_DOUBLE_EQ(point.x, 0.);
    ASSERT_DOUBLE_EQ(point.y, 0.);
}

TEST(Point2D, Ctor) {
    Point2D point(1., 2.);

    ASSERT_DOUBLE_EQ(point.x, 1.);
    ASSERT_DOUBLE_EQ(point.y, 2.);
}

TEST(Point2D, Closeness) {
    Point2D p1(0., 0.);
    Point2D p2(0., 0.5 * cmp::looseness<double>);
    Point2D p3(0., 2. * cmp::looseness<double>);

    ASSERT_TRUE(p1 == p2);
    ASSERT_TRUE(p1 != p3);
}

TEST(Point2D, operatorLess) {
    Point2D p1(0., 0.);
    Point2D p2(0., -1.);

    ASSERT_TRUE(p2 < p1);
}

TEST(Point2D, operatorPlus) {
    Point2D p1(0., 0.);
    Point2D p2(0., -1.);

    Point2D res = p1 + p2;

    ASSERT_DOUBLE_EQ(res.x, 0.);
    ASSERT_DOUBLE_EQ(res.y, -1.);
}

TEST(Point2D, Length) {
    Point2D p(3., 4.);

    ASSERT_DOUBLE_EQ(p.Length(), 5.);
}

TEST(Point2D, Formatter) { ASSERT_NO_FATAL_FAILURE(std::println("{}", Point2D{1., 2.})); }

TEST(Point2D, VectorFormatter) {
    ASSERT_NO_FATAL_FAILURE(std::println("{}", std::vector<Point2D>{{1., 2.}, {1., 2.}}));
}
