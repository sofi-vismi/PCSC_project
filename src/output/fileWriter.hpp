/**
 * @file fileWriter.hpp
 * @brief Gives the result in a text file.
 */
#ifndef FILE_WRITER_HPP
#define FILE_WRITER_HPP

#include <fstream>
#include <stdexcept>
#include <string>

#include "outputWriter.hpp"

/** @brief Writes the result into a file, replacing its content. */
class FileWriter : public OutputWriter {
public:
    /**
     * @brief Builds a writer for the given file.
     * @param fileName Path of the file to write.
     */
    explicit FileWriter(const std::string& fileName) : mFileName(fileName) {}

    /** @copydoc OutputWriter::giveResult */
    void giveResult(const Config& config, double integral) const override {
        std::ofstream file(mFileName);
        if (!file) {
            throw std::runtime_error("Unable to open '" + mFileName + "'.");
        }
        writeReport(file, config, integral);
    }

private:
    std::string mFileName;  ///< Path of the file to write.
};

#endif // FILE_WRITER_HPP
