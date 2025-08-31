#include "convex_hull.hpp"
#include "geometry.hpp"
#include "intersections.hpp"
#include "queries.hpp"
#include "shape_utils.hpp"
#include "triangulation.hpp"
#include "visualization.hpp"

#include <algorithm>
#include <cstdlib>
#include <iterator>
#include <print>
#include <random>
#include <ranges>
#include <variant>

using namespace geometry;

void PrintAllIntersections(const Shape &shape, const Shapes &others) {
    std::println("\n=== Intersections ===");

    auto print_intersection = [&shape](const Shape &other) {
        if (auto intersection = std::visit(intersections::IntersectionVisitor{}, shape, other)) {
            std::println("{} intersects {} at {}", shape, other, intersection.value());
        } else {
            std::println("{} does not intersect {}", shape, other);
        }
    };
    std::ranges::for_each(others, print_intersection);
}

void PrintDistancesFromPointToShapes(Point2D p, const Shapes &shapes) {
    std::println("\n=== Distance from Point Test ===");
    std::println("Testing point: {} ", p);

    Shapes sample;
    sample.reserve(5);
    std::ranges::sample(shapes, std::back_inserter(sample), 5, std::mt19937{std::random_device{}()});

    auto print_distance = [&p](const Shape &shape) {
        return std::println("Distance from {} to {} is {}", p, shape, queries::DistanceToPoint(shape, p));
    };
    std::ranges::for_each(sample, print_distance);
}

void PerformShapeAnalysis(const Shapes &shapes) {
    std::println("\n=== Shape Analysis ===");

    for (auto it1 = shapes.begin(); it1 != shapes.end(); ++it1) {
        for (auto it2 = std::next(it1); it2 != shapes.end(); ++it2) {
            if (queries::BoundingBoxesOverlap(*it1, *it2)) {
                std::println("{} intersects {}", *it1, *it2);
            }
        }
    }

    auto height_comparator = [](const Shape &lhs, const Shape &rhs) {
        return queries::GetHeight(lhs) < queries::GetHeight(rhs);
    };
    auto it = std::ranges::max_element(shapes, height_comparator);
    if (it != shapes.end()) {
        std::println("Highest shape is {}", *it);
    }

    for (auto it1 = shapes.begin(); it1 != shapes.end(); ++it1) {
        for (auto it2 = std::next(it1); it2 != shapes.end(); ++it2) {
            if (auto distance = queries::DistanceBetweenShapes(*it, *it2)) {
                std::println("Distance between {} and {} is {}", *it1, *it2, distance.value());
            }
        }
    }
}

void PerformExtraShapeAnalysis(std::span<const Shape> shapes) {
    std::println("\n=== Shape Extra Analysis ===");

    auto height_filter = [](const Shape &shape) { return queries::GetHeight(shape) > 50.; };
    Shapes sample;
    sample.reserve(3);
    std::ranges::sample(shapes | std::views::filter(height_filter), std::back_inserter(sample), 3,
                        std::mt19937{std::random_device{}()});
    for (const Shape &shape : sample) {
        std::println("Selected {} with height {}", shape, queries::GetHeight(shape));
    }

    auto height_comparator = [](const Shape &lhs, const Shape &rhs) {
        return queries::GetHeight(lhs) < queries::GetHeight(rhs);
    };
    auto it = std::ranges::minmax_element(shapes, height_comparator);
    if (it.min != shapes.end()) {
        std::println("Lowest shape is {}", *it.min);
    }
    if (it.max != shapes.end()) {
        std::println("Highest shape is {}", *it.max);
    }
}

int main() {
    utils::ShapeGenerator generator(-50.0, 50.0, 5.0, 25.0);
    std::vector<Shape> shapes = generator.GenerateShapes(15);

    std::println("Generated {} random shapes", shapes.size());
    for (const auto &[idx, shape] : std::ranges::enumerate_view(shapes)) {
        std::println("{}: {}", idx, shape);
    }

    PrintAllIntersections(shapes[0], shapes);
    PrintDistancesFromPointToShapes(Point2D{10.0, 10.0}, shapes);
    PerformShapeAnalysis(shapes);
    PerformExtraShapeAnalysis(shapes);
    geometry::visualization::Draw(shapes);

    auto transform_visitor = [](const Shape &shape) {
        constexpr auto get_vertices_visitor = []<typename ShapeT>(const ShapeT &shape) {
            const auto &vertices = shape.Vertices();
            return std::vector<Point2D>{vertices.begin(), vertices.end()};
        };
        return std::visit(get_vertices_visitor, shape);
    };
    std::vector<Point2D> points =
        std::ranges::to<std::vector<Point2D>>(shapes | std::views::transform(transform_visitor) | std::views::join);

    GeometryResult result = geometry::convex_hull::GrahamScan(points);
    if (!result) {
        std::println("Error: {}", static_cast<int>(result.error()));
        return EXIT_FAILURE;
    }
    Shapes polygon = {Polygon{result.value()}};
    geometry::visualization::Draw(polygon);

    {
        std::vector<Point2D> points = {{0, 0}, {10, 0}, {5, 8}, {15, 5}, {2, 12}};

        auto result = triangulation::DelaunayTriangulation(points);
        if (!result) {
            std::println("Error: {}", static_cast<int>(result.error()));
            return EXIT_FAILURE;
        }
        Shapes shapes = std::ranges::to<Shapes>(result.value() | std::views::transform([](auto &&delaunay) {
                                                    return Triangle{delaunay.a, delaunay.b, delaunay.c};
                                                }));
        geometry::visualization::Draw(shapes);
    }
    return 0;
}
