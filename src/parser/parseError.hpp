/**
 * @file parseError.hpp
 * @brief Exception type thrown when an expression cannot be parsed.
 */
#ifndef PARSE_ERROR_HH
#define PARSE_ERROR_HH

#include "integrationError.hpp"

namespace mp {

/**
 * @brief Error raised for any invalid expression, inequality or syntax.
 *
 * Carries a human-readable message, available through what().
 */
class ParseError : public IntegrationError {
    public:
        using IntegrationError::IntegrationError;
};

}

#endif