#include <gtest/gtest.h>

#include "geometry.hpp"

using namespace geometry;

TEST(Line, BoundBox) {
    Line l({1., 1.}, {0., 0.});
    BoundingBox bb{0., 0., 1., 1.};

    ASSERT_TRUE(l.BoundBox() == bb);
}

TEST(Line, Formatter) { ASSERT_NO_FATAL_FAILURE(std::println("{}", Line({0., 0.}, {1., 2.}))); }
