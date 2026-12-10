/**
 * @file configReader.hpp
 * @brief Builds a Config from the command line and an optional config file.
 *
 * Config file format: one `key = value` per line, `#` starts a comment.
 * @code
 * # Integral of x^2 + y over the unit square
 * function  = x^2 + y
 * domain    = 0 <= x <= 1, 0 <= y <= 1
 * method    = Cavalieri        # Midpoint | Trapezoid | Cavalieri
 * @endcode
 *
 * A key may be given either in the file or on the command line, not both.
 */
#ifndef CONFIG_READER_HPP
#define CONFIG_READER_HPP

#include <argparse/argparse.hpp>

#include <algorithm>
#include <array>
#include <cctype>
#include <cstddef>
#include <fstream>
#include <istream>
#include <map>
#include <sstream>
#include <stdexcept>
#include <string>
#include <utility>

#include "config.hpp"
#include "integrationError.hpp"

#ifndef INTEGRATE_VERSION
/** @brief Version string shown by --version; set by CMake, "unknown" otherwise. */
#define INTEGRATE_VERSION "unknown" 
#endif

/**
 * @brief Error raised for any invalid argument, config file or value.
 *
 * Carries a human-readable message, available through what().
 */
class ConfigError : public IntegrationError {
    public:
        using IntegrationError::IntegrationError;
};

/**
 * @brief Reads the parameters of a run from the command line and a config file.
 *
 * Values are first collected as raw `key -> value` strings, from the file
 * (readFile) and from the command line, then merged (mergeValues) and
 * converted into a Config (toConfig).
 */
class ConfigReader {
public:

    /// Largest accepted depth (defined once in Config): the run time roughly doubles with each level.
    static constexpr std::size_t kMaxDepth = Config::kMaxDepth;

    /// Raw values, by config file key.
    using Values = std::map<std::string, std::string>;

    /**
     * @brief Reads the command line and, with `-c`, the config file.
     *
     * `-h/--help` and `-v/--version` print and exit the program.
     *
     * @param argc Argument count, as given to main.
     * @param argv Arguments, as given to main.
     * @param defaultDim Dimension used when dim is not given.
     * @return The checked configuration.
     * @throw ConfigError If an argument, the file or a value is invalid;
     *        the message ends with the usage text.
     */
    static Config read(int argc, char** argv, std::size_t defaultDim = 2) {

        argparse::ArgumentParser program("integrate", INTEGRATE_VERSION);
        addArguments(program);

        try {
            program.parse_args(argc, argv);

            Values file_values;
            const auto path = program.present<std::string>("--config");
            if (path) {
                file_values = readFile(*path);
            }

            Values cli_values;
            for (const auto& [option, key] : kOptions) {
                if (auto value = program.present<std::string>(option)) {
                    cli_values[key] = *value;
                }
            }

            Config config = toConfig(mergeValues(file_values, cli_values), defaultDim);
            config.input = path ? InputFormat::File : InputFormat::CLI;
            return config;
        }
        catch (const std::exception& err) {
            std::ostringstream message;
            message << err.what() << "\n\n" << program;
            throw ConfigError(message.str());
        }
    }

    /**
     * @brief Opens and reads a config file.
     * @param path Path of the file.
     * @return The raw values of the file, by key.
     * @throw ConfigError If the file cannot be opened or is invalid.
     */
    static Values readFile(const std::string& path) {
        std::ifstream file(path);
        if (!file.is_open()) {
            throw ConfigError("Unable to open config file: " + path);
        }
        return readFile(file);
    }

    /**
     * @brief Reads `key = value` lines; `#` starts a comment.
     * @param in Stream to read.
     * @return The raw values, by key.
     * @throw ConfigError On a line without `=`, an unknown or a repeated key.
     */
    static Values readFile(std::istream& in) {
        Values values;
        std::string line;

        for (std::size_t number = 1; std::getline(in, line); ++number) {
            line = trim(line.substr(0, line.find('#')));
            if (line.empty()) {
                continue;
            }

            const std::string where = "Config file, line " + std::to_string(number) + ": ";
            const std::size_t equal_pos = line.find('=');
            if (equal_pos == std::string::npos) {
                throw ConfigError(where + "missing '='.");
            }

            const std::string key = trim(line.substr(0, equal_pos));
            if (!isKnownKey(key)) {
                throw ConfigError(where + "unknown key '" + key + "'.");
            }
            if (!values.emplace(key, trim(line.substr(equal_pos + 1))).second) {
                throw ConfigError(where + "key '" + key + "' is given twice.");
            }
        }
        return values;
    }

    /**
     * @brief Merges the file and command line values.
     * @param fileValues Values read from the config file.
     * @param cliValues Values given on the command line.
     * @return All the values, by key.
     * @throw ConfigError If a key is given in both.
     */
    static Values mergeValues(const Values& fileValues, const Values& cliValues) {
        Values merged = fileValues;
        for (const auto& [key, value] : cliValues) {
            if (!merged.emplace(key, value).second) {
                throw ConfigError("'" + key + "' is given both in the config file and on the command line.");
            }
        }
        return merged;
    }

    /**
     * @brief Converts raw values into a Config, with defaults for missing keys.
     *
     * The key `dim` is read first, because box, cells and the default
     * mapping depend on it.
     *
     * @param values Raw values, by key.
     * @param defaultDim Dimension used when `dim` is not given.
     * @return The parameters of the run.
     * @throw ConfigError If a required key is missing or a value is invalid.
     */
    static Config toConfig(const Values& values, std::size_t defaultDim = 2) {
        Config config;
        const auto dim_entry = values.find("dim");
        config.dim = (dim_entry != values.end()) ? parseDim(dim_entry->second) : defaultDim;
        const std::size_t dim = config.dim;
        config.cells.assign(dim, 1);
        config.mapping = identityMapping(dim);

        for (const char* key : {"function", "domain"}) {
            if (!values.contains(key)) {
                throw ConfigError(std::string("Missing required parameter '") + key + "'.");
            }
        }

        for (const auto& [key, value] : values) {
            if (key == "function")         config.function = value;
            else if (key == "domain")      config.domain = value;
            else if (key == "mapping")     config.mapping = value;
            else if (key == "jacobian")    config.jacobian = value;
            else if (key == "output_file") config.outputFile = value;
            else if (key == "method")      config.method = parseMethod(value);
            else if (key == "output")      config.output = parseOutputFormat(value);
            else if (key == "depth")       config.depth = parseDepth(value);
            else if (key == "box")         config.box = parseBox(value, dim);
            else if (key == "cells")       config.cells = parseCells(value, dim);
        }

        if (config.output == OutputFormat::File && config.outputFile.empty()) {
            throw ConfigError("'output = File' needs 'output_file'.");
        }
        return config;
    }

    /**
     * @brief Parses a method name, case ignored.
     * @param text Name of the method, e.g. "Midpoint".
     * @return The corresponding Method.
     * @throw ConfigError If the name is unknown.
     */
    static Method parseMethod(const std::string& text) {
        const std::string name = toLower(text);
        if (name == "midpoint")  return Method::Midpoint;
        if (name == "trapezoid") return Method::Trapezoid;
        if (name == "cavalieri") return Method::Cavalieri;
        throw ConfigError("Unknown method '" + text + "' (Midpoint | Trapezoid | Cavalieri).");
    }

    /**
     * @brief Parses an output format, case ignored.
     * @param text Name of the format, "CLI" or "File".
     * @return The corresponding OutputFormat.
     * @throw ConfigError If the name is unknown.
     */
    static OutputFormat parseOutputFormat(const std::string& text) {
        const std::string name = toLower(text);
        if (name == "cli")  return OutputFormat::CLI;
        if (name == "file") return OutputFormat::File;
        throw ConfigError("Unknown output '" + text + "' (CLI | File).");
    }

private:

    /// Command line option and config file key of each parameter.
    static constexpr std::array<std::pair<const char*, const char*>, 11> kOptions{{
        {"--dim", "dim"},
        {"--function", "function"},
        {"--domain", "domain"},
        {"--box", "box"},
        {"--cells", "cells"},
        {"--mapping", "mapping"},
        {"--jacobian", "jacobian"},
        {"--method", "method"},
        {"--depth", "depth"},
        {"--output", "output"},
        {"--output-file", "output_file"},
    }};

    /**
     * @brief Declares all the command line options.
     * @param program Parser to which the options are added to.
     */
    static void addArguments(argparse::ArgumentParser& program) {
        program.add_argument("-c", "--config")
            .help("Config file with one 'key = value' per line, e.g. -c examples/polar.cfg");
        program.add_argument("-n", "--dim")
            .help("Dimension of the problem: 1, 2 or 3, e.g. -n 3. Default: 2.");
        program.add_argument("-f", "--function")
            .help("Integrand, e.g. -f \"x^2 + 2*x*y\" (write every '*').");
        program.add_argument("-d", "--domain")
            .help("Inequalities separated by commas, e.g. -d \"0 <= x <= 1, 0 <= y <= x\"");
        program.add_argument("-b", "--box")
            .help("Bounding box 'xmin xmax ymin ymax', e.g. -b \"0 1 0 1\" (negative start: -b \" -1 1 -1 1\").");
        program.add_argument("-g", "--cells")
            .help("Grid cells per direction: one number for all, or one per direction, e.g. -g 8 or -g \"4 8\". Default: 1.");
        program.add_argument("-t", "--mapping")
            .help("Mapping components separated by commas, e.g. -t \"x*cos(y), x*sin(y)\". Default: identity.");
        program.add_argument("-j", "--jacobian")
            .help("Determinant of the Jacobian of the mapping, e.g. -j \"x\". Default: 1.");
        program.add_argument("-m", "--method")
            .help("Midpoint | Trapezoid | Cavalieri, e.g. -m Cavalieri. Default: Midpoint.");
        program.add_argument("-r", "--depth")
            .help("Maximum refinement depth, 0 to 20, e.g. -r 8. Default: 5.");
        program.add_argument("-o", "--output")
            .help("Where to write the result: CLI | File, e.g. -o File. Default: CLI.");
        program.add_argument("--output-file")
            .help("Output file name, required with -o File, e.g. --output-file result.txt");
    }

    /**
     * @brief Checks whether a key is a config file key.
     * @param key Key to check.
     * @return True if @p key is in kOptions.
     */
    static bool isKnownKey(const std::string& key) {
        return std::any_of(kOptions.begin(), kOptions.end(),
                           [&](const auto& option) { return key == option.second; });
    }

    /**
     * @brief Parses the maximum refinement depth.
     * @param text Value to parse.
     * @return An integer between 0 and kMaxDepth.
     * @throw ConfigError If @p text is not such an integer.
     */
    static std::size_t parseDepth(const std::string& text) {
        if (text.empty() || text.size() > 9 || !std::all_of(text.begin(), text.end(),
                                         [](unsigned char c) { return std::isdigit(c); })) {
            throw ConfigError("Invalid depth '" + text + "': expected a non-negative integer.");
        }
        const std::size_t depth = std::stoul(text);
        if (depth > kMaxDepth) {
            throw ConfigError("Depth " + text + " is too large: the maximum is " + std::to_string(kMaxDepth) + ".");
        }
        return depth;
    }

    /**
     * @brief Parses the dimension.
     * @param text Value to parse.
     * @return 1, 2 or 3.
     * @throw ConfigError Otherwise.
     */
    static std::size_t parseDim(const std::string& text) {
        if (text == "1") return 1;
        if (text == "2") return 2;
        if (text == "3") return 3;
        throw ConfigError("Invalid dim '" + text + "': expected 1, 2 or 3.");
    }

    /**
     * @brief Identity mapping in the variables x, y, z.
     * @param dim Dimension of the problem.
     * @return "x", "x, y" or "x, y, z".
     */
    static std::string identityMapping(std::size_t dim) {
        if (dim == 1) return "x";
        if (dim == 2) return "x, y";
        return "x, y, z";
    }
    
    /**
     * @brief Parses the bounding box.
     * @param text `2*dim` numbers separated by spaces: xmin xmax ymin ymax ...
     * @param dim Dimension of the problem.
     * @return The `2*dim` numbers, in order.
     * @throw ConfigError If there are not exactly `2*dim` numbers.
     */
    static std::vector<double> parseBox(const std::string& text, std::size_t dim) {
        std::istringstream stream(text);
        std::vector<double> box;
        for (double value; stream >> value;) {
            box.push_back(value);
        }
        if (!stream.eof() || box.size() != 2 * dim) {
            throw ConfigError("Invalid box '" + text + "': expected " + std::to_string(2 * dim) + " numbers.");
        }
        return box;
    }

    /**
     * @brief Parses the grid cells: one positive integer for all directions, or `dim` of them.
     * @param text Numbers separated by spaces.
     * @param dim Dimension of the problem.
     * @return The number of cells along each direction (`dim` values).
     * @throw ConfigError If a value is not a positive integer or the count is wrong.
     */
    static std::vector<std::size_t> parseCells(const std::string& text, std::size_t dim) {
        std::istringstream stream(text);
        std::vector<std::size_t> cells;
        for (std::string word; stream >> word;) {
            if (word.size() > 6 || !std::all_of(word.begin(), word.end(),
                                     [](unsigned char c) { return std::isdigit(c); })
                || std::stoul(word) == 0) {
                throw ConfigError("Invalid cells '" + text + "': expected positive integers.");
            }
            cells.push_back(std::stoul(word));
        }
        if (cells.size() == 1) {
            const std::size_t n = cells[0];
            cells.assign(dim, n);
        }
        if (cells.size() != dim) {
            throw ConfigError("Invalid cells '" + text + "': expected 1 or " + std::to_string(dim) + " numbers.");
        }
        return cells;
    }

    /**
     * @brief Removes spaces, tabs and carriage returns at both ends.
     * @param text Text to trim.
     * @return The trimmed text, empty if @p text has only blanks.
     */
    static std::string trim(const std::string& text) {
        const std::size_t first = text.find_first_not_of(" \t\r");
        if (first == std::string::npos) {
            return "";
        }
        return text.substr(first, text.find_last_not_of(" \t\r") - first + 1);
    }

    /**
     * @brief Converts a text to lower case.
     * @param text Text to convert (taken by value, then modified).
     * @return @p text in lower case.
     */
    static std::string toLower(std::string text) {
        std::transform(text.begin(), text.end(), text.begin(),
                       [](unsigned char c) { return std::tolower(c); });
        return text;
    }
};

#endif // CONFIG_READER_HPP
