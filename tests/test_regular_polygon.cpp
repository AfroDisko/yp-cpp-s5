#include <gtest/gtest.h>

#include "geometry.hpp"

using namespace geometry;

TEST(RegularPolygon, Height) {
    RegularPolygon p1({0., 0.}, 1., 3);
    RegularPolygon p2({0., 0.}, 1., 4);
    RegularPolygon p3({0., 0.}, 1., 100);

    ASSERT_DOUBLE_EQ(p1.Height(), 3. / 2);
    ASSERT_DOUBLE_EQ(p2.Height(), 2.);
    ASSERT_DOUBLE_EQ(p3.Height(), 2.);
}

TEST(RegularPolygon, Formatter) { ASSERT_NO_FATAL_FAILURE(std::println("{}", RegularPolygon{{0., 0.}, 1., 10})); }
