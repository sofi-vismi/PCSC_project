/**
 * @file constraint.hpp
 * @brief One elementary inequality between two expressions, checked at a Point.
 */
#ifndef CONSTRAINT_HPP
#define CONSTRAINT_HPP

#include <cstddef>

#include "expression.hpp"
#include "point.hpp"
#include "splitting.hpp"

namespace mp {

/**
 * @brief One elementary inequality `leftHandSide comparator rightHandSide`.
 * @tparam DIM Number of variables.
 */
template <std::size_t DIM>
struct Constraint {
    Expression<DIM> leftHandSide,                   ///< Left side of the inequality.
                    rightHandSide;                  ///< Right side of the inequality.
    Comparator comparator;                          ///< Operator between the two sides.

    /**
     * @brief Checks the inequality at a point.
     * @param p Point where both sides are evaluated.
     * @return true if the inequality holds at @p p.
     */
    bool operator()(const Point<DIM>& p) const { 
        return EvaluateComparison(comparator, leftHandSide(p), rightHandSide(p)); 
    }
};

} // namespace mp
#endif // CONSTRAINT
