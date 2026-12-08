#include <gtest/gtest.h>

#include <cstdio>
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <string>

#include "cliWriter.hpp"
#include "fileWriter.hpp"
#include "outputFactory.hpp"

namespace {

Config makeConfig() {
    Config config;
    config.function = "x*y";
    config.domain = "0 <= x <= 1, 0 <= y <= 1";
    return config;
}

} // namespace

// The terminal writer prints the integral on its stream.
TEST(OutputWriter, CliWriterPrintsIntegral) {
    std::ostringstream stream;
    CliWriter writer(stream);
    writer.giveResult(makeConfig(), 0.25);
    EXPECT_NE(stream.str().find("Function : x*y"), std::string::npos);
    EXPECT_NE(stream.str().find("Integral = 0.25"), std::string::npos);
}

// The file writer writes the same report into its file.
TEST(OutputWriter, FileWriterWritesFile) {
    const std::string file_name = "test_output_writer.txt";
    FileWriter(file_name).giveResult(makeConfig(), 0.25);

    std::ifstream file(file_name);
    std::stringstream content;
    content << file.rdbuf();
    EXPECT_NE(content.str().find("Integral = 0.25"), std::string::npos);
    std::remove(file_name.c_str());
}

// A file that cannot be opened is an error.
TEST(OutputWriter, FileWriterThrowsOnBadPath) {
    FileWriter writer("no_such_dir/result.txt");
    EXPECT_THROW(writer.giveResult(makeConfig(), 0.25), std::runtime_error);
}

// The factory follows config.output.
TEST(OutputWriter, FactoryFollowsConfig) {
    Config config = makeConfig();
    EXPECT_NE(dynamic_cast<CliWriter*>(createOutputWriter(config).get()), nullptr);
    config.output = OutputFormat::File;
    config.outputFile = "result.txt";
    EXPECT_NE(dynamic_cast<FileWriter*>(createOutputWriter(config).get()), nullptr);
}
