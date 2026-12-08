/**
 * @file integrationError.hpp
 * @brief Base class of every error caused by the user's input.
 */
#ifndef INTEGRATION_ERROR_HPP
#define INTEGRATION_ERROR_HPP

#include <stdexcept>

/**
 * @brief Error caused by the user: invalid formula, parameter, domain,
 *        integral or output file.
 *
 * main catches it and prints its message. Errors that reveal a bug in the
 * program keep the standard exceptions (std::logic_error...) instead.
 * Carries a human-readable message, available through what().
 */
class IntegrationError : public std::runtime_error {
    public:
        using std::runtime_error::runtime_error;
};

#endif // INTEGRATION_ERROR_HPP
