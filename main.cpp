#include <array>
#include <cstddef>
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

// Main.
int main(int argc, char** argv) {

    constexpr std::size_t DIM = 2;

    // 1. Read configuration, from the command line and an optional config file.
    Config config;
    try {
        config = ConfigReader::read(argc, argv, DIM);
    }
    catch (const ConfigError& err) {
        std::cerr << err.what() << std::endl;
        return 1;
    }

    // 2. Create and parse mathematical objects.
    Function<DIM> function;
    Domain<DIM> domain;
    Mapping<DIM> mapping;

    function.parseFromString(config.function);
    domain.parseFromString(config.domain);
    mapping.parseMappingFromString(config.mapping);
    mapping.parseJacobianFromString(config.jacobian);

    // 3. Create quadrature axes, and references to them.
    std::array<std::unique_ptr<QuadAxis>, DIM> axis_objects;
    for (auto& axis : axis_objects) {
        axis = createAxis(config.method);
    }
    auto axes = makeAxisReferences(axis_objects, std::make_index_sequence<DIM>{});

    // 4. Create Geometry, QuadMethod, Problem and Solver.
    Geometry<DIM> geometry(domain);
    geometry.setRecursiveDepth(config.depth);
    QuadMethod quad_method(axes);
    Problem<DIM> problem(geometry, quad_method, mapping);
    Solver<DIM> solver(function, problem);

    // 5. Perform integration and write output.
    const double result = solver.solve();
    auto output_writer = createOutputWriter(config);
    output_writer->giveResult(config, result);
    
    return 0;
}
