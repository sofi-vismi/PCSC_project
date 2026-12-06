#ifndef PARSE_ERROR_HH
#define PARSE_ERROR_HH

#include <stdexcept>

namespace mp {

class ParseError : public std::runtime_error {
    public:
        using std::runtime_error::runtime_error;
};

}

#endif