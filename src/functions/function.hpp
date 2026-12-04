#ifndef __FUNCTION__HH__
#define __FUNCTION__HH__

#include <array>
#include <cstddef>
#include <string>

/**
 * @brief Represents a mathematical function in DIM dimensions.
 */
template <std::size_t DIM>
class Function {
public:

    Function() = default;

    /**
     * @brief Parses a function from a string.
     */
    void parseFromString(const std::string& expression);

    /**
     * @brief Evaluates the function at a given point.
     */
    double evaluate(const std::array<double, DIM>& x) const;

private:
    // TODO: Store the parsed mathematical expression.
};

#endif // __FUNCTION__HH__