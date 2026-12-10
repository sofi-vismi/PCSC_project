/**
 * @file outputWriter.hpp
 * @brief Abstract base class of every way of giving the result.
 */
#ifndef OUTPUT_WRITER_HPP
#define OUTPUT_WRITER_HPP

#include <ostream>

#include "config.hpp"
#include "integrationError.hpp"

/**
 * @brief Error raised when the result cannot be written.
 *
 * Carries a human-readable message, available through what().
 */
class OutputError : public IntegrationError {
    public:
        using IntegrationError::IntegrationError;
};

/**
 * @brief Gives the result of one integration to the user.
 *
 * OutputWriter knows nothing about the solver: it only receives the
 * parameters of the run and the computed value. Each destination
 * (terminal, file, and later GNUplot, image...) is a derived class.
 */
class OutputWriter {
public:
    /** @brief Virtual destructor. */
    virtual ~OutputWriter() = default;

    /**
     * @brief Gives the result of one integration.
     * @param config Parameters of the run (function, domain, method...).
     * @param integral Computed value of the integral.
     * @throw OutputError If the result cannot be written.
     */
    virtual void giveResult(const Config& config, double integral) const = 0;

protected:
    /**
     * @brief Writes a short report of the run, ending with the integral.
     * @param stream Stream to write into.
     * @param config Parameters of the run.
     * @param integral Computed value of the integral.
     */
    static void writeReport(std::ostream& stream, const Config& config, double integral) {
        stream << "Function : " << config.function << "\n"
               << "Domain   : " << config.domain << "\n"
               << "Mapping  : " << config.mapping << "\n"
               << "Depth    : " << config.depth << "\n"
               << "Integral = " << integral << std::endl;
    }
};

#endif // OUTPUT_WRITER_HPP
