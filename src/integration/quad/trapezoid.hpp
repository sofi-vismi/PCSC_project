
#ifndef __TRAPEZOID__HH__
#define __TRAPEZOID__HH__

#include <vector>
#include "quadAxis.hpp"

/**
 * @brief Implements the trapezoidal quadrature rule.
 *
 * The trapezoidal rule on the reference interval [-1, 1]
 * uses the two endpoints as evaluation points,
 * with a weight of 1 assigned to each point.
 */
class Trapezoid : public QuadAxis {
public:

    /**
     * @brief Constructor.
     *
     * Initializes the quadrature points and their corresponding weights.
     */
    Trapezoid() {
        mPoints = assemblePoints();
        mWeights = assembleWeights();
    }

    /**
     * @brief Default destructor.
     */
    ~Trapezoid() override = default;

protected:

    /**
     * @brief Computes the trapezoidal quadrature points.
     *
     * @return Vector containing the two endpoints of the reference interval.
     */
    std::vector<double> assemblePoints() override {
        return {-1.0, 1.0};
    }

    /**
     * @brief Computes the trapezoidal quadrature weights.
     *
     * @return Vector containing the corresponding weights.
     */
    std::vector<double> assembleWeights() override {
        return {1.0, 1.0};
    }
};

#endif // __TRAPEZOID__HH__
