/** Mapping: components, Jacobian, number of components. */
#include <gtest/gtest.h>

#include <stdexcept>

#include "mapping.hpp"

// The identity mapping leaves the point unchanged, with Jacobian 1.
TEST(MappingTest, IdentityKeepsPoint) {
    const Mapping<2> mapping("x, y", "1");
    const Point<2> p({0.3, 0.7});

    EXPECT_DOUBLE_EQ(mapping.mapPoint(p)[0], 0.3);
    EXPECT_DOUBLE_EQ(mapping.mapPoint(p)[1], 0.7);
    EXPECT_DOUBLE_EQ(mapping.jacobianDeterminant(p), 1.0);
}

// Each component is its own formula; the Jacobian is returned in absolute value.
TEST(MappingTest, EvaluatesComponentsAndJacobian) {
    const Mapping<2> mapping("2*x, x + y", "-2");
    const Point<2> p({1.0, 3.0});

    EXPECT_DOUBLE_EQ(mapping.mapPoint(p)[0], 2.0);
    EXPECT_DOUBLE_EQ(mapping.mapPoint(p)[1], 4.0);
    EXPECT_DOUBLE_EQ(mapping.jacobianDeterminant(p), 2.0);
}

// A 2D mapping needs exactly 2 components.
TEST(MappingTest, RejectsWrongNumberOfComponents) {
    EXPECT_THROW(Mapping<2>("x", "1"), std::invalid_argument);
    EXPECT_THROW(Mapping<2>("x, y, x", "1"), std::invalid_argument);
}
