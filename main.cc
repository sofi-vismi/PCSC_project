
\include <argparse/argparser.hh>
#include <cstdio>
#include <cstdlib>
#include <iostream>
#include <map>
#include <string> 


int main(int argc, char **argv){

  argparse::ArgumentParser program("integrate");

  program.add_argument("-d", "--domain")
    .help("Input domain in the form of intervals or inequalities.")
    .required();
  

    // Add a positional argument
  program.add_argument("-f", "--function")
      .help("Input function as a formula, e. .g x^2+2x.")
      .required();

  program.add_argument("-m", "--method")
      .help("Choose the numerical analysis method that you'd like the integral to be computed with.")
      .default_value("Midpoint");
  
  program.add_argument("-i", "--input")
      .help("The relative link to your input file.")
      .default_value("CLI")
  
  program.add_argument("-o", "--output")
      .help("The way you'd like the output to be displayed/stored. Default : terminal.")
      .default_value("CLI")

  try {
        program.parse_args(argc, argv);
    } catch (const std::exception& err) {
        std::cerr << err.what() << std::endl;
        std::cerr << program;
        std::exit(1);
    }

  // Retrieve arguments
  std::string domainAsString = program.get<std::string>("--domain");
  std::string functionAsString = program.get<std::string>("--function");
  std::string methodAsString = program.get<std::string>("--method");
  std::string inputFormat = program.get<std::string>("--input");
  std::string outputFormat = program.get<std::string>("--output");

  Domain domain = new Domain()
  Function function = new Function()
  Method method = ""
  Solver solver = new Solver(&function, &domain)
  OutputWriter outputWriter = new OutputWriter()

  domain::parseFromString(domainAsString)
  function::parseFromString(functionAsString)
  method = methodAsString

  double result = solver.Solve()
  outputWriter::write(outputFormat)

  return 0;
}