/** Function: evaluation of a parsed formula, invalid formula. */
#include <gtest/gtest.h>

#include "function.hpp"
#include "parseError.hpp"

// x*y + 1 at (2, 3) gives 7, with operator() and evaluate().
TEST(FunctionTest, EvaluatesFormula) {
    const Function<2> f("x*y + 1");
    const Point<2> p({2.0, 3.0});

    EXPECT_DOUBLE_EQ(f(p), 7.0);
    EXPECT_DOUBLE_EQ(f.evaluate(p), 7.0);
}

// An invalid formula is rejected when the Function is built.
TEST(FunctionTest, RejectsInvalidFormula) {
    EXPECT_THROW(Function<2>("x*"), mp::ParseError);
}

// main catches every user error through the base class IntegrationError.
TEST(FunctionTest, ParseErrorIsAnIntegrationError) {
    EXPECT_THROW(Function<2>("x*"), IntegrationError);
}
