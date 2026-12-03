#include <iostream>
#include <fstream>
#include <string>
#include <function.hh>
#include <domain.hh>

class OutputWriter {
public:
    OutputWriter(const Function& Function, const Domain& pDomain, const double result)
        : function(Function), domain(Domain), result(result) {}

    void write(const std::string& outputType,
               const std::string& outputFile = "") const {

        if (outputType == "CLI") {
            writeInCLI()
        }
        else if (outputType == "file") {

            if (outputFile == "") {
                std::cerr << "No filename was provided." << std::endl;
                return;
            }
            writeInFile(outputFile)
            
        } else {
            std::cerr << "Unknown output type: " << outputType << std::endl;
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