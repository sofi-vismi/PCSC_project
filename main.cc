#include <argparse/argparser.hh>
#include <iostream>
#include <string>
#include <stdexcept>

// Struct to hold parsed configuration
struct Config {
    std::string domainStr;
    std::string functionStr;
    std::string method;
    std::string inputFormat;
    std::string outputFormat;
};

// Factor out argument parsing
Config parseArguments(int argc, char** argv) {
    argparse::ArgumentParser program("integrate");

    program.add_argument("-d", "--domain")
        .help("Input domain in the form of intervals or inequalities.")
        .required();

    program.add_argument("-f", "--function")
        .help("Input function as a formula, e.g. x^2+2x.")
        .required();

    program.add_argument("-m", "--method")
        .help("Choose the numerical analysis method.")
        .default_value(std::string("Midpoint"));
    
    program.add_argument("-i", "--input")
        .help("The relative link to your input file.")
        .default_value(std::string("CLI"));
    
    program.add_argument("-o", "--output")
        .help("The way you'd like the output to be displayed/stored.")
        .default_value(std::string("CLI"));

    try {
        program.parse_args(argc, argv);
    } catch (const std::exception& err) {
        std::cerr << err.what() << std::endl;
        std::cerr << program;
        std::exit(1);
    }

    return {
        program.get<std::string>("--domain"),
        program.get<std::string>("--function"),
        program.get<std::string>("--method"),
        program.get<std::string>("--input"),
        program.get<std::string>("--output")
    };
}

// Factor out object initialization
void initializeObjects(Config& config, Domain& domain, Function& function, Solver& solver, OutputWriter& outputWriter) {
    domain.parseFromString(config.domainStr);
    function.parseFromString(config.functionStr);
    solver.Solve(); // Example: trigger solve
    outputWriter.write(config.outputFormat);
}

int main(int argc, char** argv) {
    // 1. Parse arguments
    Config config = parseArguments(argc, argv);

    // 2. Initialize objects
    Domain domain;
    Function function;
    Solver solver(&function, &domain);
    OutputWriter outputWriter;

    // 3. Initialize objects with parsed config
    initializeObjects(config, domain, function, solver, outputWriter);

    return 0;
}