/*  check CheckParentheses accepts balanced text and throws otherwise
 *
 *  check SplitTopLevelCommas only cuts at commas outside parentheses
 *
 *  check SplitComparisons gives the right operands and comparators
 *  -> strict and non-strict, chained, inside parentheses
 *
 *  check EvaluateComparison for the 4 comparators, on and off the boundary
 */

#include <string>
#include <vector>

#include <gtest/gtest.h>

#include "parseError.hpp"
#include "splitting.hpp"

using mp::Chain;
using mp::Comparator;
using mp::ParseError;

// Balanced parentheses, nested or not, are accepted.
TEST(SplittingTest, CheckParenthesesAcceptsBalancedText) {
    EXPECT_NO_THROW(mp::CheckParentheses(""));
    EXPECT_NO_THROW(mp::CheckParentheses("x + 1"));
    EXPECT_NO_THROW(mp::CheckParentheses("(x + (y*2)) - f(a, b)"));
}

// A ')' without matching '(' is refused.
TEST(SplittingTest, CheckParenthesesThrowsOnExtraClosing) {
    EXPECT_THROW(mp::CheckParentheses("x + 1)"), ParseError);
    EXPECT_THROW(mp::CheckParentheses(")x("), ParseError);
}

// A '(' that is never closed is refused.
TEST(SplittingTest, CheckParenthesesThrowsOnMissingClosing) {
    EXPECT_THROW(mp::CheckParentheses("(x + 1"), ParseError);
}

// A text without comma gives one piece, equal to the text.
TEST(SplittingTest, SplitTopLevelCommasWithoutCommaGivesOnePiece) {
    const std::vector<std::string> pieces = mp::SplitTopLevelCommas("x < 1");

    ASSERT_EQ(pieces.size(), 1u);
    EXPECT_EQ(pieces[0], "x < 1");
}

// Top-level commas cut the text, the spaces are kept.
TEST(SplittingTest, SplitTopLevelCommasCutsAtCommas) {
    const std::vector<std::string> pieces = mp::SplitTopLevelCommas("a<b, c>d,e<f");

    ASSERT_EQ(pieces.size(), 3u);
    EXPECT_EQ(pieces[0], "a<b");
    EXPECT_EQ(pieces[1], " c>d");
    EXPECT_EQ(pieces[2], "e<f");
}

// A comma inside parentheses does not cut.
TEST(SplittingTest, SplitTopLevelCommasIgnoresCommasInParentheses) {
    const std::vector<std::string> pieces = mp::SplitTopLevelCommas("atan2(x,1) > 0, x < 1");

    ASSERT_EQ(pieces.size(), 2u);
    EXPECT_EQ(pieces[0], "atan2(x,1) > 0");
    EXPECT_EQ(pieces[1], " x < 1");
}

// Two commas in a row give an empty piece.
TEST(SplittingTest, SplitTopLevelCommasKeepsEmptyPieces) {
    const std::vector<std::string> pieces = mp::SplitTopLevelCommas("a,,b");

    ASSERT_EQ(pieces.size(), 3u);
    EXPECT_EQ(pieces[1], "");
}

// Unbalanced parentheses are refused.
TEST(SplittingTest, SplitTopLevelCommasThrowsOnUnbalancedParentheses) {
    EXPECT_THROW(mp::SplitTopLevelCommas("(a, b"), ParseError);
}

// Each of the 4 operators is recognised.
TEST(SplittingTest, SplitComparisonsRecognisesEachOperator) {
    EXPECT_EQ(mp::SplitComparisons("x<1").comparators[0], Comparator::LessThan);
    EXPECT_EQ(mp::SplitComparisons("x<=1").comparators[0], Comparator::LessOrEqual);
    EXPECT_EQ(mp::SplitComparisons("x>1").comparators[0], Comparator::GreaterThan);
    EXPECT_EQ(mp::SplitComparisons("x>=1").comparators[0], Comparator::GreaterOrEqual);
}

// A chain gives one more operand than comparators, in order, spaces kept.
TEST(SplittingTest, SplitComparisonsCutsChain) {
    const Chain chain = mp::SplitComparisons("0 < x <= 1");

    ASSERT_EQ(chain.operands.size(), 3u);
    ASSERT_EQ(chain.comparators.size(), 2u);
    EXPECT_EQ(chain.operands[0], "0 ");
    EXPECT_EQ(chain.operands[1], " x ");
    EXPECT_EQ(chain.operands[2], " 1");
    EXPECT_EQ(chain.comparators[0], Comparator::LessThan);
    EXPECT_EQ(chain.comparators[1], Comparator::LessOrEqual);
}

// The '=' of a non-strict operator is not left in the next operand.
TEST(SplittingTest, SplitComparisonsRemovesEqualSign) {
    const Chain chain = mp::SplitComparisons("x>=2");

    ASSERT_EQ(chain.operands.size(), 2u);
    EXPECT_EQ(chain.operands[0], "x");
    EXPECT_EQ(chain.operands[1], "2");
}

// An operator inside parentheses does not cut.
TEST(SplittingTest, SplitComparisonsIgnoresOperatorsInParentheses) {
    const Chain chain = mp::SplitComparisons("f(a<b) < 1");

    ASSERT_EQ(chain.comparators.size(), 1u);
    EXPECT_EQ(chain.operands[0], "f(a<b) ");
    EXPECT_EQ(chain.operands[1], " 1");
}

// A text without comparison operator is refused.
TEST(SplittingTest, SplitComparisonsThrowsWithoutOperator) {
    EXPECT_THROW(mp::SplitComparisons("x + 1"), ParseError);
    EXPECT_THROW(mp::SplitComparisons(""), ParseError);
}

// Unbalanced parentheses are refused.
TEST(SplittingTest, SplitComparisonsThrowsOnUnbalancedParentheses) {
    EXPECT_THROW(mp::SplitComparisons("x < 1)"), ParseError);
}

// Strict operators are false on the boundary, non-strict ones are true.
TEST(SplittingTest, EvaluateComparisonOnBoundary) {
    EXPECT_FALSE(mp::EvaluateComparison(Comparator::LessThan, 1.0, 1.0));
    EXPECT_TRUE(mp::EvaluateComparison(Comparator::LessOrEqual, 1.0, 1.0));
    EXPECT_FALSE(mp::EvaluateComparison(Comparator::GreaterThan, 1.0, 1.0));
    EXPECT_TRUE(mp::EvaluateComparison(Comparator::GreaterOrEqual, 1.0, 1.0));
}

// Off the boundary, each operator gives the expected answer.
TEST(SplittingTest, EvaluateComparisonOffBoundary) {
    EXPECT_TRUE(mp::EvaluateComparison(Comparator::LessThan, 0.0, 1.0));
    EXPECT_FALSE(mp::EvaluateComparison(Comparator::LessThan, 2.0, 1.0));
    EXPECT_TRUE(mp::EvaluateComparison(Comparator::LessOrEqual, 0.0, 1.0));
    EXPECT_FALSE(mp::EvaluateComparison(Comparator::LessOrEqual, 2.0, 1.0));
    EXPECT_TRUE(mp::EvaluateComparison(Comparator::GreaterThan, 2.0, 1.0));
    EXPECT_FALSE(mp::EvaluateComparison(Comparator::GreaterThan, 0.0, 1.0));
    EXPECT_TRUE(mp::EvaluateComparison(Comparator::GreaterOrEqual, 2.0, 1.0));
    EXPECT_FALSE(mp::EvaluateComparison(Comparator::GreaterOrEqual, 0.0, 1.0));
}
