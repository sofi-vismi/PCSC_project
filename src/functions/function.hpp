#ifndef FUNCTION_HPP
#define FUNCTION_HPP

#include <cstddef>
#include <functional>
#include <string>

#include "expressionParser.hpp"
#include "point.hpp"

/**
 * @brief Represents a mathematical function in DIM dimensions.
 *
 * The function is read from a text such as `x^2 + 4*x*y` and can then be
 * evaluated at any point.
 *
 * @tparam DIM Dimension of the space.
 */
template <std::size_t DIM>
class Function {
public:

    /**
     * @brief Builds an empty function.
     *
     * Needed to store functions in a std::array (see Mapping).
     * Evaluating an empty function throws std::bad_function_call.
     */
    Function() = default;

    /**
     * @brief Builds the function from its formula.
     *
     * @param expression Formula in the variables x, y, z, e.g. `x*y`.
     * @throws mp::ParseError If the formula is invalid.
     */
    explicit Function(const std::string& expression)
        : mExpression(expression),
          mMathFormula(mp::ExpressionParser<DIM>().template parse<mp::FunctionKind>(expression)) {}

    /**
     * @brief Evaluates the function at a given point.
     *
     * @param p Evaluation point.
     * @return Value of the function at @p p.
     */
    double operator()(const Point<DIM>& p) const {
        return mMathFormula(p);
    }

    /**
     * @brief Evaluates the function at a given point, same as operator().
     * @param p Evaluation point.
     * @return Value of the function at @p p.
     */
    double evaluate(const Point<DIM>& p) const { return (*this)(p); }

private:

    /// Formula as given by the user, kept for display.
    std::string mExpression;

    /// Parsed formula.
    std::function<double(const Point<DIM>&)> mMathFormula;
};

#endif // FUNCTION_HPP
