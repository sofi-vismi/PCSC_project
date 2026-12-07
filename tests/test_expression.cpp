/*  evaluate an expression in DIM 1, 2 and 3
 *
 *  check x, y, z are bound to coordinates 0, 1, 2
 *
 *  check conventions: -x^2 == -(x^2), ^ is right associative, log is ln, pi and e
 *
 *  check a copy gives the same values and is independent of the original
 *
 *  check the constructor throws ParseError on invalid text
 */

#include <cmath>
#include <string>

#include <gtest/gtest.h>

#include "expression.hpp"
#include "parseError.hpp"
#include "point.hpp"

using mp::Expression;
using mp::ParseError;

// A polynomial in one variable.
TEST(ExpressionTest, EvaluatesPolynomialDim1) {
    const Expression<1> f("3*x^2 - 2*x + 1");

    EXPECT_DOUBLE_EQ(f(Point<1>({2.0})), 9.0);
}

// A mix of polynomial terms and a function call in two variables.
TEST(ExpressionTest, EvaluatesMixedExpressionDim2) {
    const Expression<2> f("x^2 + 4*x*y - 2*y + 3 + cos(x*y)");

    EXPECT_DOUBLE_EQ(f(Point<2>({1.5, 0.5})), 2.25 + 3.0 - 1.0 + 3.0 + std::cos(0.75));
}

// The same expression can be evaluated at several points.
TEST(ExpressionTest, EvaluatesAtSeveralPoints) {
    const Expression<3> f("x + 10*y + 100*z");

    EXPECT_DOUBLE_EQ(f(Point<3>({1.0, 2.0, 3.0})), 321.0);
    EXPECT_DOUBLE_EQ(f(Point<3>({0.0, 0.0, 1.0})), 100.0);
}

// x, y and z read coordinates 0, 1 and 2.
TEST(ExpressionTest, VariablesAreBoundToCoordinatesInOrder) {
    const Point<3> p({7.0, 8.0, 9.0});

    EXPECT_DOUBLE_EQ(Expression<3>("x")(p), 7.0);
    EXPECT_DOUBLE_EQ(Expression<3>("y")(p), 8.0);
    EXPECT_DOUBLE_EQ(Expression<3>("z")(p), 9.0);
    EXPECT_DOUBLE_EQ(Expression<2>("y - 10*x")(Point<2>({1.0, 2.0})), -8.0);
}

// Unary minus applies after the power: -x^2 == -(x^2).
TEST(ExpressionTest, UnaryMinusAppliesAfterPower) {
    const Expression<1> f("-x^2");

    EXPECT_DOUBLE_EQ(f(Point<1>({3.0})), -9.0);
}

// The power is right associative: 2^3^x == 2^(3^x).
TEST(ExpressionTest, PowerIsRightAssociative) {
    const Expression<1> f("2^3^x");

    EXPECT_DOUBLE_EQ(f(Point<1>({2.0})), 512.0);
}

// log is the natural logarithm.
TEST(ExpressionTest, LogIsNaturalLogarithm) {
    const Expression<1> f("log(x)");

    EXPECT_DOUBLE_EQ(f(Point<1>({std::exp(1.0)})), 1.0);
}

// The constants pi and e are available.
TEST(ExpressionTest, ConstantsPiAndE) {
    const Expression<1> f("sin(pi/2) + e + 0*x");

    EXPECT_DOUBLE_EQ(f(Point<1>({0.0})), 1.0 + std::exp(1.0));
}

// The logarithm of a negative number gives NaN.
TEST(ExpressionTest, InvalidDomainGivesNaN) {
    const Expression<1> f("log(x)");

    EXPECT_TRUE(std::isnan(f(Point<1>({-1.0}))));
}

// A copy gives the same values as the original.
TEST(ExpressionTest, CopyGivesSameValues) {
    const Expression<2> original("x*y + 1");

    const Expression<2> copy(original);

    const Point<2> p({2.0, 3.0});
    EXPECT_DOUBLE_EQ(copy(p), 7.0);
    EXPECT_DOUBLE_EQ(original(p), 7.0);
}

// Evaluating a copy does not change the coordinates read by the original.
TEST(ExpressionTest, CopyIsIndependentOfOriginal) {
    const Expression<1> original("x");
    const Expression<1> copy(original);

    const double from_original = original(Point<1>({1.0}));
    const double from_copy = copy(Point<1>({5.0}));

    EXPECT_DOUBLE_EQ(from_original, 1.0);
    EXPECT_DOUBLE_EQ(from_copy, 5.0);
    EXPECT_DOUBLE_EQ(original(Point<1>({1.0})), 1.0);
}

// Copy assignment replaces the expression by the one of the other object.
TEST(ExpressionTest, CopyAssignmentReplacesExpression) {
    Expression<1> f("x");
    const Expression<1> g("2*x");

    f = g;

    EXPECT_DOUBLE_EQ(f(Point<1>({3.0})), 6.0);
}

// A moved expression keeps its value.
TEST(ExpressionTest, MoveKeepsExpression) {
    Expression<1> f("x + 1");

    const Expression<1> moved(std::move(f));

    EXPECT_DOUBLE_EQ(moved(Point<1>({3.0})), 4.0);
}

// Comparison characters are refused in an expression.
TEST(ExpressionTest, ThrowsOnComparisonCharacters) {
    EXPECT_THROW(Expression<1>("x<1"), ParseError);
    EXPECT_THROW(Expression<1>("x>1"), ParseError);
    EXPECT_THROW(Expression<1>("x=1"), ParseError);
    EXPECT_THROW(Expression<1>("x!1"), ParseError);
}

// A function name must be followed by parentheses.
TEST(ExpressionTest, ThrowsOnFunctionWithoutParentheses) {
    EXPECT_THROW(Expression<1>("sin x"), ParseError);
}

// Multiplication must be written: "xy" and "2x" are refused.
TEST(ExpressionTest, ThrowsOnImplicitMultiplication) {
    EXPECT_THROW(Expression<2>("xy"), ParseError);
    EXPECT_THROW(Expression<1>("2x"), ParseError);
}

// Only the first DIM variables exist, other names are unknown.
TEST(ExpressionTest, ThrowsOnUnknownVariable) {
    EXPECT_THROW(Expression<2>("a + x"), ParseError);
    EXPECT_THROW(Expression<2>("x + z"), ParseError);
    EXPECT_THROW(Expression<1>("y"), ParseError);
}

// A syntax error, such as a missing parenthesis, is refused.
TEST(ExpressionTest, ThrowsOnSyntaxError) {
    EXPECT_THROW(Expression<1>("(x + 1"), ParseError);
    EXPECT_THROW(Expression<1>("x +"), ParseError);
}
