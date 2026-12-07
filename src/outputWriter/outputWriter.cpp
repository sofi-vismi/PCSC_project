/**
 * @file outputWriter.cpp
 * @brief Implementation of OutputWriter (documented in outputWriter.hpp).
 */
#include "outputWriter.hpp"

#include <iostream>
#include <fstream>

OutputWriter::OutputWriter(const Function& function, const Domain& domain, double result)
    : mFunction(function), mDomain(domain), mResult(result) {}

void OutputWriter::Write(OutputFormat outputFormat,
                         const std::string& outputFile) const {
    switch (outputFormat) {
        case OutputFormat::CLI:
            WriteInCLI();
            break;
        case OutputFormat::File:
            if (outputFile.empty()) {
                std::cerr << "No filename was provided." << std::endl;
            } else {
                WriteInFile(outputFile);
            }
            break;
        default:
            std::cerr << "Unknown output type: "
                      << static_cast<int>(outputFormat) << std::endl;
    }
}

std::string OutputWriter::GetSimpleOutput() const {
    return "I = " + std::to_string(mResult) + "\n";
}

void OutputWriter::WriteInCLI() const {
    std::cout << GetSimpleOutput();
}

void OutputWriter::WriteInFile(const std::string& outputFile) const {
    std::ofstream file(outputFile);

    if (file.is_open()) {
        file << GetSimpleOutput();
        std::cout << "File written successfully." << std::endl;
    } else {
        std::cerr << "Unable to open file." << std::endl;
    }
}