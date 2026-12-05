
#ifndef __QUADMETHOD__HH__
#define __QUADMETHOD__HH__

#include <vector>
#include <array>
#include <functional>
#include <cstddef>
#include <limits>
#include <stdexcept>

#include "element.hpp"
#include "evalPoint.hpp"
#include "quadAxis.hpp"

/**
 * @brief Builds a multidimensional quadrature rule from one-dimensional rules.
 *
 * QuadMethod combines the quadrature rules defined along each axis
 * to construct the Cartesian product of evaluation points on the
 * reference hypercube [-1, 1]^DIM.
 *
 * The weight associated with each multidimensional point is obtained
 * as the product of the corresponding one-dimensional weights.
 *
 * @tparam DIM Dimension of the space.
 */
template <std::size_t DIM>
class QuadMethod {
public:

    /**
     * @brief Constructs a multidimensional quadrature rule.
     *
     * @param axes Array of references to the quadrature rules
     *             associated with each dimension.
     */
    QuadMethod(
        const std::array<std::reference_wrapper<const QuadAxis>, DIM>& axes
    )
        : mAxes(axes),
          mUnit(assembleUnit()) {}

    /**
     * @brief Returns the multidimensional quadrature points.
     *
     * @return Constant reference to the vector of evaluation points
     *         and their associated weights.
     */
    const std::vector<EvalPoint<DIM>>& getUnit() const {
        return mUnit;
    }

    /**
     * @brief Default destructor.
     */
    ~QuadMethod() = default;

private:

    /**
     * @brief Builds the Cartesian product of the one-dimensional rules.
     *
     * Each multidimensional point is obtained by combining one
     * evaluation point from each axis.
     *
     * Its weight is computed as the product of the corresponding
     * one-dimensional weights.
     *
     * @return Vector containing all multidimensional evaluation points.
     */
    std::vector<EvalPoint<DIM>> assembleUnit() const {

        std::array<std::size_t, DIM> sizes{};
        std::array<std::size_t, DIM> divisors{};

        std::size_t totalPoints = 1;

        // Get the number of points along each axis.
        for (std::size_t i = 0; i < DIM; ++i) {

            const auto& axis = mAxes[i].get();

            const auto& points = axis.getPoints();
            const auto& weights = axis.getWeights();

            if (points.empty() || points.size() != weights.size()) {
                throw std::logic_error(
                    "Invalid quadrature rule: points and weights "
                    "must have the same non-zero size."
                );
            }

            sizes[i] = points.size();

            // Check for size_t overflow.
            if (totalPoints >
                std::numeric_limits<std::size_t>::max() / sizes[i]) {
                throw std::overflow_error(
                    "Too many multidimensional quadrature points."
                );
            }

            totalPoints *= sizes[i];
        }

        // Compute the divisors used to identify each Cartesian index.
        for (std::size_t i = 0; i < DIM; ++i) {

            divisors[i] = 1;

            for (std::size_t j = i + 1; j < DIM; ++j) {
                divisors[i] *= sizes[j];
            }
        }

        // Initialize the multidimensional evaluation points.
        std::vector<EvalPoint<DIM>> unit(totalPoints);

        // Build the Cartesian product.
        for (std::size_t k = 0; k < totalPoints; ++k) {

            double weight = 1.0;

            for (std::size_t i = 0; i < DIM; ++i) {

                const auto& axis = mAxes[i].get();

                const auto& points = axis.getPoints();
                const auto& weights = axis.getWeights();

                // Identify the corresponding one-dimensional index.
                std::size_t idx = (k / divisors[i]) % sizes[i];

                // Set the coordinate along the current axis.
                unit[k].point[i] = points[idx];

                // Multiply the corresponding one-dimensional weight.
                weight *= weights[idx];
            }

            // Assign the multidimensional weight.
            unit[k].weight = weight;
        }

        return unit;
    }

    /// References to the one-dimensional quadrature rules.
    std::array<std::reference_wrapper<const QuadAxis>, DIM> mAxes;

    /// Multidimensional quadrature rule on the reference hypercube.
    std::vector<EvalPoint<DIM>> mUnit;
};

#endif // __QUADMETHOD__HH__
