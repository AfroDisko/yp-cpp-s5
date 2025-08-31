#pragma once

#include "geometry.hpp"

#include <vector>

namespace geometry::convex_hull {

inline double CrossProduct(Point2D p1, Point2D middle, Point2D p2) { return (p1 - middle).Cross(p2 - middle); }

class StackForGrahamScan {
public:
    void Push(const Point2D &p) { s.push_back(p); }
    void Pop() { s.pop_back(); }

    size_t Size() const { return s.size(); }
    Point2D Top() const { return s.back(); }
    Point2D NextToTop() const { return *std::prev(s.end(), 2); }

    std::vector<Point2D> &&Extract() { return std::move(s); }

private:
    std::vector<Point2D> s;
};

GeometryResult<std::vector<Point2D>> GrahamScan(std::vector<Point2D> points);

}  // namespace geometry::convex_hull
