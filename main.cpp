
#include <argparse/argparse.hpp>

#include <iostream>
#include <string>
#include <stdexcept>
#include <cstdlib>
#include <memory>
#include <array>
#include <functional>
#include <utility>

#include "function.hpp"
#include "domain.hpp"
#include "mapping.hpp"
#include "solver.hpp"
#include "quadAxis.hpp"
#include "midpoint.hpp"
#include "cavalieri.hpp"
#include "trapezoid.hpp"

// Struct to hold parsed configuration.
struct Config {
    std::string domainStr;
    std::string mappingStr;
    std::string jacobianStr;
    std::string functionStr;
    std::string method;
    std::string inputFormat;
    std::string outputFormat;
};

// Parse command-line arguments.
Config parseArguments(int argc, char** argv) {

    argparse::ArgumentParser program("integrate");

    program.add_argument("-d", "--domain")
        .help("Input domain in the form of intervals or inequalities.")
        .required();

    program.add_argument("-t", "--mapping")
        .help("Input the mapping components, separated by commas, e.g. x, y.")
        .default_value(std::string("x, y"));

    program.add_argument("-j", "--jacobian")
        .help("Input the determinant of the Jacobian of the mapping, e.g. 1 or 6*x*y.")
        .default_value(std::string("1"));

    program.add_argument("-f", "--function")
        .help("Input function as a formula, e.g. x^2+2x.")
        .required();

    program.add_argument("-m", "--method")
        .help("Choose the numerical integration method.")
        .default_value(std::string("Midpoint"));

    program.add_argument("-i", "--input")
        .help("The relative link to your input file.")
        .default_value(std::string("CLI"));

    program.add_argument("-o", "--output")
        .help("The way you'd like the output to be displayed/stored.")
        .default_value(std::string("CLI"));

    try {
        program.parse_args(argc, argv);
    }
    catch (const std::exception& err) {
        std::cerr << err.what() << std::endl;
        std::cerr << program;
        std::exit(1);
    }

    return {
        program.get<std::string>("--domain"),
        program.get<std::string>("--mapping"),
        program.get<std::string>("--jacobian"),
        program.get<std::string>("--function"),
        program.get<std::string>("--method"),
        program.get<std::string>("--input"),
        program.get<std::string>("--output")
    };
}

// Create the selected one-dimensional quadrature rule.
std::unique_ptr<QuadAxis> createAxis(const std::string& method) {

    if (method == "Midpoint")
        return std::make_unique<Midpoint>();

    if (method == "Cavalieri")
        return std::make_unique<Cavalieri>();

    if (method == "Trapezoid")
        return std::make_unique<Trapezoid>();

    throw std::invalid_argument("Unknown quadrature method: " + method);
}

// Build an array of references to the quadrature axes.
template <std::size_t DIM, std::size_t... I>
auto makeAxisReferences(
    const std::array<std::unique_ptr<QuadAxis>, DIM>& axes,
    std::index_sequence<I...>
) {
    return std::array<std::reference_wrapper<const QuadAxis>, DIM>{
        std::cref(*axes[I])...
    };
}

// Main.
int main(int argc, char** argv) {

    // 1. Read configuration.
    Config config = parseArguments(argc, argv);

    constexpr std::size_t DIM = 2;

    // 2. Create mathematical objects.
    Function<DIM> function;
    Domain<DIM> domain;
    Mapping<DIM> mapping;


    // 3. Parse input.
    function.parseFromString(config.functionStr);

    domain.parseFromString(config.domainStr);
    mapping.parseMappingFromString(config.mappingStr);
    mapping.parseJacobianFromString(config.jacobianStr);

    // 4. Create quadrature axes.
    std::array<std::unique_ptr<QuadAxis>, DIM> axisObjects;

    for (auto& axis : axisObjects) {
        axis = createAxis(config.method);
    }

    // 5. Create references to the quadrature axes.
    auto axes = makeAxisReferences(
        axisObjects,
        std::make_index_sequence<DIM>{}
    );

    // 6. Create Geometry and QuadMethod.
    Geometry<DIM> geometry(domain);
    QuadMethod quadMethod(axes);
    
    // 7. Create Problem.
    Problem<DIM> problem(geometry, quadMethod, mapping);

    // 8. Create Solver.
    Solver<DIM> solver(function, problem);

    // 9. Perform integration.
    const double result = solver.solve();

    // 10. Write output.
    std::cout << "Integral = " << result << std::endl;

    return 0;
}
