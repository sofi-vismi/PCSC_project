
#ifndef __EVALPOINT__HH__
#define __EVALPOINT__HH__

#include <cstddef>

#include "point.hpp"

/**
 * @brief A quadrature point: a location in space and its weight.
 *
 * EvalPoint uses composition instead of inheritance: an evaluation
 * point *has* a Point and a weight, it is not itself a Point.
 * This way the Point arithmetic (which returns a Point) never has to be
 * converted into an EvalPoint, and no object slicing can happen.
 *
 * It is a plain aggregate (a struct with public members and no
 * invariant to protect), so it can be built with brace initialization:
 * @code
 * EvalPoint<2> p{Point<2>({0.5, 0.5}), 0.25};
 * @endcode
 *
 * In memory it is simply DIM doubles followed by one double,
 * stored contiguously, so a std::vector<EvalPoint<DIM>> is one
 * contiguous block with no extra indirection.
 *
 * @tparam DIM Dimension of the space.
 */
template <std::size_t DIM>
struct EvalPoint {

    /// Location of the evaluation point.
    Point<DIM> point{};

    /// Quadrature weight associated with the point.
    double weight = 1.0;
};

#endif // __EVALPOINT__HH__
