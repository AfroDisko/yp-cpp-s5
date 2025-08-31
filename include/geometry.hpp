#pragma once

#include <algorithm>
#include <array>
#include <cmath>
#include <cstddef>
#include <expected>
#include <format>
#include <limits>
#include <numbers>
#include <numeric>
#include <print>
#include <ranges>
#include <stdexcept>
#include <string_view>
#include <tuple>
#include <type_traits>
#include <utility>
#include <variant>
#include <vector>

namespace geometry {

namespace cmp {

template <typename T>
constexpr double looseness = static_cast<T>(1.e-10);

template <typename T>
constexpr bool AreClose(T &&a, T &&b) {
    return std::abs(a - b) < looseness<T>;
}

template <typename T>
constexpr bool AreAfar(T &&a, T &&b) {
    return std::abs(a - b) >= looseness<T>;
}

}  // namespace cmp

struct Point2D {
    constexpr Point2D() = default;

    constexpr Point2D(double x, double y) noexcept : x(x), y(y) {}

    constexpr bool operator<(const Point2D &rhs) const noexcept { return std::tie(x, y) < std::tie(rhs.x, rhs.y); }

    constexpr bool operator==(const Point2D &rhs) const noexcept {
        return cmp::AreClose(x, rhs.x) && cmp::AreClose(y, rhs.y);
    }

    constexpr Point2D operator+(const Point2D &rhs) const noexcept { return {x + rhs.x, y + rhs.y}; }

    constexpr Point2D operator-(const Point2D &rhs) const noexcept { return {x - rhs.x, y - rhs.y}; }

    constexpr Point2D operator*(double value) const noexcept { return {x * value, y * value}; }

    constexpr Point2D operator/(double value) const noexcept { return {x / value, y / value}; }

    constexpr double Dot(const Point2D &other) const noexcept { return x * other.x + y * other.y; }

    constexpr double Cross(const Point2D &other) const noexcept { return x * other.y - y * other.x; }

    constexpr double Length() const noexcept { return std::sqrt(x * x + y * y); }

    constexpr double DistanceTo(const Point2D &other) const noexcept { return (*this - other).Length(); }

    constexpr Point2D Normalize() const noexcept {
        const double len = Length();
        return len > std::numeric_limits<double>::min() ? Point2D{x / len, y / len} : Point2D{0., 0.};
    }

    double x = 0.;
    double y = 0.;
};

static_assert(std::is_invocable_r_v<bool, decltype(&Point2D::operator<), Point2D, Point2D>);

template <size_t N>
struct Lines2D {
    std::array<double, N> x;
    std::array<double, N> y;
};

struct Lines2DDyn {
    std::vector<double> x;
    std::vector<double> y;

    void Reserve(size_t n) {
        x.reserve(n);
        y.reserve(n);
    }

    void PushBack(Point2D p) {
        x.push_back(p.x);
        y.push_back(p.y);
    }

    void PushBack(double px, double py) {
        x.push_back(px);
        y.push_back(py);
    }

    Point2D Front() { return {x.front(), y.front()}; }
};

struct BoundingBox {
    constexpr BoundingBox() = default;

    constexpr BoundingBox(Point2D min, Point2D max) noexcept : min(min), max(max) {}

    constexpr BoundingBox(double min_x, double min_y, double max_x, double max_y) noexcept
        : min({min_x, min_y}), max({max_x, max_y}) {}

    explicit constexpr BoundingBox(std::pair<Point2D, Point2D> &&points) noexcept
        : min(points.first), max(points.second) {}

    constexpr bool operator==(const BoundingBox &other) const noexcept {
        return cmp::AreClose(min.x, other.min.x) && cmp::AreClose(min.y, other.min.y) &&
               cmp::AreClose(max.x, other.max.x) && cmp::AreClose(max.y, other.max.y);
    }

    constexpr bool Overlaps(const BoundingBox &other) const noexcept {
        return ((min.x > other.min.x && min.x < other.max.x) || (max.x > other.min.x && max.x < other.max.x)) &&
               ((min.y > other.min.y && min.y < other.max.y) || (max.y > other.min.y && max.y < other.max.y));
    }

    constexpr double Width() const noexcept { return max.x - min.x; }

    constexpr double Height() const noexcept { return max.y - min.y; }

    constexpr Point2D Center() const noexcept { return Point2D{min.x + max.x, min.y + max.y} * 0.5; }

    Point2D min;
    Point2D max;
};

struct Line {
    constexpr Line() = default;

    constexpr Line(Point2D start, Point2D end) noexcept : start(start), end(end) {}

    constexpr double Length() const noexcept { return (end - start).Length(); }

    constexpr Point2D Vector() const noexcept { return end - start; }

    constexpr Point2D Direction() const noexcept { return Vector().Normalize(); }

    constexpr BoundingBox BoundBox() const noexcept { return BoundingBox{std::minmax(start, end)}; }

    constexpr double Height() const noexcept { return std::abs(end.y - start.y); }

    constexpr Point2D Center() const noexcept { return (start + end) * 0.5; }

    constexpr std::array<Point2D, 2> Vertices() const noexcept { return {start, end}; }

    constexpr Lines2D<2> Lines() const noexcept { return {{start.x, end.x}, {start.y, end.y}}; }

    Point2D start;
    Point2D end;
};

struct Triangle {
    constexpr Triangle() = default;

    constexpr Triangle(Point2D a, Point2D b, Point2D c) noexcept : a(a), b(b), c(c) {}

    constexpr double Area() const { return 0.5 * std::abs((b - a).Cross(c - a)); }

    constexpr double Height() const {
        return std::max({std::abs(a.y - b.y), std::abs(a.y - c.y), std::abs(b.y - c.y)});
    }

    constexpr Point2D Center() const { return (a + b + c) / 3.; }

    constexpr BoundingBox BoundBox() const {
        const auto minmax_x = std::minmax({a.x, b.x, c.x});
        const auto minmax_y = std::minmax({a.y, b.y, c.y});
        return {minmax_x.first, minmax_y.first, minmax_x.second, minmax_y.second};
    }

    constexpr std::array<Point2D, 3> Vertices() const { return {a, b, c}; }

    constexpr Lines2D<4> Lines() const { return {{a.x, b.x, c.x, a.x}, {a.y, b.y, c.y, a.y}}; }

    Point2D a;
    Point2D b;
    Point2D c;
};

struct Rectangle {
    constexpr Rectangle() = default;

    constexpr Rectangle(Point2D bottom_left, double width, double height) noexcept
        : bottom_left(bottom_left), width(width), height(height) {}

    constexpr double Area() const { return width * height; }

    constexpr double Height() const { return height; }

    constexpr Point2D Center() const { return bottom_left + Point2D{width, height} * 0.5; }

    constexpr BoundingBox BoundBox() const { return {bottom_left, bottom_left + Point2D{width, height}}; }

    constexpr std::array<Point2D, 1> Vertices() const { return {bottom_left}; }

    constexpr Lines2D<1> Lines() const { return {{bottom_left.x}, {bottom_left.y}}; }

    Point2D bottom_left;
    double width = 0.;
    double height = 0.;
};

struct RegularPolygon {
    RegularPolygon(Point2D center, double radius, std::size_t sides) : center_p(center), radius(radius), sides(sides) {
        if (sides < 3) {
            throw std::runtime_error(std::format("regular polygon cannot have {} side(s)", sides));
        }
    }

    double Height() const { return radius * (1. + (sides % 2 == 0 ? 1. : std::cos(std::numbers::pi / sides))); }

    Point2D Center() const { return center_p; }

    BoundingBox BoundBox() const {
        const auto vertices = Vertices();
        auto minmax_x = std::ranges::minmax_element(vertices, {}, &Point2D::x);
        auto minmax_y = std::ranges::minmax_element(vertices, {}, &Point2D::y);
        return {minmax_x.min->x, minmax_y.min->y, minmax_x.max->x, minmax_y.max->y};
    }

    std::vector<Point2D> Vertices() const {
        std::vector<Point2D> points;
        points.reserve(sides);

        for (std::size_t i : std::views::iota(0ull, sides)) {
            const double angle = 2. * std::numbers::pi * i / sides;
            points.emplace_back(center_p.x + radius * std::cos(angle), center_p.y + radius * std::sin(angle));
        }

        return points;
    }

    Lines2DDyn Lines() const {
        Lines2DDyn lines;
        lines.Reserve(sides);

        const auto vertices = Vertices();
        for (std::size_t i : std::views::iota(0ull, sides - 1)) {
            lines.PushBack(vertices[i + 1] - vertices[i]);
        }
        lines.PushBack(vertices.front() - vertices.back());

        return lines;
    }

    Point2D center_p;
    double radius = 0.;
    std::size_t sides = 0;
};

struct Circle {
    Circle(Point2D center, double radius) : center_p(center), radius(radius) {}

    double Height() const { return 2. * radius; }

    Point2D Center() const { return center_p; }

    BoundingBox BoundBox() const {
        return {center_p.x - radius, center_p.y - radius, center_p.x + radius, center_p.y + radius};
    }

    std::vector<Point2D> Vertices(size_t N = 30) const { return RegularPolygon(center_p, radius, N).Vertices(); }

    Lines2DDyn Lines(size_t N = 100) const { return RegularPolygon(center_p, radius, N).Lines(); }

    Point2D center_p;
    double radius = 0.;
};

class Polygon {
public:
    Polygon(std::vector<Point2D> points) : points_(std::move(points)), bounding_box_(computeBoundingBox(points_)) {
        if (points_.size() < 3) {
            throw std::runtime_error(std::format("Polygon cannot have {} side(s)", points_.size()));
        }
    }

    double Height() const { return bounding_box_.max.y - bounding_box_.min.y; }

    Point2D Center() const { return std::reduce(points_.begin(), points_.end()) / static_cast<double>(points_.size()); }

    const BoundingBox &BoundBox() const { return bounding_box_; }

    const std::vector<Point2D> &Vertices(size_t N = 30) const { return points_; }

    Lines2DDyn Lines(size_t N = 100) const {
        Lines2DDyn lines;
        lines.Reserve(points_.size());

        for (std::size_t i : std::views::iota(0ull, points_.size() - 1)) {
            lines.PushBack(points_[i + 1] - points_[i]);
        }
        lines.PushBack(points_.front() - points_.back());

        return lines;
    }

private:
    static BoundingBox computeBoundingBox(const std::vector<Point2D> &points) {
        auto minmax_x = std::ranges::minmax_element(points, {}, &Point2D::x);
        auto minmax_y = std::ranges::minmax_element(points, {}, &Point2D::y);
        return {minmax_x.min->x, minmax_y.min->y, minmax_x.max->x, minmax_y.max->y};
    }

    std::vector<Point2D> points_;
    BoundingBox bounding_box_;
};

using Shape = std::variant<Line, Triangle, Rectangle, RegularPolygon, Circle, Polygon>;
using Shapes = std::vector<Shape>;

enum class GeometryError { Unsupported, NoIntersection, InvalidInput, DegenrateCase, InsufficientPoints };

template <typename T>
using GeometryResult = std::expected<T, GeometryError>;

}  // namespace geometry

template <>
struct std::formatter<geometry::Point2D> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::Point2D &p, FormatContext &ctx) const {
        return format_to(ctx.out(), "({:.2f}, {:.2f})", p.x, p.y);
    }
};

template <>
struct std::formatter<std::vector<geometry::Point2D>> {
    bool use_new_line = false;

    constexpr auto parse(std::format_parse_context &ctx) {
        auto it = ctx.begin();

        use_new_line = std::string_view(ctx.begin(), ctx.end()).contains("new_line");

        return it;
    }

    template <typename FormatContext>
    auto format(const std::vector<geometry::Point2D> &v, FormatContext &ctx) const {
        std::string str;
        str.reserve(v.size() * 10);
        if (use_new_line) {
            for (const geometry::Point2D &point : v) {
                str.append(std::format("\n\t{}", point));
            }
        } else {
            for (const geometry::Point2D &point : v) {
                str.append(std::format("{} ", point));
            }
        }
        return std::format_to(ctx.out(), "Points[{}]: [{}]", v.size(), str);
    }
};

template <>
struct std::formatter<geometry::Line> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::Line &l, FormatContext &ctx) const {
        return std::format_to(ctx.out(), "Line({}, {})", l.start, l.end);
    }
};

template <>
struct std::formatter<geometry::Circle> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::Circle &c, FormatContext &ctx) const {
        return std::format_to(ctx.out(), "Circle(center={}, r={:.2f})", c.center_p, c.radius);
    }
};

template <>
struct std::formatter<geometry::Rectangle> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::Rectangle &r, FormatContext &ctx) const {
        return std::format_to(ctx.out(), "Rectangle(bottom_left={}, w={:.2f}, h={:.2f})", r.bottom_left, r.width,
                              r.height);
    }
};

template <>
struct std::formatter<geometry::RegularPolygon> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::RegularPolygon &p, FormatContext &ctx) const {
        return std::format_to(ctx.out(), "RegularPolygon(center={}, r={:.2f}, sides={})", p.center_p, p.radius,
                              p.sides);
    }
};

template <>
struct std::formatter<geometry::Triangle> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::Triangle &t, FormatContext &ctx) const {
        return std::format_to(ctx.out(), "Triangle({}, {}, {})", t.a, t.b, t.c);
    }
};

template <>
struct std::formatter<geometry::Polygon> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::Polygon &poly, FormatContext &ctx) const {
        auto out = ctx.out();
        out = std::format_to(out, "Polygon[{} points]: [", poly.Vertices().size());

        for (const auto &p : poly.Vertices()) {
            out = std::format_to(out, "{} ", p);
        }

        return std::format_to(out, "]");
    }
};

template <>
struct std::formatter<geometry::Shape> {
    constexpr auto parse(std::format_parse_context &ctx) const { return ctx.begin(); }

    template <typename FormatContext>
    auto format(const geometry::Shape &shape, FormatContext &ctx) const {
        constexpr auto visitor = []<typename ShapeT>(const ShapeT &shape) { return std::format("{}", shape); };
        return std::format_to(ctx.out(), "{}", std::visit(visitor, shape));
    }
};
