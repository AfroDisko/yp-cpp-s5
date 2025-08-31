#include <gtest/gtest.h>
#include <print>
#include <vector>

#include "triangulation.hpp"

using namespace geometry;
using namespace geometry::triangulation;

TEST(Triangulation, DelaunayTriangulation) {
    std::vector<Point2D> points = {{0., 0.}, {0., 1.}, {1., 0.}, {1., 1.}, {0.5, 0.5}};

    auto result = DelaunayTriangulation(points);
    ASSERT_TRUE(result.has_value());

    std::vector<DelaunayTriangle> triangles = {{{0., 0.}, {0., 1.}, {0.5, 0.5}},
                                               {{0., 0.}, {1., 0.}, {0.5, 0.5}},
                                               {{0., 1.}, {1., 1.}, {0.5, 0.5}},
                                               {{1., 0.}, {1., 1.}, {0.5, 0.5}}};
    std::ranges::sort(triangles, std::less{});

    ASSERT_TRUE(triangles == result.value());
}
