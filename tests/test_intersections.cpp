#include <gtest/gtest.h>

#include "geometry.hpp"
#include "intersections.hpp"

using namespace geometry;
using namespace geometry::intersections;

TEST(IntersectionVisitor, LineLine) {
    Line l1{{0., 0.}, {1., 1.}};
    Line l2{{1., 0.}, {0., 1.}};
    Line l3{{2., 2.}, {3., 3.}};

    ASSERT_FALSE(std::visit(IntersectionVisitor{}, Shape{l1}, Shape{l3}).has_value());
    ASSERT_FALSE(std::visit(IntersectionVisitor{}, Shape{l2}, Shape{l3}).has_value());

    Point2D res = std::visit(IntersectionVisitor{}, Shape{l1}, Shape{l2}).value();
    Point2D point{0.5, 0.5};
    ASSERT_TRUE(res == point) << std::format("res = {}, point = {}", res, point);
}

TEST(IntersectionVisitor, LineCircle) {
    Line l1{{0., 0.}, {1., 0.}};
    Line l2{{0., 1.}, {1., 1.}};
    Line l3{{0., 2.}, {1., 2.}};
    Circle c{{0., 0.}, 1.};

    ASSERT_FALSE(std::visit(IntersectionVisitor{}, Shape{l3}, Shape{c}).has_value());

    Point2D res = std::visit(IntersectionVisitor{}, Shape{l1}, Shape{c}).value();
    Point2D point1{1., 0.};
    Point2D point2{-1., 0.};
    ASSERT_TRUE(res == point1 || res == point2)
        << std::format("res = {}, point1 = {}, point2 = {}", res, point1, point2);

    res = std::visit(IntersectionVisitor{}, Shape{l2}, Shape{c}).value();
    point1 = {0., 1.};
    ASSERT_TRUE(res == point1) << std::format("res = {}, point = {}", res, point1);
}

TEST(IntersectionVisitor, CircleCircle) {
    Circle c1{{0., 0.}, 1.};
    Circle c2{{2., 0.}, 1.};
    Circle c3{{5., 0.}, 1.};
    Circle c4{{1., 1.}, 1.};

    ASSERT_FALSE(std::visit(IntersectionVisitor{}, Shape{c1}, Shape{c3}));

    Point2D res = std::visit(IntersectionVisitor{}, Shape{c1}, Shape{c2}).value();
    Point2D point{1., 0.};
    ASSERT_TRUE(res == point) << std::format("res = {}, point = {}", res, point);

    res = std::visit(IntersectionVisitor{}, Shape{c1}, Shape{c4}).value();
    Point2D point1{1., 0.};
    Point2D point2{0., 1.};
    ASSERT_TRUE(res == point1 || res == point2)
        << std::format("res = {}, point1 = {}, point2 = {}", res, point1, point2);
}
