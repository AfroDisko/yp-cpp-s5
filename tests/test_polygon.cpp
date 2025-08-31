#include <gtest/gtest.h>

#include "geometry.hpp"

using namespace geometry;

TEST(Polygon, Ctor) {
    Polygon p({{0., 0.}, {1., 0.}, {0., 1.}});
    BoundingBox bb({0., 0.}, {1., 1.});

    ASSERT_TRUE(p.BoundBox() == bb);
}

TEST(Polygon, Formatter) { ASSERT_NO_FATAL_FAILURE(std::println("{}", Polygon{{{0., 0.}, {1., 0.}, {0.5, 1.}}})); }
