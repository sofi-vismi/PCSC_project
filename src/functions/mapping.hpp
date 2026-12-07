#ifndef __MAPPING__HH__
#define __MAPPING__HH__

#include <array>
#include <cstddef>
#include <cmath>
#include <stdexcept>
#include <string>
#include <vector>

#include "function.hpp"
#include "point.hpp"
#include "splitting.hpp"

/**
 * @brief Represents a mapping between two spaces.
 *
 * The class defines the mapping components and the determinant
 * of the associated Jacobian.
 */
template <std::size_t DIM>
class Mapping {

public:

    /**
     * @brief Builds the mapping from its components and its Jacobian.
     *
     * @param mappingExpression DIM formulas separated by commas,
     *                          e.g. `x*cos(y), x*sin(y)`.
     * @param jacobianExpression Determinant of the Jacobian of the
     *                           mapping, e.g. `x`.
     *
     * @throws std::invalid_argument If @p mappingExpression does not have
     *         exactly DIM components.
     * @throws mp::ParseError If a formula is invalid.
     */
    Mapping(const std::string& mappingExpression, const std::string& jacobianExpression)
        : mJacobianDeterminant(jacobianExpression) {

        const std::vector<std::string> components = mp::SplitTopLevelCommas(mappingExpression);

        if (components.size() != DIM) {
            throw std::invalid_argument("The mapping needs " + std::to_string(DIM) + " components separated by commas.");
        }

        for (std::size_t i = 0; i < DIM; ++i) {
            mMapping[i] = Function<DIM>(components[i]);
        }
    }

    /**
     * @brief Maps a point from a space to another.
     *
     * @param x Coordinates of the point to be transformed.
     * @return A point in the mapped space.
     */
    Point<DIM> mapPoint(const Point<DIM>& x) const {
        Point<DIM> res;

        for (std::size_t i = 0; i < DIM; i++)
            res[i] = mMapping[i].evaluate(x);

        return res;
    }

    /**
     * @brief Evaluates the absolute value of the determinant
     *        of the Jacobian at a given point.
     *
     * @param x Coordinates of the evaluation point.
     * @return The absolute value of the Jacobian determinant.
     */
    double jacobianDeterminant(const Point<DIM>& x) const {
        return std::abs(mJacobianDeterminant.evaluate(x));
    }

private:

    /// Array of functions defining the mapping components.
    std::array<Function<DIM>, DIM> mMapping;

    /// Function representing the determinant of the Jacobian.
    Function<DIM> mJacobianDeterminant;
};

#endif // __MAPPING__HH__