/**
 * @file outputFactory.hpp
 * @brief Creates the OutputWriter chosen in a Config.
 */
#ifndef OUTPUT_FACTORY_HPP
#define OUTPUT_FACTORY_HPP

#include <memory>
#include <stdexcept>

#include "config.hpp"
#include "outputWriter.hpp"
#include "cliWriter.hpp"
#include "fileWriter.hpp"

/**
 * @brief Creates the writer selected by config.output.
 * @param config Parameters of the run; config.outputFile is used for OutputFormat::File.
 * @return The writer, owned by the caller.
 * @throw std::invalid_argument If config.output is not a known value.
 */
inline std::unique_ptr<OutputWriter> createOutputWriter(const Config& config) {
    switch (config.output) {
        case OutputFormat::CLI:  return std::make_unique<CliWriter>();
        case OutputFormat::File: return std::make_unique<FileWriter>(config.outputFile);
    }
    throw std::invalid_argument("Unknown output format.");
}

#endif // OUTPUT_FACTORY_HPP
