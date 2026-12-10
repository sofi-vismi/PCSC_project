
#ifndef PROBLEM_HPP
#define PROBLEM_HPP

#include <vector>
#include <array>
#include <cstddef>
#include <cassert>

#include "element.hpp"
#include "evalPoint.hpp"
#include "quadMethod.hpp"
#include "geometry.hpp"
#include "mapping.hpp"
#include "integrationError.hpp"

/**
 * @brief Error raised when the integral cannot be computed: no evaluation
 *        point inside the domain, or a result that is not finite.
 *
 * Carries a human-readable message, available through what().
 */
class SolverError : public IntegrationError {
    public:
        using IntegrationError::IntegrationError;
};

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
     * @brief Constructs a problem and assembles its evaluation points.
     *
     * @param geom Subdivided geometry whose elements are integrated (referenced, must outlive the Problem).
     * @param quadM Multidimensional quadrature rule on [-1, 1]^DIM.
     * @param mapping Change of variables applied to every evaluation point.
     * @throws SolverError If no evaluation point is found.
     */
    Problem(
        const Geometry<DIM>& geom,
        const QuadMethod<DIM>& quadM,
        const Mapping<DIM>& mapping
    )
        : mQuadM(quadM),
          mGeom(geom),
          mMap(mapping) {
        assembleEvalPoints();

        // Check if we have no valid elements
        if (mEvalPoints.size() == 0)
            throw SolverError("No valid evaluation points have been found.");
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
            mapMyPoints(points);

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
    std::vector<EvalPoint<DIM>> unit2My(const Element<DIM>& elem) const {

        const Point<DIM> a = elem.getMin();
        const Point<DIM> b = elem.getMax();

        // Affine map from [-1, 1]^DIM to [a, b]: x = center + halfSize * u.
        const Point<DIM> halfSize = (b - a) / 2.0;
        const Point<DIM> center = (b + a) / 2.0;

        // Determinant of the affine map, constant over the element.
        double scaling = 1.0;
        for (std::size_t i = 0; i < DIM; ++i) {
            scaling *= halfSize[i];
        }

        // Check for zero volume elements
        assert(scaling > 0.0);

        const auto& unitPoints = mQuadM.getUnit();

        // Allocate once, with the final size, then fill in place.
        std::vector<EvalPoint<DIM>> res(unitPoints.size());

        for (std::size_t k = 0; k < unitPoints.size(); ++k) {
            const EvalPoint<DIM>& u = unitPoints[k];
            for (std::size_t i = 0; i < DIM; ++i) {
                res[k].point[i] = center[i] + halfSize[i] * u.point[i];
            }
            res[k].weight = scaling * u.weight;
        }

        return res;
    }

    /**
     * @brief Maps my eval point from my given domain to their space 
     *
     * The quadrature weights are scaled by the corresponding Jacobian.
     *
     * @param points Evaluation points, mapped and re-weighted in place.
     */
    void mapMyPoints(std::vector<EvalPoint<DIM>>& points) const {
        for (auto& p : points) {
            // The Jacobian is evaluated at the point before mapping it.
            /*
            p.weight *= mMap.jacobianDeterminant(p.point.getCoordinates());
            p.point = mMap.mapPoint(p.point.getCoordinates());
            */
            
            p.weight *= mMap.jacobianDeterminant(p.point);
            p.point = mMap.mapPoint(p.point);
        }
    }

    /// Multidimensional quadrature method.
    QuadMethod<DIM> mQuadM;

    /// Computational geometry.
    const Geometry<DIM>& mGeom;

    /// Mapping over different space
    Mapping<DIM> mMap;

    /// Evaluation points assembled over the entire geometry.
    std::vector<EvalPoint<DIM>> mEvalPoints;
};

#endif // PROBLEM_HPP
