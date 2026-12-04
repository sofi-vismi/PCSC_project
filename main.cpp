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

std::unique_ptr<QuadAxis> CreateAxis(const std::string& method) {

    if (method == "Midpoint")
        return std::make_unique<Midpoint>();

    if (method == "Cavalieri")
        return std::make_unique<Cavalieri>();

    if (method == "Trapezoid")
        return std::make_unique<Trapezoid>();

    throw std::invalid_argument("Unknown quadrature method");
}

// --------------------------------------------------
// Build array of references to quadrature axes
// --------------------------------------------------

template <std::size_t DIM, std::size_t... I>
auto MakeAxisReferences(const std::array<std::unique_ptr<QuadAxis>, DIM>& axes, std::index_sequence<I...>) {
    return std::array<std::reference_wrapper<const QuadAxis>, DIM>{
        std::cref(*axes[I])...
    };
}


// --------------------------------------------------
// Main
// --------------------------------------------------

int main(int argc, char** argv) {

    // 1. Read configuration
    Config config = parseArguments(argc, argv);

    constexpr std::size_t DIM = 2;

    // 2. Create mathematical objects
    Function<DIM> function;
    Domain<DIM> domain;

    // 3. Parse input
    function.ParseFromString(config.functionStr);
    domain.ParseFromString(config.domainStr);

    // 4. Create quadrature axes
    std::array<std::unique_ptr<QuadAxis>, DIM> axisObjects;

    for (auto& axis : axisObjects)
        axis = CreateAxis(config.method);

    // 5. Create array of references
    auto axes = MakeAxisReferences(
        axisObjects,
        std::make_index_sequence<DIM>{}
    );

    // 6. Create solver
    Solver<DIM> solver(function, domain, axes);

    // 7. Perform integration
    double result = solver.Solve();

    // 8. Write output
    std::cout << "Integral = " << result << std::endl;

    return 0;
}