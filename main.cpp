#include <array>
#include <cstddef>
#include <exception>
#include <iostream>
#include <memory>
#include <utility>

#include "config.hpp"
#include "configReader.hpp"
#include "function.hpp"
#include "domain.hpp"
#include "mapping.hpp"
#include "solver.hpp"
#include "axisFactory.hpp"
#include "outputFactory.hpp"
#include "integrationError.hpp"

// Monomorphisation.
template <std::size_t DIM>
void run(const Config& config){

    // 1. Create and parse mathematical objects.
    Function<DIM> function(config.function);
    Domain<DIM> domain(config.domain, config.box, config.cells);
    Mapping<DIM> mapping(config.mapping, config.jacobian);

    // 2. Create quadrature axes, and references to them.
    std::array<std::unique_ptr<QuadAxis>, DIM> axis_objects;
    for (auto& axis : axis_objects) {
        axis = createAxis(config.method);
    }
    auto axes = makeAxisReferences(axis_objects, std::make_index_sequence<DIM>{});

    // 3. Create Geometry, QuadMethod, Problem and Solver.
    Geometry<DIM> geometry(domain, config.depth);
    QuadMethod quad_method(axes);
    Problem<DIM> problem(geometry, quad_method, mapping);
    Solver<DIM> solver(function, problem);

    // 4. Perform integration and write output.
    const double result = solver.solve();
    auto output_writer = createOutputWriter(config);
    output_writer->giveResult(config, result);
    
}

// Main.
// Exit code: 0 on success, 1 for an error caused by the user's input
// (IntegrationError), 2 for an internal error (a bug in the program).
int main(int argc, char** argv) {

    // 1. Read configuration, from the command line and an optional config file.
    try {
        const Config config = ConfigReader::read(argc, argv);
        
        switch (config.dim) {
            case 1: run<1>(config); break;
            case 2: run<2>(config); break;
            case 3: run<3>(config); break;
            default: throw std::logic_error("Unsupported dimension.");
        }
        return 0;
    }
    catch (const IntegrationError& err) {
        std::cerr << err.what() << std::endl;
        return 1;
    }
    catch (const std::exception& err) { 
        std::cerr << "Error: " << err.what() << std::endl; 
        return 2; 
    }
    
}
