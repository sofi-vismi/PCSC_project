#ifndef __MAPPING__HH__
#define __MAPPING__HH__

#include <array>
#include <cstddef>
#include <cmath>
#include <string>

#include "function.hpp"
#include "point.hpp"

/**
 * @brief Represents a mapping between two spaces.
 *
 * The class defines the mapping components and the determinant
 * of the associated Jacobian.
 */
template <std::size_t DIM>
class Mapping {

public:

    // Constructor
    Mapping() = default;

    /**
     * @brief Maps a point from a space to another.
     *
     * @param x Coordinates of the point to be transformed.
     * @return A point in the mapped space.
     */
    Point<DIM> mapPoint(const std::array<double, DIM>& x) const {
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
    double jacobianDeterminant(const std::array<double, DIM>& x) const {
        return std::abs(mJacobianDeterminant.evaluate(x));
    }

    /**
     * @brief Parses the mapping definition from a string.
     *
     * @param mappingExpression String describing the mapping from the
     *                          original domain to the transformed domain.
     */
    void parseMappingFromString(const std::string& mappingExpression){

    }

    /**
     * @brief Parses the Jacobian determinant from a string.
     *
     * @param jacobianExpression String describing the determinant
     *                           of the Jacobian of the mapping.
     */
    void parseJacobianFromString(const std::string& jacobianExpression){

    }

private:

    /// Array of functions defining the mapping components.
    std::array<Function<DIM>, DIM> mMapping;

    /// Function representing the determinant of the Jacobian.
    Function<DIM> mJacobianDeterminant;
};

#endif // __MAPPING__HH__