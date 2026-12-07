
#ifndef QUAD_AXIS_HPP
#define QUAD_AXIS_HPP

#include <vector>

/**
 * @brief Abstract base class for one-dimensional quadrature rules.
 *
 * QuadAxis defines the interface for quadrature methods along a single axis.
 *
 * Derived classes are responsible for defining the quadrature points
 * and their corresponding weights, allowing different quadrature
 * rules to be implemented through inheritance.
 */
class QuadAxis {
public:

    /**
     * @brief Default constructor.
     */
    QuadAxis() = default;

    /**
     * @brief Returns the quadrature points.
     *
     * @return Constant reference to the vector of points.
     */
    const std::vector<double>& getPoints() const {
        return mPoints;
    }

    /**
     * @brief Returns the quadrature weights.
     *
     * @return Constant reference to the vector of weights.
     */
    const std::vector<double>& getWeights() const {
        return mWeights;
    }

    /**
     * @brief Virtual destructor.
     */
    virtual ~QuadAxis() = default;

protected:

    /**
     * @brief Computes the quadrature points.
     *
     * Must be implemented by derived classes.
     *
     * @return Vector containing the quadrature points.
     */
    virtual std::vector<double> assemblePoints() = 0;

    /**
     * @brief Computes the quadrature weights.
     *
     * Must be implemented by derived classes.
     *
     * @return Vector containing the quadrature weights.
     */
    virtual std::vector<double> assembleWeights() = 0;

    /// Quadrature evaluation points.
    std::vector<double> mPoints;

    /// Corresponding quadrature weights.
    std::vector<double> mWeights;
};

#endif // QUAD_AXIS_HPP
