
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


// Cells fully inside the domain are kept whole, whatever the depth.
TEST(GeometryTest, KeepsInsideCellsWhole) {
    const Domain<2> domain("0 <= x <= 1, 0 <= y <= 1", {0, 1, 0, 1}, {3, 3});
    EXPECT_EQ(Geometry<2>(domain, 4).getGeometry().size(), 9u);
}


// Cells with no vertex inside are discarded.
TEST(GeometryTest, DiscardsCellsOutside) {
    const Domain<2> domain("x <= 0.9", {0, 2, 0, 1}, {2, 1});
    EXPECT_EQ(Geometry<2>(domain, 0).getGeometry().size(), 1u);
}