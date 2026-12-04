
#ifndef __CAVALIERI__HH__
#define __CAVALIERI__HH__

#include <vector>
#include "quadAxis.hpp"

/**
 * @brief Implements Cavalieri-Simpson quadrature rule.
 *
 * The rule is defined on the reference interval [-1, 1]
 * and uses three evaluation points:
 * - Left endpoint: -1
 * - Midpoint: 0
 * - Right endpoint: 1
 *
 * The corresponding weights are 1/3, 4/3 and 1/3.
 */
class Cavalieri : public QuadAxis {
public:

    /**
     * @brief Constructor.
     *
     * Initializes the quadrature points and their corresponding weights.
     */
    Cavalieri() {
        mPoints = assemblePoints();
        mWeights = assembleWeights();
    }

    /**
     * @brief Default destructor.
     */
    ~Cavalieri() override = default;

protected:

    /**
     * @brief Computes the quadrature points.
     *
     * @return Vector containing the three evaluation points.
     */
    std::vector<double> assemblePoints() override {
        return {-1.0, 0.0, 1.0};
    }

    /**
     * @brief Computes the quadrature weights.
     *
     * @return Vector containing the corresponding weights.
     */
    std::vector<double> assembleWeights() override {
        return {1.0 / 3.0, 4.0 / 3.0, 1.0 / 3.0};
    }
};

#endif // __CAVALIERI__HH__
