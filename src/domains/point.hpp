
#ifndef __POINT__HH__
#define __POINT__HH__

#include <array>
#include <cstddef>
#include <cassert>

/**
 * @brief Represents a point in a DIM-dimensional space.
 *
 * The coordinates of the point are stored in a fixed-size array
 * of doubles, so a Point lives entirely on the stack (no dynamic
 * allocation) and is cheap to copy for small DIM.
 *
 * The class only stores and exposes the coordinates. The arithmetic
 * operators are non-member functions (see below), which keeps the
 * class minimal and makes the operators symmetric (2.0 * p and p * 2.0).
 *
 * @tparam DIM Dimension of the space.
 */
template <std::size_t DIM>
class Point {
public:

    /**
     * @brief Default constructor.
     *
     * Initializes all coordinates to zero.
     */
    Point() = default;

    /**
     * @brief Constructs a point from an array of coordinates.
     *
     * The constructor is explicit, so an std::array is never converted
     * into a Point silently.
     *
     * @param coordinates Array containing the point coordinates.
     */
    explicit Point(const std::array<double, DIM>& coordinates)
        : mCoordinates(coordinates) {}

    /**
     * @brief Returns the coordinates of the point.
     *
     * @return Constant reference to the coordinate array.
     */
    const std::array<double, DIM>& getCoordinates() const {
        return mCoordinates;
    }

    /**
     * @brief Provides access to a coordinate.
     *
     * @param i Index of the coordinate.
     * @return Reference to the selected coordinate.
     */
    double& operator[](std::size_t i) {
        assert(i < DIM);
        return mCoordinates[i];
    }

    /**
     * @brief Provides read-only access to a coordinate.
     *
     * @param i Index of the coordinate.
     * @return Constant reference to the selected coordinate.
     */
    const double& operator[](std::size_t i) const {
        assert(i < DIM);
        return mCoordinates[i];
    }

    /**
     * @brief Adds two points component-wise.
     *
     * @param lhs First point.
     * @param rhs Second point.
     * @return A new point containing lhs + rhs.
     */
    Point<DIM> operator+(const Point<DIM>& lhs, const Point<DIM>& rhs) {
        Point<DIM> result;
        for (std::size_t i = 0; i < DIM; ++i) {
            result[i] = lhs[i] + rhs[i];
        }
        return result;
    }

    /**
     * @brief Subtracts two points component-wise.
     *
     * @param lhs First point.
     * @param rhs Second point.
     * @return A new point containing lhs - rhs.
     */
    Point<DIM> operator-(const Point<DIM>& lhs, const Point<DIM>& rhs) {
        Point<DIM> result;
        for (std::size_t i = 0; i < DIM; ++i) {
            result[i] = lhs[i] - rhs[i];
        }
        return result;
    }

    /**
     * @brief Multiplies a point by a scalar.
     *
     * @param point Point to be scaled.
     * @param scalar Scalar multiplier.
     * @return A new point with every coordinate multiplied by scalar.
     */
    Point<DIM> operator*(const Point<DIM>& point, double scalar) {
        Point<DIM> result;
        for (std::size_t i = 0; i < DIM; ++i) {
            result[i] = scalar * point[i];
        }
        return result;
    }

    /**
     * @brief Multiplies a scalar by a point (same as point * scalar).
     *
     * @param scalar Scalar multiplier.
     * @param point Point to be scaled.
     * @return A new point with every coordinate multiplied by scalar.
     */
    Point<DIM> operator*(double scalar, const Point<DIM>& point) {
        return point * scalar;
    }

    /**
     * @brief Divides a point by a scalar.
     *
     * @param point Point to be divided.
     * @param scalar Scalar divisor (must be non-zero).
     * @return A new point with every coordinate divided by scalar.
     */
    Point<DIM> operator/(const Point<DIM>& point, double scalar) {
        assert(scalar != 0.0);
        return point * (1.0 / scalar);
    }

private:

    /// Coordinates of the point.
    std::array<double, DIM> mCoordinates{};
};



#endif // __POINT__HH__
