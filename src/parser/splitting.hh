#ifndef SPLITTING_HH
#define SPLITTING_HH

// Pure string helpers for inequalities; no maths, no tinyexpr.

#include <string>
#include <vector>

#include "parseError.hh"

namespace mp {

enum class Comparator { 
    LessThan, 
    LessOrEqual, 
    GreaterThan, 
    GreaterOrEqual 
};

struct Chain {
    // "0 < x <= 1" -> operands {"0 ", " x ", " 1"}, comparators {LessThan, LessOrEqual}
    std::vector<std::string> operands;
    std::vector<Comparator> comparators;
};

// "a<b, c>d" -> {"a<b", " c>d"}. Only commas outside parentheses split.
inline std::vector<std::string> splitTopLevelCommas(const std::string& s) {

    std::vector<std::string> output;
    std::string currentPart;
    int depth = 0;

    for (char c : s) {
        if (c == '(') ++depth;
        if (c == ')') --depth;
        if (c == ',' && depth == 0) { 
            output.push_back(currentPart); 
            currentPart.clear(); 
        }
        else currentPart += c;
    }
    output.push_back(currentPart);
    return output;
}

inline Chain splitComparisons(const std::string& s) {

    Chain chain;
    std::string currentPart;
    int depth = 0;

    for (std::size_t i = 0; i < s.size(); ++i) {
        const char c = s[i];
        if (c == '(') ++depth;
        if (c == ')') --depth;
        if (depth == 0 && (c == '<' || c == '>')) {
            // checks if the found operator is a strict inequality or not
            const bool isStrictInequality = !(i + 1 < s.size() && s[i + 1] == '=');
            chain.comparators.push_back(c == '<' ? (isStrictInequality ? Comparator::LessThan : Comparator::LessOrEqual) : (isStrictInequality ? Comparator::GreaterThan : Comparator::GreaterOrEqual));
            chain.operands.push_back(currentPart);
            currentPart.clear();
            if (!isStrictInequality) ++i;
        } else {
            currentPart += c;
        }
    }

    chain.operands.push_back(currentPart);

    if (chain.comparators.empty()) {
        throw ParseError("no comparison operator in '" + s + "'");
    };

    return chain;

}

inline bool holds(Comparator comparator, double a, double b) {   

    switch (comparator) {
        case Comparator::LessThan: return a < b;
        case Comparator::LessOrEqual: return a <= b;
        case Comparator::GreaterThan: return a > b;
        case Comparator::GreaterOrEqual: return a >= b;
    }

    return false;
}

} // namespace mp
#endif