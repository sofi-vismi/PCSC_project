
#ifndef __PROBLEM__HH__
#define __PROBLEM__HH__

#include <vector>
#include <array>
#include <cstddef>

#include "element.hpp"
#include "evalPoint.hpp"
#include "quadMethod.hpp"
#include "geometry.hpp"

/**
 * @brief Represents a quadrature problem on a given geometry.
 *
 * Problem combines a computational geometry and a multidimensional
 * quadrature method to assemble all the evaluation points.
 *
 * @tparam DIM Dimension of the space.
 */
template <std::size_t DIM>
class Problem {
public:

    /**
     * @brief Constructs a problem from a domain and quadrature rules.
     *
     * @param domain Initial computational domain.
     * @param axes One-dimensional quadrature rules.
     */
    Problem(
        const Domain<DIM>& domain,
        const std::array<std::reference_wrapper<const QuadAxis>, DIM>& axes
    )
        : mQuadM(axes),
          mGeom(domain) {
        assembleEvalPoints();
    }

    /**
     * @brief Returns all evaluation points of the problem.
     *
     * @return Constant reference to the evaluation points.
     */
    const std::vector<EvalPoint<DIM>>& getEvalPoints() const {
        return mEvalPoints;
    }

private:

    /**
     * @brief Assembles the evaluation points over the entire geometry.
     *
     * Each element is mapped from the reference hypercube
     * [-1, 1]^DIM to its physical coordinates.
     */
    void assembleEvalPoints() {

        for (const auto& elem : mGeom.getGeometry()) {

            std::vector<EvalPoint<DIM>> points = unit2My(elem);

            mEvalPoints.insert(
                mEvalPoints.end(),
                points.begin(),
                points.end()
            );
        }
    }

    /**
     * @brief Maps quadrature points from the reference element
     * to a physical element.
     *
     * The element is assumed to be an axis-aligned hyperrectangle.
     * The quadrature weights are scaled by the corresponding Jacobian.
     *
     * @param elem Physical element.
     * @return Evaluation points mapped to the physical element.
     */
    std::vector<EvalPoint<DIM>> unit2My(
        const Element<DIM>& elem
    ) const {

        const Point<DIM> a = elem.getMin();
        const Point<DIM> b = elem.getMax();

        const auto& unitPoints = mQuadM.getUnit();

        std::vector<EvalPoint<DIM>> result;
        result.reserve(unitPoints.size());

        // Compute the Jacobian determinant.
        double scaling = 1.0;

        for (std::size_t i = 0; i < DIM; ++i) {
            scaling *= (b[i] - a[i]) / 2.0;
        }

        // Map the reference quadrature points to the physical element.
        for (const auto& unitPoint : unitPoints) {

            std::array<double, DIM> coordinates{};

            for (std::size_t i = 0; i < DIM; ++i) {
                coordinates[i] =
                    (b[i] - a[i]) * unitPoint[i] / 2.0
                    + (b[i] + a[i]) / 2.0;
            }

            const double weight = scaling * unitPoint.getWeight();

            result.emplace_back(coordinates, weight);
        }

        return result;
    }

    /// Multidimensional quadrature method.
    QuadMethod<DIM> mQuadM;

    /// Computational geometry.
    Geometry<DIM> mGeom;

    /// Evaluation points assembled over the entire geometry.
    std::vector<EvalPoint<DIM>> mEvalPoints;
};

#endif // __PROBLEM__HH__
