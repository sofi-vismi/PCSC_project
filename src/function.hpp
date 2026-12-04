#ifndef __FUNCTION__HH__
#define __FUNCTION__HH__

#include <array>
#include <cstddef>
#include <string>

/**
 * @brief Abstract base class representing a mathematical function.
 *
 * Derived classes implement the parsing and evaluation of
 * different types of mathematical functions.
 *
 * @tparam DIM Dimension of the space.
 */
template <std::size_t DIM>
class Function {
public:

    /**
     * @brief Parses a function from a string representation.
     *
     * @param expression String representing the function.
     */
    virtual void ParseFromString(const std::string& expression) = 0;

    /**
     * @brief Evaluates the function at a given point.
     *
     * @param x Coordinates of the evaluation point.
     * @return Value of the function.
     */
    virtual double Evaluate(
        const std::array<double, DIM>& x
    ) const = 0;

    virtual ~Function() = default;
};

#endif // __FUNCTION__HH__