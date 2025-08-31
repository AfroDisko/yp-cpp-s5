#pragma once

#include "geometry.hpp"

#include <algorithm>
#include <expected>
#include <format>
#include <limits>
#include <numeric>
#include <optional>
#include <set>
#include <type_traits>
#include <vector>

namespace geometry::triangulation {

struct Edge {
    Edge() = default;

    Edge(Point2D p1, Point2D p2) : p1(p1), p2(p2) {
        if (p1.x > p2.x || (p1.x == p2.x && p1.y > p2.y)) {
            std::swap(this->p1, this->p2);
        }
    }

    bool operator<(const Edge &other) const {
        if (cmp::AreAfar(p1.x, other.p1.x))
            return p1.x < other.p1.x;
        if (cmp::AreAfar(p1.y, other.p1.y))
            return p1.y < other.p1.y;
        if (cmp::AreAfar(p2.x, other.p2.x))
            return p2.x < other.p2.x;
        return p2.y < other.p2.y;
    }

    bool operator==(const Edge &other) const {
        return cmp::AreClose(p1.x, other.p1.x) && cmp::AreClose(p1.y, other.p1.y) && cmp::AreClose(p2.x, other.p2.x) &&
               cmp::AreClose(p2.y, other.p2.y);
    }

    bool operator!=(const Edge &other) const {
        return cmp::AreAfar(p1.x, other.p1.x) || cmp::AreAfar(p1.y, other.p1.y) || cmp::AreAfar(p2.x, other.p2.x) ||
               cmp::AreAfar(p2.y, other.p2.y);
    }

    Point2D p1;
    Point2D p2;
};

struct DelaunayTriangle : Triangle {
    DelaunayTriangle(Point2D a, Point2D b, Point2D c) {
        std::array points{a, b, c};
        std::ranges::stable_sort(points, std::less{});
        this->a = points[0];
        this->b = points[1];
        this->c = points[2];
    }

    // in lexicographic sense
    bool operator<(const DelaunayTriangle &rhs) const { return std::tie(a, b, c) < std::tie(rhs.a, rhs.b, rhs.c); }

    bool operator==(const DelaunayTriangle &rhs) const { return a == rhs.a && b == rhs.b && c == rhs.c; }

    bool ContainsPoint(const Point2D &p) const {
        Point2D center = Circumcenter();
        double radius = Circumradius();
        return center.DistanceTo(p) <= radius + 1e-10;
    }

    Point2D Circumcenter() const {
        double d = 2 * (a.x * (b.y - c.y) + b.x * (c.y - a.y) + c.x * (a.y - b.y));
        if (std::abs(d) < cmp::looseness<decltype(d)>) {
            return {(a.x + b.x + c.x) / 3, (a.y + b.y + c.y) / 3};
        }

        double ux = ((a.x * a.x + a.y * a.y) * (b.y - c.y) + (b.x * b.x + b.y * b.y) * (c.y - a.y) +
                     (c.x * c.x + c.y * c.y) * (a.y - b.y)) /
                    d;

        double uy = ((a.x * a.x + a.y * a.y) * (c.x - b.x) + (b.x * b.x + b.y * b.y) * (a.x - c.x) +
                     (c.x * c.x + c.y * c.y) * (b.x - a.x)) /
                    d;

        return {ux, uy};
    }

    double Circumradius() const {
        Point2D center = Circumcenter();
        return center.DistanceTo(a);
    }

    std::optional<Edge> SharesEdge(const DelaunayTriangle &other) const {
        std::array this_points = {a, b, c};
        std::array other_points = {other.a, other.b, other.c};

        std::vector<Point2D> common_points;
        common_points.reserve(3);

        for (const Point2D &p1 : this_points) {
            for (const Point2D &p2 : other_points) {
                if (std::abs(p1.x - p2.x) < 1e-10 && std::abs(p1.y - p2.y) < 1e-10) {
                    common_points.emplace_back(p1);
                    break;
                }
            }
        }

        return (common_points.size() == 2) ? std::make_optional<Edge>(common_points.front(), common_points.back())
                                           : std::nullopt;
    }

    std::array<Point2D, 3> vertices() const { return {a, b, c}; }
    std::array<Edge, 3> edges() const { return {Edge{a, b}, {a, c}, {b, c}}; }
};

inline GeometryResult<std::vector<DelaunayTriangle>> DelaunayTriangulation(std::span<const Point2D> points) {
    static auto compute_super_triangle = [](std::span<const Point2D> points) -> GeometryResult<DelaunayTriangle> {
        const Point2D center =
            std::accumulate(points.begin(), points.end(), Point2D{}) / static_cast<double>(points.size());

        auto it =
            std::ranges::max_element(points.begin(), points.end(), [&center](const Point2D &lhs, const Point2D &rhs) {
                return (lhs - center).Length() < (rhs - center).Length();
            });
        if (it == points.end()) {
            std::unexpected{GeometryError::DegenrateCase};
        }

        const double side = 1.5 * (*it - center).Length();
        const double sqrt3 = std::sqrt(3.);

        const Point2D a = center + Point2D{0., 2. * side};
        const Point2D b = center + Point2D{sqrt3 * side, -side};
        const Point2D c = center + Point2D{-sqrt3 * side, -side};

        return DelaunayTriangle{a, b, c};
    };

    std::set<DelaunayTriangle> triangulation;
    auto super = compute_super_triangle(points);
    if (super) {
        triangulation.insert(super.value());
    } else {
        return std::unexpected{GeometryError::DegenrateCase};
    }

    for (const Point2D &point : points) {
        std::set<DelaunayTriangle> bad_triangles;
        for (const DelaunayTriangle &triangle : triangulation) {
            if (triangle.ContainsPoint(point)) {
                bad_triangles.insert(triangle);
            }
        }

        std::set<Edge> polygon;
        for (auto it_main = bad_triangles.begin(); it_main != bad_triangles.end(); ++it_main) {
            for (auto it_other = it_main; it_other != bad_triangles.end(); ++it_other) {
                if (it_main == it_other && polygon.empty()) {
                    polygon.insert_range(it_main->edges());
                }
                if (auto common_edge = it_main->SharesEdge(*it_other)) {
                    polygon.insert_range(it_main->edges() |
                                         std::views::filter([&common_edge = common_edge.value()](const Edge &edge) {
                                             return edge != common_edge;
                                         }));
                } else {
                    polygon.insert_range(it_main->edges());
                }
            }
        }

        for (const DelaunayTriangle &triangle : bad_triangles) {
            triangulation.erase(triangle);
        }

        for (const Edge &edge : polygon) {
            triangulation.insert({edge.p1, edge.p2, point});
        }
    }

    auto contains_super_vertex = [&super = super.value()](const DelaunayTriangle &triangle) {
        return std::ranges::any_of(super.vertices(),
                                   [&triangle](const Point2D &point) { return triangle.ContainsPoint(point); });
    };
    std::erase_if(triangulation, contains_super_vertex);

    auto has_zero_area = [](const DelaunayTriangle &triangle) {
        return triangle.Area() < cmp::looseness<double> * cmp::looseness<double>;
    };
    std::erase_if(triangulation, has_zero_area);

    return std::vector<DelaunayTriangle>{triangulation.begin(), triangulation.end()};
}

}  // namespace geometry::triangulation

template <>
struct std::formatter<geometry::triangulation::DelaunayTriangle> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::triangulation::DelaunayTriangle &t, FormatContext &ctx) const {
        return std::format_to(ctx.out(), "DelaunayTriangle({}, {}, {})", t.a, t.b, t.c);
    }
};
