
#ifndef __EVALPOINT__HH__
#define __EVALPOINT__HH__

#include <array>
#include <cstddef>
#include "point.hpp"

/**
 * @brief Represents a quadrature point with an associated weight.
 *
 * EvalPoint extends Point by associating a weight with its coordinates.
 *
 * @tparam DIM Dimension of the space.
 */
template <std::size_t DIM>
class EvalPoint : public Point<DIM> {
public:

    /**
     * @brief Default constructor.
     *
     * Initializes the coordinates to zero and the weight to 1.0.
     */
    EvalPoint() = default;

    /**
     * @brief Constructs an evaluation point from coordinates and a weight.
     *
     * @param coordinates Array containing the point coordinates.
     * @param weight Weight associated with the point.
     */
    EvalPoint(const std::array<double, DIM>& coordinates, double weight)
        : Point<DIM>(coordinates), mWeight(weight) {}

    /**
     * @brief Default destructor.
     */
    ~EvalPoint() = default;

    /**
     * @brief Returns the weight associated with the point.
     *
     * @return Weight of the evaluation point.
     */
    double getWeight() const {
        return mWeight;
    }

    /**
     * @brief Updates the weight associated with the point.
     *
     * @param weight New weight.
     */
    void setWeight(double weight) {
        mWeight = weight;
    }

private:

    /// Weight associated with the evaluation point.
    double mWeight = 1.0;
};

#endif // __EVALPOINT__HH__
