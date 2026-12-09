/*  check the config file format: full example, comments, errors with line number
 *  -> unknown key, repeated key, line without '='
 *
 *  check the conversion into a Config: defaults, case, invalid values
 *
 *  check the command line: options, -c with a file, conflict file / command line
 */

#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>

#include "configReader.hpp"

namespace {

// Runs ConfigReader::read on the given arguments, as main would.
Config readArgs(std::vector<std::string> args) {
    args.insert(args.begin(), "integrate");
    std::vector<char*> argv;
    for (auto& arg : args) {
        argv.push_back(arg.data());
    }
    return ConfigReader::read(static_cast<int>(argv.size()), argv.data(), 2);
}

// Returns the message of the ConfigError thrown by f, or "" if none.
template <class F>
std::string errorOf(F f) {
    try {
        f();
    }
    catch (const ConfigError& err) {
        return err.what();
    }
    return "";
}

const char* kExample = R"(# Integral of x^2 + y over the unit square
function  = x^2 + y
domain    = 0 <= x <= 1, 0 <= y <= 1
box       = 0 1 0 1          # bounding box: xmin xmax ymin ymax
mapping   = x, y
jacobian  = 1
method    = Cavalieri        # Midpoint | Trapezoid | Cavalieri
depth     = 6                # maximum refinement depth
output    = CLI              # CLI | File
output_file = result.txt
)";

}

// The example file of the project is read into the expected Config.
TEST(ConfigReaderTest, ReadsFullExample) {
    std::istringstream in(kExample);
    const Config config = ConfigReader::toConfig(ConfigReader::readFile(in), 2);

    EXPECT_EQ(config.function, "x^2 + y");
    EXPECT_EQ(config.domain, "0 <= x <= 1, 0 <= y <= 1");
    EXPECT_EQ(config.box, (std::vector<double>{0.0, 1.0, 0.0, 1.0}));
    EXPECT_EQ(config.mapping, "x, y");
    EXPECT_EQ(config.jacobian, "1");
    EXPECT_EQ(config.method, Method::Cavalieri);
    EXPECT_EQ(config.depth, 6u);
    EXPECT_EQ(config.output, OutputFormat::CLI);
    EXPECT_EQ(config.outputFile, "result.txt");
}

// Comments, blank lines and spaces are ignored.
TEST(ConfigReaderTest, IgnoresCommentsAndSpaces) {
    std::istringstream in("\n# comment\n   \n\tfunction=x # end\r\n");
    const auto values = ConfigReader::readFile(in);

    ASSERT_EQ(values.size(), 1u);
    EXPECT_EQ(values.at("function"), "x");
}

// Missing optional keys take their default value.
TEST(ConfigReaderTest, UsesDefaults) {
    const Config config = ConfigReader::toConfig({{"function", "x"}, {"domain", "0<x<1"}}, 2);

    EXPECT_TRUE(config.box.empty());
    EXPECT_EQ(config.mapping, "x, y");
    EXPECT_EQ(config.jacobian, "1");
    EXPECT_EQ(config.method, Method::Midpoint);
    EXPECT_EQ(config.depth, 5u);
    EXPECT_EQ(config.output, OutputFormat::CLI);
}

// Errors in the file give the line number.
TEST(ConfigReaderTest, RejectsInvalidLines) {
    std::istringstream unknown("function = x\ncolor = red\n");
    std::istringstream repeated("function = x\nfunction = y\n");
    std::istringstream no_equal("function x\n");

    EXPECT_EQ(errorOf([&] { ConfigReader::readFile(unknown); }),
              "Config file, line 2: unknown key 'color'.");
    EXPECT_EQ(errorOf([&] { ConfigReader::readFile(repeated); }),
              "Config file, line 2: key 'function' is given twice.");
    EXPECT_EQ(errorOf([&] { ConfigReader::readFile(no_equal); }),
              "Config file, line 1: missing '='.");
}

// Enum values ignore case; unknown ones are rejected.
TEST(ConfigReaderTest, ParsesEnumsIgnoringCase) {
    EXPECT_EQ(ConfigReader::parseMethod("trapezoid"), Method::Trapezoid);
    EXPECT_EQ(ConfigReader::parseMethod("CAVALIERI"), Method::Cavalieri);
    EXPECT_EQ(ConfigReader::parseOutputFormat("file"), OutputFormat::File);

    EXPECT_THROW(ConfigReader::parseMethod("Simpson"), ConfigError);
    EXPECT_THROW(ConfigReader::parseOutputFormat("Screen"), ConfigError);
}

// Required keys, depth (at most kMaxDepth), box and output file are checked.
TEST(ConfigReaderTest, RejectsInvalidValues) {
    const ConfigReader::Values base{{"function", "x"}, {"domain", "0<x<1"}};
    auto with = [&](const std::string& key, const std::string& value) {
        ConfigReader::Values values = base;
        values[key] = value;
        return values;
    };

    EXPECT_THROW(ConfigReader::toConfig({{"function", "x"}}, 2), ConfigError);
    EXPECT_THROW(ConfigReader::toConfig(with("depth", "-1"), 2), ConfigError);
    EXPECT_THROW(ConfigReader::toConfig(with("depth", "six"), 2), ConfigError);
    EXPECT_THROW(ConfigReader::toConfig(with("depth", "21"), 2), ConfigError);
    EXPECT_THROW(ConfigReader::toConfig(with("depth", "99999999999999999999"), 2), ConfigError);
    EXPECT_EQ(ConfigReader::toConfig(with("depth", "20"), 2).depth, ConfigReader::kMaxDepth);
    EXPECT_THROW(ConfigReader::toConfig(with("box", "0 1 0"), 2), ConfigError);
    EXPECT_THROW(ConfigReader::toConfig(with("box", "0 1 0 a"), 2), ConfigError);
    EXPECT_THROW(ConfigReader::toConfig(with("output", "File"), 2), ConfigError);
}

// Command line options alone, as before the config file existed.
TEST(ConfigReaderTest, ReadsCommandLine) {
    const Config config = readArgs({"-f", "x^2", "-d", "0<x<1, 0<y<1", "-m", "trapezoid",
                                    "--depth", "3", "-b", "0 1 0 1"});

    EXPECT_EQ(config.input, InputFormat::CLI);
    EXPECT_EQ(config.function, "x^2");
    EXPECT_EQ(config.domain, "0<x<1, 0<y<1");
    EXPECT_EQ(config.method, Method::Trapezoid);
    EXPECT_EQ(config.depth, 3u);
    EXPECT_EQ(config.box.size(), 4u);
}

// -c reads the file; a key given in both places is an error.
TEST(ConfigReaderTest, CombinesFileAndCommandLine) {
    const std::string path = "test_config_reader.cfg";
    std::ofstream(path) << "function = x\ndomain = 0<x<1, 0<y<1\n";

    const Config config = readArgs({"-c", path, "-m", "Cavalieri"});
    EXPECT_EQ(config.input, InputFormat::File);
    EXPECT_EQ(config.function, "x");
    EXPECT_EQ(config.method, Method::Cavalieri);

    const std::string message = errorOf([&] { readArgs({"-c", path, "-f", "y"}); });
    EXPECT_NE(message.find("'function' is given both in the config file and on the command line."),
              std::string::npos);

    std::remove(path.c_str());
}

// A missing file and an unknown option are reported, with the usage text.
TEST(ConfigReaderTest, ReportsCommandLineErrors) {
    EXPECT_NE(errorOf([] { readArgs({"-c", "no_such_file.cfg"}); }).find("Unable to open config file"),
              std::string::npos);
    EXPECT_NE(errorOf([] { readArgs({"-f", "x", "-d", "0<x<1", "--colour", "red"}); }).find("Usage:"),
              std::string::npos);
}

// cells: one number for all directions, or one per direction; 1 by default.
TEST(ConfigReaderTest, ParsesCells) {
    const ConfigReader::Values base{{"function", "x"}, {"domain", "0<x<1"}};
    auto with = [&](const std::string& key, const std::string& value) {
        ConfigReader::Values values = base;
        values[key] = value;
        return values;
    };
    EXPECT_EQ(ConfigReader::toConfig(with("cells", "4"), 2).cells, (std::vector<std::size_t>{4, 4}));
    EXPECT_EQ(ConfigReader::toConfig(with("cells", "4 8"), 2).cells, (std::vector<std::size_t>{4, 8}));
    EXPECT_EQ(ConfigReader::toConfig(base, 2).cells, (std::vector<std::size_t>{1, 1}));
    EXPECT_THROW(ConfigReader::toConfig(with("cells", "0"), 2), ConfigError);
    EXPECT_THROW(ConfigReader::toConfig(with("cells", "-1"), 2), ConfigError);
    EXPECT_THROW(ConfigReader::toConfig(with("cells", "four"), 2), ConfigError);
    EXPECT_THROW(ConfigReader::toConfig(with("cells", "1 2 3"), 2), ConfigError);
}


// dim: 1, 2 or 3, read before box and cells; the default mapping follows it.
TEST(ConfigReaderTest, ParsesDimension) {
    const ConfigReader::Values base{{"function", "x"}, {"domain", "0<x<1"}};
    auto with = [&](const std::string& key, const std::string& value) {
        ConfigReader::Values values = base;
        values[key] = value;
        return values;
    };
    EXPECT_EQ(ConfigReader::toConfig(base).dim, 2u);
    ConfigReader::Values values_3d = with("dim", "3");
    values_3d["box"] = "0 1 0 1 0 1";
    const Config config_3d = ConfigReader::toConfig(values_3d);
    EXPECT_EQ(config_3d.dim, 3u);                                   // dim letto
    EXPECT_EQ(config_3d.box.size(), 6u);                            // box accettata con 2·3 numeri
    EXPECT_EQ(config_3d.cells, (std::vector<std::size_t>{1, 1, 1})); // default delle celle in 3D
    EXPECT_EQ(config_3d.mapping, "x, y, z");                        // mapping identità in 3D1, 1, 1}));
    EXPECT_THROW(ConfigReader::toConfig(with("dim", "4")), ConfigError);
    EXPECT_THROW(ConfigReader::toConfig(with("dim", "x")), ConfigError);
}