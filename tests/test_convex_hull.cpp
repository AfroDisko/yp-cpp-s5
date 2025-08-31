#include <algorithm>
#include <functional>
#include <gtest/gtest.h>
#include <vector>

#include "convex_hull.hpp"
#include "geometry.hpp"

using namespace geometry;
using namespace geometry::convex_hull;

TEST(ConvexHull, Simple) {
    std::vector<Point2D> points = {{0., 0.}, {0., 1.}, {1., 0.}, {1., 1.}};
    std::ranges::sort(points, std::less{});

    auto result = GrahamScan(points);
    ASSERT_TRUE(result.has_value());
    ASSERT_TRUE(result.value().size() == 4);
    std::ranges::sort(result.value(), std::less{});

    ASSERT_TRUE(result.value() == points) << std::format("res = {}, points = {}", result.value(), points);
}

TEST(ConvexHull, LessSimple) {
    std::vector<Point2D> points = {{0., 0.}, {0., 1.}, {1., 0.}, {1., 1.}, {0.5, 0.5}};

    auto result = GrahamScan(points);
    ASSERT_TRUE(result.has_value());
    ASSERT_TRUE(result.value().size() == 4);

    points.pop_back();
    std::ranges::sort(points, std::less{});
    std::ranges::sort(result.value(), std::less{});

    ASSERT_TRUE(result.value() == points) << std::format("res = {}, points = {}", result.value(), points);
}
