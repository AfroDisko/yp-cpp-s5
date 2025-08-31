#include <gtest/gtest.h>

#include "geometry.hpp"
#include "queries.hpp"

using namespace geometry;
using namespace geometry::queries;

TEST(Queries, DistanceToPoint) {
    Point2D point{0., 0.};
    Shape shape = {Circle{{
                              1.,
                              0,
                          },
                          0.001}};

    ASSERT_DOUBLE_EQ(DistanceToPoint(shape, point), 1.);
}
