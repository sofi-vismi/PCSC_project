/** Bounding box vertices, isInside on a disk, invalid boxes. */
#include <gtest/gtest.h>

#include <stdexcept>
#include <vector>

#include "domain.hpp"

// The box 0 2 0 1 gives its 4 corners, and min/max match the box.
TEST(DomainTest, BuildsBoundingBox) {
    const Domain<2> domain("x^2 + y^2 <= 1", {0.0, 2.0, 0.0, 1.0});
    ASSERT_EQ(domain.getNumOfElement(), 1u);
    const Element<2>& box = domain.getDomain()[0];

    ASSERT_EQ(box.getPoints().size(), 4u);
    EXPECT_DOUBLE_EQ(box.getMin()[0], 0.0);
    EXPECT_DOUBLE_EQ(box.getMax()[0], 2.0);
    EXPECT_DOUBLE_EQ(box.getMin()[1], 0.0);
    EXPECT_DOUBLE_EQ(box.getMax()[1], 1.0);
}

// isInside follows the inequalities, not the box.
TEST(DomainTest, IsInsideUsesInequalities) {
    const Domain<2> domain("x^2 + y^2 <= 1", {-1.0, 1.0, -1.0, 1.0});

    EXPECT_TRUE(domain.isInside(Point<2>({0.0, 0.0})));
    EXPECT_TRUE(domain.isInside(Point<2>({0.5, 0.5})));
    EXPECT_FALSE(domain.isInside(Point<2>({0.9, 0.9})));
}

// A box needs 2*DIM numbers, each minimum below its maximum.
TEST(DomainTest, RejectsInvalidBox) {
    EXPECT_THROW(Domain<2>("x < 1", {}), std::invalid_argument);
    EXPECT_THROW(Domain<2>("x < 1", {0.0, 1.0, 0.0}), std::invalid_argument);
    EXPECT_THROW(Domain<2>("x < 1", {1.0, 0.0, 0.0, 1.0}), std::invalid_argument);
}

