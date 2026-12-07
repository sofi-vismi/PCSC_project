/**
 * @file parseError.hpp
 * @brief Exception type thrown when an expression cannot be parsed.
 */
#ifndef PARSE_ERROR_HH
#define PARSE_ERROR_HH

#include <stdexcept>

namespace mp {

/**
 * @brief Error raised for any invalid expression, inequality or syntax.
 *
 * Carries a human-readable message, available through what().
 */
class ParseError : public std::runtime_error {
    public:
        using std::runtime_error::runtime_error;
};

}

#endif //PARSE_ERROR_HH