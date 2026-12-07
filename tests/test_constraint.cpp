/*  check a constraint evaluates both sides at the point and compares them
 *  -> for each comparator, on and off the boundary
 *
 *  check a NaN side makes the constraint false
 */

#include <gtest/gtest.h>

#include "constraint.hpp"
#include "expression.hpp"
#include "point.hpp"

using mp::Comparator;
using mp::Constraint;
using mp::Expression;

// x^2 < y holds below the parabola only.
TEST(ConstraintTest, ComparesBothSidesAtThePoint) {
    const Constraint<2> c{Expression<2>("x^2"), Expression<2>("y"), Comparator::LessThan};

    EXPECT_TRUE(c(Point<2>({1.0, 2.0})));
    EXPECT_FALSE(c(Point<2>({2.0, 1.0})));
}

// On the boundary x == 1, only the non-strict operators hold.
TEST(ConstraintTest, BoundaryDependsOnStrictness) {
    const Point<1> p({1.0});

    const Constraint<1> less{Expression<1>("x"), Expression<1>("1"), Comparator::LessThan};
    const Constraint<1> less_or_equal{Expression<1>("x"), Expression<1>("1"), Comparator::LessOrEqual};
    const Constraint<1> greater{Expression<1>("x"), Expression<1>("1"), Comparator::GreaterThan};
    const Constraint<1> greater_or_equal{Expression<1>("x"), Expression<1>("1"), Comparator::GreaterOrEqual};

    EXPECT_FALSE(less(p));
    EXPECT_TRUE(less_or_equal(p));
    EXPECT_FALSE(greater(p));
    EXPECT_TRUE(greater_or_equal(p));
}

// The right-hand side can depend on the point too.
TEST(ConstraintTest, BothSidesDependOnThePoint) {
    const Constraint<3> c{Expression<3>("x + y"), Expression<3>("z"), Comparator::GreaterOrEqual};

    EXPECT_TRUE(c(Point<3>({1.0, 2.0, 3.0})));
    EXPECT_FALSE(c(Point<3>({1.0, 1.0, 3.0})));
}

// A side that evaluates to NaN makes the constraint false.
TEST(ConstraintTest, NaNSideGivesFalse) {
    const Constraint<1> c{Expression<1>("log(x)"), Expression<1>("0"), Comparator::LessThan};

    EXPECT_FALSE(c(Point<1>({-1.0})));
}
