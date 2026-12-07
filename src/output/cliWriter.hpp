/**
 * @file cliWriter.hpp
 * @brief Gives the result on the terminal.
 */
#ifndef CLI_WRITER_HPP
#define CLI_WRITER_HPP

#include <iostream>
#include <ostream>

#include "outputWriter.hpp"

/** @brief Prints the result on a stream, the standard output by default. */
class CliWriter : public OutputWriter {
public:
    /**
     * @brief Builds a writer printing on the given stream.
     * @param stream Stream to print on; must outlive the writer.
     */
    explicit CliWriter(std::ostream& stream = std::cout) : mStream(stream) {}

    /** @copydoc OutputWriter::giveResult */
    void giveResult(const Config& config, double integral) const override {
        writeReport(mStream, config, integral);
    }

private:
    std::ostream& mStream;  ///< Stream the result is printed on.
};

#endif // CLI_WRITER_HPP
