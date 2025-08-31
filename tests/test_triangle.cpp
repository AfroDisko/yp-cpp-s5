#include <gtest/gtest.h>

#include "geometry.hpp"

using namespace geometry;

TEST(Triangle, Area) {
    Triangle t({0., 0.}, {1., 0.}, {0., 1.});

    ASSERT_DOUBLE_EQ(t.Area(), 0.5);
}

TEST(Triangle, Height) {
    Triangle t({0., 0.}, {1., 0.}, {0., 1.});

    ASSERT_DOUBLE_EQ(t.Height(), 1.);
}

TEST(Triangle, BoundBox) {
    Triangle t({0., 0.}, {1., 0.}, {0., 1.});
    BoundingBox bb(0., 0., 1., 1.);

    ASSERT_TRUE(t.BoundBox() == bb);
}

TEST(Triangle, Formatter) { ASSERT_NO_FATAL_FAILURE(std::println("{}", Triangle{{0., 0.}, {1., 0.}, {0.5, 1.}})); }
