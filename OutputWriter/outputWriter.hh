#ifndef __OUTPUTWRITER__HH__
#define __OUTPUTWRITER__HH__

#include <iostream>
#include <fstream>
#include <string>
#include <function.hh>
#include <domain.hh>

class OutputWriter {
public:
    OutputWriter(const Function& Function, const Domain& pDomain, const double result);

    void write(const std::string& outputType,
               const std::string& outputFile = "");

private:
    Function* function;
    Domain*   domain;
    double*   result;

    const std::string simpleOutput;

    void writeInCLI();

    void writeInFile(const std::string& outputFile);
}; 

#endif