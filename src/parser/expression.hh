#ifndef EXPRESSION_HH
#define EXPRESSION_HH

// One compiled arithmetic expression in x (,y (,z)), callable on a Point<Dim>.
// Wraps tinyexpr, which must be compiled with -DTE_POW_FROM_RIGHT -DTE_NAT_LOG.
// Copies are cheap and share the compiled expression.

#include <array>
#include <cctype>
#include <cmath>
#include <cstddef>
#include <memory>
#include <string>
#include <vector>

#include "parseError.hh"
#include "point.hh"
#include "tinyexpr.h"

namespace mp {

namespace detail {
    // Functions added to tinyexpr's built-ins. Add yours here.
    /*
    inline double fnSign(double a) { 
        return std::isnan(a) ? a : double((a > 0) - (a < 0));
    };

    inline const std::vector<te_variable>& extraFunctions() {
        static const std::vector<te_variable> f = {
            {"sign", reinterpret_cast<const void*>(&fnSign), TE_FUNCTION1 | TE_FLAG_PURE, nullptr},
        };
        return f;
    }
    */
    // Rejects what tinyexpr would accept but this library does not want:
    // comparison characters, and function names without parentheses ("sin x").
    inline void validate(const std::string& s) {

        if (s.find_first_of("<>=!") != std::string::npos) {
            throw ParseError("comparison operators are not allowed here: '" + s + "'");
        }; 

        const std::size_t n = s.size();

        for (std::size_t i = 0; i < n;) {

            const auto belongsToWord = [&](std::size_t k) {
                const unsigned char c = static_cast<unsigned char>(s[k]);
                return std::isalnum(c) || c == '_' || c == '.';
            };

            if (!belongsToWord(i)) { 
                ++i; 
                continue; 
            };

            std::size_t j = i;
            while (j < n && belongsToWord(j)) {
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
} 

template <std::size_t Dim>
class Expression {

    public:

        Expression(const std::string& text) : mImpl(std::make_shared<Impl>()) {

            detail::validate(text);

            static const char* const kNames[] = {"x", "y", "z"};
            std::vector<te_variable> variables;

            for (std::size_t i = 0; i < Dim; ++i) {
                variables.push_back({kNames[i], &mImpl->coords[i], TE_VARIABLE, nullptr});
            };

            /*
            for (const auto& f : detail::extraFunctions()) {
                variables.push_back(f);
            };
            */

            int err = 0;

            mImpl->expr = te_compile(text.c_str(), variables.data(), static_cast<int>(variables.size()), &err);

            if (!mImpl->expr) {
                throw ParseError("syntax error in '" + text + "' near position " + std::to_string(err));
            };
        }   

        double operator()(const Point<Dim>& p) const {

            for (std::size_t i = 0; i < Dim; ++i) {
                mImpl->coords[i] = p[i];
            };

            return te_eval(mImpl->expr);
        }

    private:

        struct Impl {
            std::array<double, Dim> coords{};
            te_expr* expr = nullptr;
            ~Impl() { 
                te_free(expr); 
            }
        };

        std::shared_ptr<Impl> mImpl;
    };

} // namespace mp
#endif