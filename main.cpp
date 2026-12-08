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
#include "integrationError.hpp"

// Main.
// Exit code: 0 on success, 1 for an error caused by the user's input
// (IntegrationError), 2 for an internal error (a bug in the program).
int main(int argc, char** argv) {

    constexpr std::size_t DIM = 2;

    try {
        // 1. Read configuration, from the command line and an optional config file.
        const Config config = ConfigReader::read(argc, argv, DIM);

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

        // 5. Perform integration and give the result.
        const double result = solver.solve();
        auto output_writer = createOutputWriter(config);
        output_writer->giveResult(config, result);
    }
    catch (const IntegrationError& err) {
        std::cerr << "Error: " << err.what() << std::endl;
        return 1;
    }
    catch (const std::exception& err) {
        std::cerr << "Internal error: " << err.what() << std::endl;
        return 2;
    }

    return 0;
}
