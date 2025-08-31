#pragma once

#include "geometry.hpp"

#include <cmath>
#include <limits>
#include <optional>
#include <print>
#include <variant>

namespace geometry::intersections {

class IntersectionVisitor {
public:
    std::optional<Point2D> operator()(const auto &, const auto &) const { return std::nullopt; }

    std::optional<Point2D> operator()(const Line &line1, const Line &line2) const {
        static constexpr auto safe_division = [](double a, double b) {
            return std::abs(b) < std::numeric_limits<double>::min()
                       ? (a * b > 0. ? std::numeric_limits<double>::max() : std::numeric_limits<double>::lowest())
                       : a / b;
        };

        static constexpr auto is_good = [](double p) { return 0. <= p && p <= 1.; };

        const double x1 = line1.start.x;
        const double x2 = line1.end.x;
        const double x3 = line2.start.x;
        const double x4 = line2.end.x;

        const double y1 = line1.start.y;
        const double y2 = line1.end.y;
        const double y3 = line2.start.y;
        const double y4 = line2.end.y;

        const double dt = (x3 - x1) * (y3 - y4) - (x3 - x4) * (y3 - y1);
        const double du = (x2 - x1) * (y3 - y1) - (x3 - x1) * (y2 - y1);
        const double d = (x2 - x1) * (y3 - y4) - (x3 - x4) * (y2 - y1);

        const double t = safe_division(dt, d);
        const double u = safe_division(du, d);

        if (is_good(t) && is_good(u)) {
            return Point2D{x1 + t * (x2 - x1), y1 + t * (y2 - y1)};
        }

        return std::nullopt;
    }

    std::optional<Point2D> operator()(const Line &line, const Circle &circle) const {
        static constexpr auto is_good = [](double p) { return 0. <= p && p <= 1.; };

        const double x0 = circle.center_p.x;
        const double x1 = line.start.x;
        const double x2 = line.end.x;

        const double y0 = circle.center_p.y;
        const double y1 = line.start.y;
        const double y2 = line.end.y;

        const double a = (x2 - x1) * (x2 - x1) + (y2 - y1) * (y2 - y1);
        const double b = 2. * ((x1 - x0) * (x2 - x1) + (y1 - y0) * (y2 - y1));
        const double c = (x1 - x0) * (x1 - x0) + (y1 - y0) * (y1 - y0) - circle.radius * circle.radius;

        const double D = b * b - 4. * a * c;
        if (D < 0.) {
            return std::nullopt;
        }

        const double t = 0.5 * (std::sqrt(D) - b) / a;
        if (is_good(t)) {
            return Point2D{line.start.x + t * (line.end.x - line.start.x),
                           line.start.y + t * (line.end.y - line.start.y)};
        }

        return std::nullopt;
    }

    std::optional<Point2D> operator()(const Circle &circle, const Line &line) const { return operator()(line, circle); }

    std::optional<Point2D> operator()(const Circle &circle1, const Circle &circle2) const {
        if (circle1.center_p == circle2.center_p && cmp::AreClose(circle1.radius, circle2.radius)) {
            return Point2D{std::numeric_limits<double>::infinity(), std::numeric_limits<double>::infinity()};
        }

        const double x1 = circle1.center_p.x;
        const double x2 = circle2.center_p.x;

        const double y1 = circle1.center_p.y;
        const double y2 = circle2.center_p.y;

        const double r1 = circle1.radius;
        const double r2 = circle2.radius;

        const double a = 2. * (x2 - x1);
        const double b = 2. * (y2 - y1);
        const double c = x1 * x1 - x2 * x2 + y1 * y1 - y2 * y2 + r2 * r2 - r1 * r1;

        if (std::abs(b) < std::numeric_limits<double>::min()) {
            auto x = [a, b, c](double y) { return -(c + b * y) / a; };
            const Point2D p1 = {x(circle1.center_p.y - circle1.radius), circle1.center_p.y - circle1.radius};
            const Point2D p2 = {x(circle1.center_p.y + circle1.radius), circle1.center_p.y + circle1.radius};
            const Line line(p1, p2);

            return operator()(circle1, line);
        }

        auto y = [a, b, c](double x) { return -(c + a * x) / b; };
        const Point2D p1 = {circle1.center_p.x - circle1.radius, y(circle1.center_p.x - circle1.radius)};
        const Point2D p2 = {circle1.center_p.x + circle1.radius, y(circle1.center_p.x + circle1.radius)};
        const Line line(p1, p2);

        return operator()(circle1, line);
    }
};

inline std::optional<Point2D> GetIntersectPoint(const Shape &shape1, const Shape &shape2) {
    return std::visit(IntersectionVisitor{}, shape1, shape2);
}

}  // namespace geometry::intersections
