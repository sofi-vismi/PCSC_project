#ifndef FUNCTION_HH
#define FUNCTION_HH

#include <cstddef>
#include <functional>
#include <string>
#include <type_traits>
#include <utility>

#include "expressionParser.hpp"

/**
 * @brief Represents a mathematical function in DIM dimensions.
 */
template <std::size_t DIM>
class Function {
public:                     // assumption: Point is templated on DIM
    using FuncType  = std::function<double(const Point<DIM>&)>;

    Function() = default;

    explicit Function(const std::string& e)
        : expression(e), mathFormula(parseFromString(e)) {}

    /**
     * @brief Parses a function from a string.
     */
    static FuncType parseFromString(const std::string& expression) {
        mp::ExpressionParser<DIM> parser;
        auto f = parser.template parse<mp::FunctionKind>(expression);

        static_assert(std::is_same_v<decltype(f), FuncType>,
                      "Parser must return std::function<double(const Point&)>");
        return f;
    }

    /**
     * @brief Evaluates the function at a given point.
     */
    double operator()(const Point<DIM>& p) const {
        return mathFormula(p);
    }

    double evaluate(const Point<DIM>& p) const { return (*this)(p); }

private:
    std::string expression;
    FuncType    mathFormula;
};

#endif // FUNCTION_HH