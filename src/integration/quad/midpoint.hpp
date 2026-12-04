
#ifndef __MIDPOINT__HH__
#define __MIDPOINT__HH__

#include <vector>
#include "quadAxis.hpp"

/**
 * @brief Implements the midpoint quadrature rule.
 *
 * The midpoint rule on the reference interval [-1, 1]
 * uses a single evaluation point at zero with weight 2.
 */
class Midpoint : public QuadAxis {
public:

    /**
     * @brief Constructor.
     *
     * Initializes the quadrature point and its corresponding weight.
     */
    Midpoint() {
        mPoints = assemblePoints();
        mWeights = assembleWeights();
    }

    /**
     * @brief Default destructor.
     */
    ~Midpoint() override = default;

protected:

    /**
     * @brief Computes the midpoint quadrature point.
     *
     * @return Vector containing the evaluation point.
     */
    std::vector<double> assemblePoints() override {
        return {0.0};
    }

    /**
     * @brief Computes the midpoint quadrature weight.
     *
     * @return Vector containing the quadrature weight.
     */
    std::vector<double> assembleWeights() override {
        return {2.0};
    }
};

#endif // __MIDPOINT__HH__
