
#ifndef __SOLVER__HH__
#define __SOLVER__HH__

#include <array>
#include <functional>
#include <cstddef>

#include "function.hpp"
#include "quadAxis.hpp"
#include "problem.hpp"

/**
 * @brief Implements a general multidimensional quadrature solver.
 *
 * The quadrature method can be changed by selecting different
 * one-dimensional quadrature rules along each axis.
 *
 * @tparam DIM Dimension of the problem.
 */
template <std::size_t DIM>
class Solver {
public:

    /**
     * @brief Constructs a solver.
     *
     * @param fun Function to be integrated.
     * @param domain Computational domain.
     * @param axes Quadrature rules associated with each axis.
     */
    Solver(
        const Function<DIM>& fun,
        const Domain<DIM>& domain,
        const std::array<std::reference_wrapper<const QuadAxis>, DIM>& axes,
        const Mapping<DIM>& mapping
    )
    : mFun(fun),
      mProblem(domain, axes), 
      mMap(mapping){}

    /**
     * @brief Computes the integral using the assembled quadrature points.
     *
     * @return Approximation of the integral.
     */
    double solve() const {

        double sum = 0.0;

        for (const auto& point : mProblem.getEvalPoints()) {

            sum += mFun.Evaluate(mMap.mapPoint(point.getCoordinates()))
                   * point.getWeight()
                   * mMap.jacobianDet(point.getCoordinates());
        }

        return sum;
    }

private:

    /// Function to be integrated.
    const Function<DIM>& mFun; 

    /// Problem containing the geometry and quadrature points.
    Problem<DIM> mProblem;

    /// Domain for the map and its jacobian
    const Mapping<DIM>& mMap;
};

#endif // __SOLVER__HH__
