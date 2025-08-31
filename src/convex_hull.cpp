#include "convex_hull.hpp"
#include "geometry.hpp"

#include <algorithm>
#include <expected>
#include <tuple>

namespace geometry::convex_hull {

GeometryResult<std::vector<Point2D>> GrahamScan(std::vector<Point2D> points) {
    if (points.size() < 3) {
        return std::unexpected{GeometryError::InsufficientPoints};
    }

    static constexpr auto position_comparator = [](const Point2D &lhs, const Point2D &rhs) {
        return std::forward_as_tuple(lhs.y, lhs.x) < std::forward_as_tuple(rhs.y, rhs.x);
    };
    auto it = std::ranges::min_element(points, position_comparator);

    auto sin = [&p0 = *it](const Point2D &point) {
        static constexpr Point2D reference = {1., 0.};
        return reference.Cross(point - p0) / (point - p0).Length();
    };
    auto angle_comparator = [&sin, &p0 = *it](const Point2D &lhs, const Point2D &rhs) {
        return std::forward_as_tuple(sin(lhs), (lhs - p0).Length()) <
               std::forward_as_tuple(sin(rhs), (rhs - p0).Length());
    };
    std::ranges::stable_sort(points, angle_comparator);

    StackForGrahamScan stack;

    for (const Point2D &point : points) {
        while (stack.Size() > 1 && CrossProduct(stack.NextToTop(), stack.Top(), point) > 0.) {
            stack.Pop();
        }
        stack.Push(point);
    }

    if (stack.Size() < 3) {
        return std::unexpected{GeometryError::DegenrateCase};
    }

    return {stack.Extract()};
}

}  // namespace geometry::convex_hull
