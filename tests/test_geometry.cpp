
#include <gtest/gtest.h>

#include <stdexcept>

#include "config.hpp"
#include "domain.hpp"
#include "geometry.hpp"

// Geometry protects itself even without ConfigReader.
TEST(GeometryTest, RejectsTooLargeDepth) {
    const Domain<2> domain("x <= 1", {0, 1, 0, 1});
    EXPECT_THROW(Geometry<2>(domain, Config::kMaxDepth + 1), std::invalid_argument);
    EXPECT_NO_THROW(Geometry<2>(domain, 0));
}