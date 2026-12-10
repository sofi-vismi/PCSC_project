/**
 * @file expression.hpp
 * @brief One compiled arithmetic expression in x (,y (,z)), callable on a Point.
 *
 * Wraps tinyexpr, which must be compiled with `-DTE_POW_FROM_RIGHT -DTE_NAT_LOG`.
 * Each copy owns its own compiled expression and coordinates, so different
 * copies can be evaluated from different threads at the same time.
 * A single object must still not be evaluated from several threads at once.
 */
#ifndef EXPRESSION_HPP
#define EXPRESSION_HPP

#include <array>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <memory>
#include <string>
#include <utility>
#include <vector>

#include "parseError.hpp"
#include "point.hpp"

// tinyexpr is a C library: its header uses a flexible array member, which is
// valid C but not ISO C++. Silence -Wpedantic for that header only.
#pragma GCC diagnostic push
#pragma GCC diagnostic ignored "-Wpedantic"
#include "tinyexpr.h"
#pragma GCC diagnostic pop

/** @brief Namespace of the expression-parsing library. */
namespace mp {

/**
 * @brief A compiled arithmetic expression in the variables x, y and z.
 *
 * Only the first DIM variables (x, then y, then z) are available. The
 * expression is checked and compiled at construction, then evaluated at a
 * Point with operator().
 *
 * @tparam DIM Number of variables (1 to 3).
 */
template <std::size_t DIM>
class Expression {

    public:

        /**
         * @brief Compiles an expression.
         * @param text Arithmetic expression, for example `"x^2+4*x*y"`.
         * @throws ParseError If the text is invalid (see compile()).
         */
        Expression(const std::string& text) : mText(text), mpImpl(compile(text)) {}

        /**
         * @brief Copy constructor: recompiles the stored text.
         *
         * The copy has its own coordinates, so it can be used in another
         * thread independently of the original.
         * @param other Expression to copy.
         */
        Expression(const Expression& other) : mText(other.mText), mpImpl(compile(other.mText)) {}

        /**
         * @brief Copy assignment: recompiles the text of @p other.
         * @param other Expression to copy.
         * @return This object.
         */
        Expression& operator=(const Expression& other) {
            if (this != &other) {
                std::unique_ptr<Impl> p_new_impl = compile(other.mText);
                mpImpl = std::move(p_new_impl);
                mText = other.mText;
            };
            return *this;
        }

        /** @brief Move constructor (cheap: the compiled data stays where it is). */
        Expression(Expression&&) noexcept = default;

        /** @brief Move assignment (cheap). */
        Expression& operator=(Expression&&) noexcept = default;

        /**
         * @brief Evaluates the expression at a point.
         * @param p Point whose coordinates replace x, y, z.
         * @return The value of the expression at @p p.
         */
        double operator()(const Point<DIM>& p) const {

            for (std::size_t i = 0; i < DIM; ++i) {
                mpImpl->coords[i] = p[i];
            };

            return te_eval(mpImpl->pExpr);
        }

    private:

        /**
         * @brief Variable values and compiled tinyexpr expression.
         *
         * Heap-allocated: tinyexpr binds the addresses of coords at compile
         * time, so this object must never move in memory. Not copyable.
         */
        struct Impl {
            std::array<double, DIM> coords{};   ///< Current value of x, y, z, read by tinyexpr.
            te_expr* pExpr = nullptr;           ///< Compiled expression, owned by this object.
            Impl() = default;
            Impl(const Impl&) = delete;
            Impl& operator=(const Impl&) = delete;
            ~Impl() { 
                te_free(pExpr); 
            }
        };

        /**
         * @brief Validates and compiles an expression text.
         * @param text Expression to compile.
         * @return A new Impl holding the compiled expression.
         * @throws ParseError If the text is rejected by validate() or
         *         has a syntax error (the message gives the position).
         */
        static std::unique_ptr<Impl> compile(const std::string& text) {

            validate(text);

            std::unique_ptr<Impl> p_impl(new Impl());

            static const char* const coordinate_names[] = {"x", "y", "z"};
            std::vector<te_variable> variables;

            for (std::size_t i = 0; i < DIM; ++i) {
                variables.push_back({coordinate_names[i], &p_impl->coords[i], TE_VARIABLE, nullptr});
            };

            /*
            for (const auto& f : GetExtraFunctions()) {
                variables.push_back(f);
            };
            */

            int error_position = 0;

            p_impl->pExpr = te_compile(text.c_str(), variables.data(), static_cast<int>(variables.size()), &error_position);

            if (!p_impl->pExpr) {
                throw ParseError("syntax error in '" + text + "' near position " + std::to_string(error_position));
            };

            return p_impl;
        }

        /**
         * @brief Rejects what tinyexpr would accept but this library does not want.
         *
         * Forbidden: comparison characters (`<`, `>`, `=`, `!`) and function names
         * written without parentheses (`"sin x"`). The constant `pi` and
         * single-letter variables are allowed.
         *
         * @param s Expression text to check.
         * @throws ParseError If the text contains a comparison character or an
         *         identifier that is not followed by an opening parenthesis.
         */
        static void validate(const std::string& s) {

            if (s.find_first_of("<>=!") != std::string::npos) {
                throw ParseError("comparison operators are not allowed here: '" + s + "'");
            }; 

            const std::size_t n = s.size();

            for (std::size_t i = 0; i < n;) {

                const auto belongs_to_word = [&](std::size_t k) {
                    const unsigned char c = static_cast<unsigned char>(s[k]);
                    return std::isalnum(c) || c == '_' || c == '.';
                };

                if (!belongs_to_word(i)) { 
                    ++i; 
                    continue; 
                };

                std::size_t j = i;
                while (j < n && belongs_to_word(j)) {
                    ++j;           
                };

                const std::string word = s.substr(i, j - i);

                if (std::isalpha(static_cast<unsigned char>(word[0])) && word.size() > 1 && word != "pi") {
                    std::size_t k = j;
                    while (k < n && std::isspace(static_cast<unsigned char>(s[k]))) {
                        ++k;
                    };

                    if (k >= n || s[k] != '(')
                        throw ParseError("unknown identifier '" + word + "' (functions need parentheses)");
                }
                i = j;
            }
        }

        // Functions added to tinyexpr's built-ins. Add yours here.
        /*
        static double ComputeSign(double a) { 
            return std::isnan(a) ? a : double((a > 0) - (a < 0));
        };

        static const std::vector<te_variable>& GetExtraFunctions() {
            static const std::vector<te_variable> f = {
                {"sign", reinterpret_cast<const void*>(&ComputeSign), TE_FUNCTION1 | TE_FLAG_PURE, nullptr},
            };
            return f;
        }
        */

        std::string mText;              ///< Source text, kept to recompile on copy.
        std::unique_ptr<Impl> mpImpl;   ///< Compiled expression and its variables.
    };

} // namespace mp
#endif