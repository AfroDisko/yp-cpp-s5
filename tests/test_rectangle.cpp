#include <gtest/gtest.h>

#include "geometry.hpp"

using namespace geometry;

TEST(Rectangle, Formatter) { ASSERT_NO_FATAL_FAILURE(std::println("{}", Rectangle{{0., 0.}, 1., 2.})); }
