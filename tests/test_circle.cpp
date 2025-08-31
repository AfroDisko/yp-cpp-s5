#include <gtest/gtest.h>

#include "geometry.hpp"

using namespace geometry;

TEST(Circle, Formatter) { ASSERT_NO_FATAL_FAILURE(std::println("{}", Circle{{0., 0.}, 5.})); }
