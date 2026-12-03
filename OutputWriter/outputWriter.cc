#include <iostream>
#include <fstream>
#include <string>
#include <function.hh>
#include <domain.hh>
#include <outputFormat.hh>

class OutputWriter {
public:
    OutputWriter(const Function& Function, const Domain& pDomain, const double result)
        : function(Function), domain(Domain), result(result) {}

    void write(const OutputFormat outputFormat,
               const std::string& outputFile = "") const {

        switch (outputFormat) {
            case outputFormat::CLI: {
                writeInCLI();
                break;
            }
            case outputFormat::File: {
            if (outputFile == "") {
                std::cerr << "No filename was provided." << std::endl;
            } else {
                writeInFile(outputFile);
            };
            break;
            } 
            default: {
                std::cerr << "Unknown output type: " << outputFormat << std::endl;
            }
        }
    }

private:
    Function* function;
    Domain*   domain;
    double*   result;

    const std::string simpleOutput = "I = " + std::to_string(*result) + "\n";

    void writeInCLI() {
        std::cout << simpleOutput;
    }

    void writeInFile(const std::string& outputFile) {
        std::ofstream file(outputFile);

        if (file.is_open()) {
            file << simpleOutput;
            file.close();
            std::cout << "File written successfully." << std::endl;
        } else {
            std::cerr << "Unable to open file." << std::endl;
        }
    }
}; 