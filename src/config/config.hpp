/**
 * @file config.hpp
 * @brief Enums and struct describing one run of the integrator.
 */
#ifndef CONFIG_HPP
#define CONFIG_HPP

#include <cstddef>
#include <string>
#include <vector>

/** @brief One-dimensional quadrature rule used along every axis. */
enum class Method {
    Midpoint,   ///< Midpoint rule.
    Trapezoid,  ///< Trapezoid rule.
    Cavalieri   ///< Cavalieri-Simpson rule.
};

/** @brief Source of the parameters. */
enum class InputFormat {
    CLI,    ///< Command line only.
    File    ///< Config file given with `-c`, possibly completed on the command line.
};

/** @brief Destination of the written result. */
enum class OutputFormat {
    CLI,    ///< Print on the standard output.
    File    ///< Write into a file.
};

/**
 * @brief All the parameters of one integration, once read and checked.
 *
 * Filled by ConfigReader from the command line and/or a config file.
 * Members without a default are required.
 */
struct Config {
    /// Default maximum refinement depth.
    static constexpr std::size_t kDefaultDepth = 5;
    /// Largest accepted depth: the number of elements can grow by 2^DIM per level.
    static constexpr std::size_t kMaxDepth = 20;

    std::size_t dim = 2;                    ///< Dimension of the problem: 1, 2 or 3.
    InputFormat input = InputFormat::CLI;   ///< Where the parameters were read.
    std::string function;                   ///< Integrand, e.g. `x^2 + y`.
    std::string domain;                     ///< Domain as inequalities, e.g. `0 <= x <= 1, 0 <= y <= 1`.
    std::vector<double> box;                ///< Bounding box `xmin xmax ymin ymax ...`; empty if not given.
    std::vector<std::size_t> cells;         ///< Grid cells per direction (dim values); 1 per direction if not given.
    std::string mapping = "x, y";           ///< Mapping components, separated by commas.
    std::string jacobian = "1";             ///< Determinant of the Jacobian of the mapping.
    Method method = Method::Midpoint;       ///< Quadrature rule.
    std::size_t depth = kDefaultDepth;      ///< Maximum refinement depth of the geometry.
    OutputFormat output = OutputFormat::CLI;///< Where to write the result.
    std::string outputFile;                 ///< File name, required when output is OutputFormat::File.
};

#endif // CONFIG_HPP
