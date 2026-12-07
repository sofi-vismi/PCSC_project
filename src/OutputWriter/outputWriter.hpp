/**
 * @file outputWriter.hpp
 * @brief Declaration of OutputWriter, which prints a computed result.
 */
#ifndef OUTPUT_WRITER_HH
#define OUTPUT_WRITER_HH

#include <string>
#include "function.hpp"
#include "domain.hpp"

/** @brief Destination of the written result. */
enum class OutputFormat {
    CLI,    ///< Print on the standard output.
    File    ///< Write into a file.
};

/**
 * @brief Writes a computed result, either on the command line or in a file.
 *
 * The writer keeps references to the function and the domain: both must
 * outlive the OutputWriter.
 */
class OutputWriter {
public:
    /**
     * @brief Builds a writer for one result.
     * @param function Function the result was computed for.
     * @param domain Domain the result was computed on.
     * @param result Value to write, printed as `I = <result>`.
     */
    OutputWriter(const Function& function, const Domain& domain, double result);

    /**
     * @brief Writes the result in the requested format.
     *
     * Problems (missing file name, unknown format, file that cannot be opened)
     * are reported on the standard error output; nothing is thrown.
     *
     * @param outputFormat Where to write the result.
     * @param outputFile File name, used and required only for OutputFormat::File.
     */
    void Write(OutputFormat outputFormat,
               const std::string& outputFile = "") const;

private:
    const Function& mFunction;  ///< Function the result belongs to.
    const Domain&   mDomain;    ///< Domain the result belongs to.
    double          mResult;    ///< Value to write.

    /** @brief Builds the text to write, in the form `I = <result>` followed by a new line. */
    std::string GetSimpleOutput() const;

    /** @brief Prints the text on the standard output. */
    void WriteInCLI() const;

    /**
     * @brief Writes the text into a file, replacing its content.
     * @param outputFile Path of the file to write.
     */
    void WriteInFile(const std::string& outputFile) const;
};

#endif