/*  check Parse<FunctionKind> gives a function returning the right value
 *
 *  check Parse<InequalitiesKind> gives a membership test
 *  -> chained inequalities, several pieces separated by commas,
 *     strict and non-strict boundaries, NaN gives false
 *
 *  check Parse throws ParseError on text invalid for the requested kind
 */

#include <cmath>
#include <string>

#include <gtest/gtest.h>

#include "expressionParser.hpp"
#include "parseError.hpp"
#include "point.hpp"

using mp::ExpressionParser;
using mp::FunctionKind;
using mp::InequalitiesKind;
using mp::ParseError;

class ExpressionParserTest : public ::testing::Test {
    protected:
        ExpressionParser<1> parser1;
        ExpressionParser<2> parser2;
        ExpressionParser<3> parser3;
};

// A parsed function returns the value of the expression.
TEST_F(ExpressionParserTest, ParsesFunction) {
    const auto f = parser2.parse<FunctionKind>("x^2 + 4*x*y - 2*y + 3 + cos(x*y)");

    EXPECT_DOUBLE_EQ(f(Point<2>({1.5, 0.5})), 2.25 + 3.0 - 1.0 + 3.0 + std::cos(0.75));
}

// A comma inside a function call is allowed.
TEST_F(ExpressionParserTest, ParsesFunctionWithCommaInCall) {
    const auto f = parser1.parse<FunctionKind>("atan2(x, 1)");

    EXPECT_DOUBLE_EQ(f(Point<1>({1.0})), std::atan2(1.0, 1.0));
}

// A single inequality holds on one side only.
TEST_F(ExpressionParserTest, ParsesSingleInequality) {
    const auto inside = parser3.parse<InequalitiesKind>("x<3");

    EXPECT_TRUE(inside(Point<3>({2.0, 100.0, -100.0})));
    EXPECT_FALSE(inside(Point<3>({3.0, 0.0, 0.0})));
}

// A chain 0<x<1 holds strictly between the bounds.
TEST_F(ExpressionParserTest, ParsesChainedInequality) {
    const auto inside = parser1.parse<InequalitiesKind>("0<x<1");

    EXPECT_TRUE(inside(Point<1>({0.5})));
    EXPECT_FALSE(inside(Point<1>({0.0})));
    EXPECT_FALSE(inside(Point<1>({1.0})));
    EXPECT_FALSE(inside(Point<1>({1.5})));
}

// Non-strict bounds include the boundary.
TEST_F(ExpressionParserTest, NonStrictBoundsIncludeBoundary) {
    const auto inside = parser1.parse<InequalitiesKind>("0<=x<=1");

    EXPECT_TRUE(inside(Point<1>({0.0})));
    EXPECT_TRUE(inside(Point<1>({1.0})));
    EXPECT_FALSE(inside(Point<1>({1.5})));
}

// Pieces separated by commas must all hold.
TEST_F(ExpressionParserTest, AllPiecesMustHold) {
    const auto inside = parser2.parse<InequalitiesKind>("0<x<1, x/2<y<2");

    EXPECT_TRUE(inside(Point<2>({0.5, 1.0})));
    EXPECT_FALSE(inside(Point<2>({0.5, 0.2})));
    EXPECT_FALSE(inside(Point<2>({1.5, 1.0})));
    EXPECT_FALSE(inside(Point<2>({0.0, 1.0})));
}

// Both sides of an inequality can be expressions.
TEST_F(ExpressionParserTest, ParsesExpressionsOnBothSides) {
    const auto inside = parser2.parse<InequalitiesKind>("0 <= x^2+y <= cos(pi/3)");

    EXPECT_TRUE(inside(Point<2>({0.5, 0.0})));
    EXPECT_FALSE(inside(Point<2>({1.0, 0.0})));
}

// A comma inside a function call does not split the inequalities.
TEST_F(ExpressionParserTest, CommaInCallDoesNotSplitInequalities) {
    const auto inside = parser1.parse<InequalitiesKind>("atan2(x,1) >= 0, x<=1e1");

    EXPECT_TRUE(inside(Point<1>({10.0})));
    EXPECT_FALSE(inside(Point<1>({11.0})));
    EXPECT_FALSE(inside(Point<1>({-1.0})));
}

// A point where a side is NaN is outside.
TEST_F(ExpressionParserTest, NaNGivesOutside) {
    const auto inside = parser1.parse<InequalitiesKind>("log(x) > 0");

    EXPECT_FALSE(inside(Point<1>({-1.0})));
}

// A function cannot contain a top-level comma or a comparison.
TEST_F(ExpressionParserTest, FunctionThrowsOnInvalidText) {
    EXPECT_THROW(parser2.parse<FunctionKind>("x,y"), ParseError);
    EXPECT_THROW(parser2.parse<FunctionKind>("x<1"), ParseError);
    EXPECT_THROW(parser2.parse<FunctionKind>("(x+1"), ParseError);
    EXPECT_THROW(parser2.parse<FunctionKind>("x+z"), ParseError);
}

// Inequalities need an operator in each piece and valid sides.
TEST_F(ExpressionParserTest, InequalitiesThrowOnInvalidText) {
    EXPECT_THROW(parser2.parse<InequalitiesKind>("x+1"), ParseError);
    EXPECT_THROW(parser2.parse<InequalitiesKind>("x<"), ParseError);
    EXPECT_THROW(parser2.parse<InequalitiesKind>("x=1"), ParseError);
    EXPECT_THROW(parser2.parse<InequalitiesKind>("0<x<1,,y<2"), ParseError);
    EXPECT_THROW(parser2.parse<InequalitiesKind>("x<1)"), ParseError);
}
