
#ifndef __SOLVER__HH__
#define __SOLVER__HH__

#include <array>
#include <functional>
#include <cstddef>
#include <cmath>
#include <cassert>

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
     * @param problem Problem over which we integrate
     * 
     * @pre fun and problem must outlive this Solver since stored
     * by reference, not copied.
     */
    Solver(
        const Function<DIM>& fun,
        const Problem<DIM>& problem
    )
    : mFun(fun),
      mProblem(problem){}

    /**
     * @brief Computes the integral using the assembled quadrature points.
     *
     * @return Approximation of the integral.
     */
    double solve() const {

        double sum = 0.0;

        for (const auto& point : mProblem.getEvalPoints()) {

            sum += mFun.evaluate(point.point.getCoordinates()) * point.weight;
        }

        // Check integral convergengence
        if (!std::isfinite(sum))
            throw std::runtime_error("Integral does not converge.");

        return sum;
    }

private:

    /// Function to be integrated.
    const Function<DIM>& mFun; 

    /// Problem containing the geometry and quadrature points.
    const Problem<DIM>& mProblem;


};

#endif // __SOLVER__HH__
