#include <gtest/gtest.h>
#include <print>

#include "geometry.hpp"

using namespace geometry;

TEST(Shape, Formatter) {
    Shape s{Line{{0., 0.}, {1., 1.}}};

    ASSERT_NO_FATAL_FAILURE(std::println("{}", s));
}
