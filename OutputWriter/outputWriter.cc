#include <iostream>
#include <fstream>
#include <string>
#include "function.hh"
#include "domain.hh"

enum class OutputFormat {
    CLI,
    File
};

class OutputWriter {
public:
    OutputWriter(const Function& function, const Domain& domain, double result)
        : function_(function), domain_(domain), result_(result) {}

    void write(OutputFormat outputFormat,
               const std::string& outputFile = "") const {
        switch (outputFormat) {
            case OutputFormat::CLI:
                writeInCLI();
                break;
            case OutputFormat::File:
                if (outputFile.empty()) {
                    std::cerr << "No filename was provided." << std::endl;
                } else {
                    writeInFile(outputFile);
                }
                break;
            default:
                std::cerr << "Unknown output type: "
                          << static_cast<int>(outputFormat) << std::endl;
        }
    }

private:
    const Function& function_;
    const Domain&   domain_;
    double          result_;

    std::string simpleOutput() const {
        return "I = " + std::to_string(result_) + "\n";
    }

    void writeInCLI() const {
        std::cout << simpleOutput();
    }

    void writeInFile(const std::string& outputFile) const {
        std::ofstream file(outputFile);

        if (file.is_open()) {
            file << simpleOutput();
            std::cout << "File written successfully." << std::endl;
        } else {
            std::cerr << "Unable to open file." << std::endl;
        }
    }
};