#include <gtest/gtest.h>

#include "geometry.hpp"

using namespace geometry;

TEST(BoundingBox, Overlaps) {
    BoundingBox b1{{0., 0.}, {1., 1.}};
    BoundingBox b2{{0.5, 0.5}, {1.5, 1.5}};
    BoundingBox b3{{2., 2.}, {3., 3.}};

    ASSERT_TRUE(b1.Overlaps(b2));
    ASSERT_FALSE(b1.Overlaps(b3));
    ASSERT_FALSE(b2.Overlaps(b3));
}

TEST(BoundingBox, Center) {
    BoundingBox b1{{0., 0.}, {1., 1.}};

    Point2D center{0.5, 0.5};

    ASSERT_TRUE(b1.Center() == center);
}

TEST(BoundingBox, Formatter) { ASSERT_NO_FATAL_FAILURE(std::println("{}", Shape{Line{{0., 0.}, {1., 2.}}})); }
