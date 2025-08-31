#pragma once

#include "geometry.hpp"

#include <optional>
#include <variant>

namespace geometry::queries {

struct PointToShapeDistanceVisitor {
    explicit PointToShapeDistanceVisitor(Point2D point) : point(point) {}

    double operator()(const auto &shape) const { return (shape.Center() - point).Length(); }

    Point2D point;
};

struct ShapeToShapeDistanceVisitor {

    std::optional<double> operator()(const auto &, const auto &) const { return std::nullopt; }

    std::optional<double> operator()(const auto &shape, const Point2D &point) const {
        return (shape.Center() - point).Length();
    }

    std::optional<double> operator()(const Line &line1, const Line &line2) const {
        return (line1.Center() - line2.Center()).Length();
    }

    std::optional<double> operator()(const Circle &circle1, const Circle &circle2) const {
        return (circle1.center_p - circle2.center_p).Length();
    }
};

inline double DistanceToPoint(const Shape &shape, const Point2D &point) {
    auto visitor = [&point]<typename ShapeT>(const ShapeT &shape) { return (shape.Center() - point).Length(); };
    return std::visit(visitor, shape);
}

inline BoundingBox GetBoundBox(const Shape &shape) {
    constexpr auto visitor = []<typename ShapeT>(const ShapeT &shape) { return shape.BoundBox(); };
    return std::visit(visitor, shape);
}

inline double GetHeight(const Shape &shape) {
    constexpr auto visitor = []<typename ShapeT>(const ShapeT &shape) { return shape.Height(); };
    return std::visit(visitor, shape);
}

inline bool BoundingBoxesOverlap(const Shape &shape1, const Shape &shape2) {
    return GetBoundBox(shape1).Overlaps(GetBoundBox(shape2));
}

inline std::optional<double> DistanceBetweenShapes(const Shape &shape1, const Shape &shape2) {
    return std::visit(ShapeToShapeDistanceVisitor{}, shape1, shape2);
}

}  // namespace geometry::queries
