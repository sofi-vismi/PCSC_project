/**
 * @file expressionParser.hpp
 * @brief Turns text into callable objects: functions and inequality systems.
 *
 * The kind of object to build is chosen with a tag type (FunctionKind,
 * InequalitiesKind). Tags are used instead of an enum so that each kind
 * is selected by plain overload resolution, and a new kind (for example
 * intervals) only needs a new tag, a ResultOf specialisation and a Build overload.
 *
 * Usage:
 * @code
 * mp::ExpressionParser<2> parser;
 * auto f = parser.Parse<mp::FunctionKind>("x^2+4*x*y");
 * auto inside = parser.Parse<mp::InequalitiesKind>("0<x<1, x/2<y<2");
 * @endcode
 */
#ifndef EXPRESSION_PARSER_HPP
#define EXPRESSION_PARSER_HPP

#include <algorithm>
#include <functional>
#include <string>
#include <vector>

#include "expression.hpp"
#include "splitting.hpp"

namespace mp {

/** @brief Tag: parse a function, e.g. `"x^2+4*x*y"`, into `double(const Point&)`. */
struct FunctionKind {};

/** @brief Tag: parse inequalities, e.g. `"0<x<1, x/2<y<2"`, into `bool(const Point&)`. */
struct InequalitiesKind {};
// struct IntervalsKind {};   // future

/**
 * @brief Maps a parsing tag to the type returned by ExpressionParser::Parse().
 * @tparam Kind Parsing tag (FunctionKind or InequalitiesKind).
 * @tparam Dim Number of variables.
 */
template <class Kind, std::size_t Dim> struct ResultOf;

/** @brief A parsed function is a `std::function` returning a `double`. */
template <std::size_t Dim> struct ResultOf<FunctionKind, Dim> {
    using type = std::function<double(const Point<Dim>&)>;
};

/** @brief Parsed inequalities are a `std::function` returning a `bool`. */
template <std::size_t Dim> struct ResultOf<InequalitiesKind, Dim> {
    using type = std::function<bool(const Point<Dim>&)>;
};

/**
 * @brief One elementary inequality `leftHandSide comparator rightHandSide`.
 * @tparam Dim Number of variables.
 */
template <std::size_t Dim>
struct Constraint {
    Expression<Dim> leftHandSide, rightHandSide;    ///< Both sides of the inequality.
    Comparator comparator;                          ///< Operator between the two sides.

    /**
     * @brief Checks the inequality at a point.
     * @param p Point where both sides are evaluated.
     * @return true if the inequality holds at @p p.
     */
    bool operator()(const Point<Dim>& p) const { 
        return EvaluateComparison(comparator, leftHandSide(p), rightHandSide(p)); 
    }
};

/**
 * @brief Facade that parses text into functions or inequality systems.
 * @tparam Dim Number of variables (1 to 3).
 */
template <std::size_t Dim>
class ExpressionParser {

    public:
        /**
         * @brief Parses a text according to a tag.
         *
         * @tparam Kind FunctionKind (result: `double(const Point&)`) or
         *         InequalitiesKind (result: `bool(const Point&)`).
         * @param s Text to parse.
         * @return A callable object, see ResultOf.
         * @throws ParseError If the text is invalid for the requested kind.
         */
        template <class Kind>
        typename ResultOf<Kind, Dim>::type Parse(const std::string& s) const {
            return Build(Kind{}, s);
        };

    private:

        /**
         * @brief Builds a function from an expression text.
         * @param s Expression, for example `"x^2+4*x*y"`.
         * @return The function evaluating the expression.
         * @throws ParseError If @p s contains a top-level comma, has
         *         unbalanced parentheses or is invalid.
         */
        typename ResultOf<FunctionKind, Dim>::type Build(FunctionKind, const std::string& s) const {
            if (SplitTopLevelCommas(s).size() != 1) {  
                throw ParseError("',' is not allowed in a function: '" + s + "'");
            };
            return Expression<Dim>(s);
        };

        /**
         * @brief Builds a membership test from a system of inequalities.
         *
         * Pieces separated by top-level commas must all hold, and a chain such
         * as `a<b<c` is read as `a<b` and `b<c`.
         *
         * @param s Inequalities, for example `"0<x<1, x/2<y<2"`.
         * @return A function returning true where every inequality holds.
         * @throws ParseError If a piece has no comparison operator, if the
         *         parentheses are unbalanced or if a side is invalid.
         */
        typename ResultOf<InequalitiesKind, Dim>::type Build(InequalitiesKind, const std::string& s) const {
            
            std::vector<Constraint<Dim>> constraints;
            
            for (const auto& piece : SplitTopLevelCommas(s)) {
                const Chain chain = SplitComparisons(piece);
                for (std::size_t i = 0; i < chain.comparators.size(); ++i) {  // "a<b<c" -> a<b and b<c
                    constraints.push_back({
                        Expression<Dim>(chain.operands[i]),
                        Expression<Dim>(chain.operands[i + 1]), 
                        chain.comparators[i]
                    });
                };
            };

            return [constraints](const Point<Dim>& p) {
                return std::all_of(
                    constraints.begin(), 
                    constraints.end(),
                    [&p](const Constraint<Dim>& c) { 
                        return c(p); 
                    }
                );
            };
        }
    };

} // namespace mp
#endif