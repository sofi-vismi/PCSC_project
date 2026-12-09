/**
 * @file splitting.hpp
 * @brief Pure string helpers used to cut inequalities into elementary pieces.
 *
 * No maths and no tinyexpr here: these functions only manipulate text.
 */
#ifndef SPLITTING_HPP
#define SPLITTING_HPP

#include <string>
#include <vector>

#include "parseError.hpp"

namespace mp {

/** @brief The four comparison operators supported in inequalities. */
enum class Comparator { 
    LessThan,        ///< `<`
    LessOrEqual,     ///< `<=`
    GreaterThan,     ///< `>`
    GreaterOrEqual   ///< `>=`
};

/**
 * @brief A chained inequality cut into its operands and its operators.
 *
 * `"0 < x <= 1"` gives operands `{"0 ", " x ", " 1"}` and
 * comparators `{LessThan, LessOrEqual}`. There is always exactly one more
 * operand than comparators.
 */
struct Chain {
    std::vector<std::string> operands;      ///< Text between the comparison operators.
    std::vector<Comparator> comparators;    ///< Operators found, in order of appearance.
};

/**
 * @brief Checks that the parentheses of a text are balanced.
 *
 * @param s Text to check.
 * @throws ParseError If a `)` has no matching `(`, or a `(` is never closed.
 */
inline void CheckParentheses(const std::string& s) {

    int depth = 0;

    for (char c : s) {
        if (c == '(') ++depth;
        if (c == ')') --depth;
        if (depth < 0) {
            throw ParseError("unbalanced parentheses in '" + s + "': ')' without matching '('");
        };
    }

    if (depth != 0) {
        throw ParseError("unbalanced parentheses in '" + s + "': missing ')'");
    };
}

/**
 * @brief Splits a string at the commas that are not inside parentheses.
 *
 * `"a<b, c>d"` gives `{"a<b", " c>d"}`. A comma inside parentheses, such as
 * in `"f(a,b)"`, does not split.
 *
 * @param s Text to split.
 * @return The pieces, in order. A string without top-level comma gives one piece.
 * @throws ParseError If the parentheses of @p s are not balanced.
 */
inline std::vector<std::string> SplitTopLevelCommas(const std::string& s) {

    CheckParentheses(s);

    std::vector<std::string> output;
    std::string current_part;
    int depth = 0;

    for (char c : s) {
        if (c == '(') ++depth;
        if (c == ')') --depth;
        if (c == ',' && depth == 0) { 
            output.push_back(current_part); 
            current_part.clear(); 
        }
        else current_part += c;
    }
    output.push_back(current_part);
    return output;
}

/**
 * @brief Cuts one chained inequality at its comparison operators.
 *
 * Only operators outside parentheses are considered.
 *
 * @param s One inequality, possibly chained (for example `"0<x<=1"`).
 * @return The operands and the comparators found.
 * @throws ParseError If @p s contains no comparison operator, or if its
 *         parentheses are not balanced.
 */
inline Chain SplitComparisons(const std::string& s) {

    CheckParentheses(s);

    Chain chain;
    std::string current_part;
    int depth = 0;

    for (std::size_t i = 0; i < s.size(); ++i) {
        const char c = s[i];
        if (c == '(') ++depth;
        if (c == ')') --depth;
        if (depth == 0 && (c == '<' || c == '>')) {
            // checks if the found operator is a strict inequality or not
            const bool is_strict_inequality = !(i + 1 < s.size() && s[i + 1] == '=');
            chain.comparators.push_back(c == '<' ? (is_strict_inequality ? Comparator::LessThan : Comparator::LessOrEqual) : (is_strict_inequality ? Comparator::GreaterThan : Comparator::GreaterOrEqual));
            chain.operands.push_back(current_part);
            current_part.clear();
            if (!is_strict_inequality) ++i;
        } else {
            current_part += c;
        }
    }

    chain.operands.push_back(current_part);

    if (chain.comparators.empty()) {
        throw ParseError("no comparison operator in '" + s + "'");
    };

    return chain;

}

/**
 * @brief Applies a comparison operator to two numbers.
 *
 * @param comparator Operator to apply.
 * @param a Left-hand value.
 * @param b Right-hand value.
 * @return The truth value of `a <comparator> b`.
 */
inline bool EvaluateComparison(Comparator comparator, double a, double b) {   

    switch (comparator) {
        case Comparator::LessThan: return a < b;
        case Comparator::LessOrEqual: return a <= b;
        case Comparator::GreaterThan: return a > b;
        case Comparator::GreaterOrEqual: return a >= b;
    }

    return false;
}

} // namespace mp
#endif //SPLITTING_HPP