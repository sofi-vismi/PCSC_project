#ifndef EXPRESSION_PARSER_HH
#define EXPRESSION_PARSER_HH

#include <algorithm>
#include <functional>
#include <string>
#include <vector>

#include "Expression.hh"
#include "Splitting.hh"

namespace mp {

struct Function {};       // "x^2+4*x*y"       -> double(const Point&)
struct Inequalities {};   // "0<x<1, x/2<y<2"  -> bool(const Point&)
// struct Intervals {};   // future

template <class Kind, std::size_t Dim> struct ResultOf;
template <std::size_t Dim> struct ResultOf<Function, Dim> {
    using type = std::function<double(const Point<Dim>&)>;
};
template <std::size_t Dim> struct ResultOf<Inequalities, Dim> {
    using type = std::function<bool(const Point<Dim>&)>;
};

// One elementary inequality "leftHandSide op rightHandSide".
template <std::size_t Dim>
struct Constraint {
    Expression<Dim> leftHandSide, rightHandSide;
    Comparator comparator;
    bool operator()(const Point<Dim>& p) const { 
        return holds(comparator, leftHandSide(p), rightHandSide(p)); 
    }
};

// ---- facade
template <std::size_t Dim>
class ExpressionParser {

    public:
        template <class Kind>
        typename ResultOf<Kind, Dim>::type parse(const std::string& s) const {
            return build(Kind{}, s);
        };

    private:

        typename ResultOf<Function, Dim>::type build(Function, const std::string& s) const {
            if (splitTopLevelCommas(s).size() != 1) {  
                throw ParseError("',' is not allowed in a function: '" + s + "'");
            };
            return Expression<Dim>(s);
        };

        typename ResultOf<Inequalities, Dim>::type build(Inequalities, const std::string& s) const {
            
            std::vector<Constraint<Dim>> constraints;
            
            for (const auto& piece : splitTopLevelCommas(s)) {
                const Chain chain = splitComparisons(piece);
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